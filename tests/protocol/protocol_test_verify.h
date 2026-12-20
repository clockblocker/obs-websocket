#pragma once

#include <optional>
#include <set>
#include <string>
#include <string_view>
#include <type_traits>
#include <utility>
#include <variant>
#include <vector>

#include <rfl/SchemaName.hpp>
#include <rfl/introspect.hpp>
#include <rfl/json/write.hpp>
#include <rfl/rpc/Types.hpp>

#include "protocol/EventRuntime.h"
#include "protocol/RequestCodec.h"
#include "protocol/catalog/CatalogMeta.h"
#include "protocol/catalog/CommonProse.h"
#include "protocol/catalog/SelectorProse.h"
#include "protocol/types/EmptyPayload.h"
#include "protocol_test_support.h"

namespace ObsWebSocket::ProtocolTest {

using namespace ObsWebSocket::Protocol;

template <class... Sections>
using TestDocCatalog = rfl::DocCatalog<SelectorProseDocs, CommonProseDocs, Sections...>;

template <class T>
struct DecodeOutcome {
	std::optional<T> val;
	RequestStatus::RequestStatus statusCode = RequestStatus::Success;
	std::string comment;
	std::vector<rfl::rpc::Issue> issues;

	bool ok() const noexcept { return val.has_value(); }
	const T &value() const { return *val; }
	const T *operator->() const { return &(*val); }
};

template <class T>
DecodeOutcome<T> DecodeRequest(bool hasRequestData, std::string_view raw)
{
	auto res = ParseRequestData<T>(hasRequestData, raw);
	if (auto *v = std::get_if<T>(&res)) {
		return DecodeOutcome<T>{
			.val = std::move(*v),
			.statusCode = RequestStatus::Success,
			.comment = {},
			.issues = {},
		};
	}
	auto &err = std::get<MappedRequestError>(res);
	return DecodeOutcome<T>{
		.val = std::nullopt,
		.statusCode = err.statusCode,
		.comment = std::move(err.comment),
		.issues = std::move(err.issues),
	};
}

template <class StructT, class CatalogT>
void VerifyStructProseMatchesWireFields()
{
	using Docs = rfl::CatalogDocs<CatalogT>;
	using U = rfl::unwrap_readonly_t<std::remove_cvref_t<StructT>>;
	if constexpr (std::is_same_v<U, rfl::Nothing> || std::is_empty_v<U>)
		return;

	std::set<std::string_view> wireNames;
	std::set<std::string_view> rawNames;
	rfl::for_each_field<U>([&](const auto &fd) {
		wireNames.insert(fd.name);
		rawNames.insert(fd.raw_name);
		// Ensure default runtime introspection carries zero human prose on OBS DTOs
		OBS_CHECK(fd.description.empty());
	});

	// Verify catalog field docs match real fields with zero unknown or duplicate entries
	static_assert(rfl::validate_field_docs<U, Docs>());
	constexpr auto docs = rfl::constexpr_field_docs<U, Docs>();
	constexpr auto wireMeta = rfl::wire_metadata<U>();
	for (const auto &entry : docs) {
		OBS_CHECK(!entry.description.empty());
		const bool matchesWire = wireNames.count(entry.name) == 1;
		const bool matchesRaw = rawNames.count(entry.name) == 1;
		OBS_CHECK(matchesWire || matchesRaw);
		bool resolved = false;
		for (const auto wn : wireNames) {
			if (const auto d = rfl::find_field_doc(docs, wn, {}, wireMeta);
			    d.has_value() && d->description == entry.description) {
				resolved = true;
				break;
			}
		}
		OBS_CHECK(resolved);
	}

	// Verify rfl::for_each_field<U, Docs> exposes every documented description
	rfl::for_each_field<U, Docs>([&](const auto &fd) {
		if (const auto d = rfl::find_field_doc(docs, fd.name, fd.raw_name, wireMeta); d.has_value()) {
			OBS_CHECK(fd.description == d->description);
		}
	});
}

template <class GroupT, class CatalogT>
void VerifyPublishedRequestGroup(CategoryCoverage &cov)
{
	static_assert(CatalogT::validate_unique_keys());
	static_assert(CatalogT::template assert_all_procs_documented<GroupT>());
	rfl::rpc::for_each_procedure<GroupT>([&](auto tag) {
		using Proc = typename decltype(tag)::type;
		using Traits = rfl::rpc::ProcedureTraits<Proc>;
		using Req = typename Traits::Payload;
		using Resp = typename Traits::Success;
		constexpr auto &meta = CatalogT::template proc_meta<Proc>();

		OBS_CHECK(!Traits::name().empty());
		OBS_CHECK(!meta.description.empty());
		OBS_CHECK(!meta.category.empty());
		OBS_CHECK(!meta.initialVersion.empty());
		OBS_CHECK(meta.complexity >= 1 && meta.complexity <= 5);

		// Response DTO serializes and roundtrips JSON <-> MsgPack (projected NamedTuple responses tested explicitly)
		if constexpr (!std::is_same_v<Resp, EmptyPayload>) {
			const std::string respSchemaName = rfl::resolved_schema_name<Resp, rfl::UnqualifiedSchemaNames>();
			OBS_CHECK(!respSchemaName.empty());
			OBS_CHECK(respSchemaName.find("ObsWebSocket") == std::string::npos);
		}
		if constexpr (std::is_default_constructible_v<Resp>) {
			const Resp defaultResp{};
			const std::string respJson = rfl::json::write(defaultResp);
			CheckJsonMsgPackRoundtrip(respJson);
		}

		// If request has required fields, omitted requestData must yield MissingRequestData (301)
		if constexpr (!std::is_same_v<Req, EmptyPayload>) {
			const std::string reqSchemaName = rfl::resolved_schema_name<Req, rfl::UnqualifiedSchemaNames>();
			OBS_CHECK(!reqSchemaName.empty());
			OBS_CHECK(reqSchemaName.find("ObsWebSocket") == std::string::npos);
			bool hasRequiredField = false;
			rfl::for_each_field<Req>([&](const auto &fd) {
				if (fd.presence == rfl::FieldPresence::Required)
					hasRequiredField = true;
			});
			if (hasRequiredField) {
				const auto decoded = DecodeRequest<Req>(false, "{}");
				OBS_CHECK(!decoded.ok());
				OBS_CHECK(decoded.statusCode == RequestStatus::MissingRequestData);
			} else {
				// All-optional request succeeds even when requestData is omitted
				const auto decoded = DecodeRequest<Req>(false, "{}");
				OBS_CHECK(decoded.ok());
				const std::string reqJson = rfl::json::write(decoded.value());
				CheckJsonMsgPackRoundtrip(reqJson);
			}
		}

		VerifyStructProseMatchesWireFields<Req, CatalogT>();
		VerifyStructProseMatchesWireFields<Resp, CatalogT>();

		// Verify any exporter-only req_overrides and hidden_req_fields
		// entries match real wire fields with zero duplicates
		constexpr std::span<const rfl::FieldDoc> procOverrides = CatalogT::template req_overrides<Proc>();
		constexpr std::span<const std::string_view> procHidden = CatalogT::template hidden_req_fields<Proc>();
		if (!procOverrides.empty() || !procHidden.empty()) {
			std::set<std::string_view> reqWireNames;
			rfl::for_each_field<Req>([&](const auto &fd) { reqWireNames.insert(fd.name); });
			std::set<std::string_view> seenOverrides;
			for (const auto &ov : procOverrides) {
				OBS_CHECK(!ov.description.empty());
				OBS_CHECK(reqWireNames.count(ov.name) == 1);
				OBS_CHECK(seenOverrides.insert(ov.name).second);
			}
			std::set<std::string_view> seenHidden;
			for (const auto hiddenName : procHidden) {
				OBS_CHECK(!hiddenName.empty());
				OBS_CHECK(reqWireNames.count(hiddenName) == 1);
				OBS_CHECK(seenHidden.insert(hiddenName).second);
			}
		}

		cov.publishedRequests.emplace_back(Traits::name());
	});
}

template <class GroupT>
void VerifyPrivateRequestGroup(CategoryCoverage &cov)
{
	rfl::rpc::for_each_procedure<GroupT>([&](auto tag) {
		using Proc = typename decltype(tag)::type;
		using Traits = rfl::rpc::ProcedureTraits<Proc>;
		using Resp = typename Traits::Success;
		const Resp defaultResp{};
		CheckJsonMsgPackRoundtrip(rfl::json::write(defaultResp));
		cov.privateRequests.emplace_back(Traits::name());
	});
}

template <class EventTupleT, class CatalogT>
void VerifyEventTuple(CategoryCoverage &cov)
{
	static_assert(CatalogT::validate_unique_keys());
	static_assert(CatalogT::template assert_all_procs_documented<EventTupleT>());
	rfl::rpc::for_each_procedure<EventTupleT>([&](auto tag) {
		using Ev = typename decltype(tag)::type;
		using Data = typename Ev::Data;
		constexpr auto &rt = EventRuntimeInfo<Ev>::meta;
		constexpr auto &cat = EventContract<Ev, CatalogT>::meta;

		OBS_CHECK(rt.eventType == cat.eventType);
		OBS_CHECK(rt.subscription == cat.subscription);
		OBS_CHECK(!cat.eventType.empty());
		OBS_CHECK(!cat.description.empty());
		OBS_CHECK(!cat.eventSubscriptionName.empty());
		OBS_CHECK(!cat.category.empty());
		OBS_CHECK(cat.subscription != EventSubscription::None);

		const Data defaultData{};
		const std::string evJson = rfl::json::write(defaultData);
		CheckJsonMsgPackRoundtrip(evJson);

		if constexpr (!std::is_same_v<Data, EmptyPayload>) {
			const std::string evSchemaName = rfl::resolved_schema_name<Data, rfl::UnqualifiedSchemaNames>();
			OBS_CHECK(!evSchemaName.empty());
			OBS_CHECK(evSchemaName.find("ObsWebSocket") == std::string::npos);
		}
		VerifyStructProseMatchesWireFields<Data, CatalogT>();
		cov.events.emplace_back(cat.eventType);
	});
}

} // namespace ObsWebSocket::ProtocolTest
