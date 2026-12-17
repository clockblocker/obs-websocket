#include <array>
#include <cstdio>
#include <cstdlib>
#include <span>
#include <string>
#include <vector>

#define OBS_CHECK(expr)                                                                                  \
	do {                                                                                             \
		if (!(expr)) {                                                                           \
			std::fprintf(stderr, "CHECK FAILED (%s:%d): %s\n", __FILE__, __LINE__, #expr);   \
			std::abort();                                                                    \
		}                                                                                        \
	} while (0)

#include "protocol/Envelopes.h"
#include "protocol/Enums.h"
#include "protocol/MsgPack.h"
#include "protocol/RequestCodec.h"
#include "protocol/RflIntrospectShim.h"

using namespace ObsWebSocket::Protocol;

namespace {

struct OwnedStringMetaRecord {
	int value = 0;
};

struct NullCStrVarMetaRecord {
	int value = 0;
};

struct NullCStrFnMetaRecord {
	int value = 0;
};

struct BorrowedSpanFieldsRecord {
	int alpha = 0;
	int beta = 0;
};

struct BorrowedRefFieldsRecord {
	int gamma = 0;
};

struct CArrayFieldsRecord {
	int delta = 0;
};

struct OwningVectorFieldsRecord {
	int value = 0;
};

} // namespace

namespace rfl {

template <>
struct SchemaName<OwnedStringMetaRecord> {
	static std::string value() { return std::string(80, 'X'); }
};

template <>
struct Metadata<OwnedStringMetaRecord> {
	static std::string description() { return std::string(80, 'D'); }
};

template <>
struct SchemaName<NullCStrVarMetaRecord> {
	static constexpr const char *value = nullptr;
};

template <>
struct Metadata<NullCStrVarMetaRecord> {
	static constexpr const char *description = nullptr;
};

template <>
struct SchemaName<NullCStrFnMetaRecord> {
	static const char *value() { return nullptr; }
};

template <>
struct Metadata<NullCStrFnMetaRecord> {
	static const char *description() { return nullptr; }
};

template <>
struct Metadata<BorrowedSpanFieldsRecord> {
	static std::span<const FieldMeta> fields()
	{
		static constexpr std::array<FieldMeta, 2> kFields = {{
			{.name = "alpha", .description = "Alpha field"},
			{.name = "beta", .description = "Beta field", .default_if_missing = true},
		}};
		return kFields;
	}
};

template <>
struct Metadata<BorrowedRefFieldsRecord> {
	static const std::array<FieldMeta, 1> &fields()
	{
		static constexpr std::array<FieldMeta, 1> kFields = {{
			{.name = "gamma", .description = "Gamma field"},
		}};
		return kFields;
	}
};

template <>
struct Metadata<CArrayFieldsRecord> {
	static constexpr FieldMeta fields[1] = {
		{.name = "delta", .description = "Delta field"},
	};
};

template <>
struct Metadata<OwningVectorFieldsRecord> {
	static std::vector<FieldMeta> fields() { return {{.name = "value", .description = "Dangling if spanned"}}; }
};

} // namespace rfl

static_assert(Introspect::has_borrowed_field_meta_fn_v<BorrowedSpanFieldsRecord>);
static_assert(Introspect::has_borrowed_field_meta_fn_v<BorrowedRefFieldsRecord>);
static_assert(!Introspect::has_borrowed_field_meta_fn_v<OwningVectorFieldsRecord>);
static_assert(Introspect::has_owning_field_meta_fn_v<OwningVectorFieldsRecord>);

int main()
{
	// 1. Envelope zero-DOM JSON roundtrip + MsgPack roundtrip
	HelloData hello{
		.obsStudioVersion = "31.0.0",
		.obsWebSocketVersion = "5.7.6",
		.rpcVersion = 1,
		.authentication = HelloAuthentication{.challenge = "abc=", .salt = "xyz="},
	};
	const std::string jsonWire = EncodeEnvelope(WebSocketOpCode::Hello, hello);
	const auto mp = MsgPack::EncodeFromJson(jsonWire);
	OBS_CHECK(mp.has_value());
	const auto backToJson = MsgPack::DecodeToJson(*mp);
	OBS_CHECK(backToJson.has_value());

	const auto env = rfl::json::read<IncomingWireEnvelope>(*backToJson);
	OBS_CHECK(env.has_value());
	OBS_CHECK(env->op.has_value());
	OBS_CHECK(env->d.has_value());
	OBS_CHECK(env->op->str() == "0");

	const auto parsedHello = rfl::json::read<HelloData>(env->d->str());
	OBS_CHECK(parsedHello.has_value());
	OBS_CHECK(parsedHello->obsStudioVersion == "31.0.0");
	OBS_CHECK(parsedHello->authentication.has_value());
	OBS_CHECK(parsedHello->authentication->challenge == "abc=");

	// 2. Public-only introspection check (zero rfl::internal)
	size_t fieldCount = 0;
	Introspect::for_each_field<HelloData>([&](const auto &fd) {
		++fieldCount;
		OBS_CHECK(!fd.description.empty());
		if (fd.wireName == "authentication") {
			OBS_CHECK(fd.presence == Introspect::Presence::Omittable);
			OBS_CHECK(!fd.nullable);
		} else {
			OBS_CHECK(fd.presence == Introspect::Presence::Required);
		}
	});
	OBS_CHECK(fieldCount == 4);
	OBS_CHECK(Introspect::schema_name_of<HelloData>() == "HelloData");

	// 2b. Lifetime safety & null C-string & borrowed-span checks in RflIntrospectShim
	const std::string ownedSchema = Introspect::schema_name_of<OwnedStringMetaRecord>();
	const std::string ownedDesc = Introspect::struct_description_of<OwnedStringMetaRecord>();
	OBS_CHECK(ownedSchema == std::string(80, 'X'));
	OBS_CHECK(ownedDesc == std::string(80, 'D'));

	OBS_CHECK(Introspect::schema_name_of<NullCStrVarMetaRecord>().empty());
	OBS_CHECK(Introspect::struct_description_of<NullCStrVarMetaRecord>().empty());
	OBS_CHECK(Introspect::schema_name_of<NullCStrFnMetaRecord>().empty());
	OBS_CHECK(Introspect::struct_description_of<NullCStrFnMetaRecord>().empty());

	size_t spanFieldsVisited = 0;
	Introspect::for_each_field<BorrowedSpanFieldsRecord>([&](const auto &fd) {
		++spanFieldsVisited;
		if (fd.wireName == "alpha") {
			OBS_CHECK(fd.description == "Alpha field");
			OBS_CHECK(fd.presence == Introspect::Presence::Required);
		} else if (fd.wireName == "beta") {
			OBS_CHECK(fd.description == "Beta field");
			OBS_CHECK(fd.presence == Introspect::Presence::DefaultVal);
		}
	});
	OBS_CHECK(spanFieldsVisited == 2);

	const auto refFields = Introspect::field_metadata_of<BorrowedRefFieldsRecord>();
	OBS_CHECK(refFields.size() == 1 && refFields[0].description == "Gamma field");

	const auto carrayFields = Introspect::field_metadata_of<CArrayFieldsRecord>();
	OBS_CHECK(carrayFields.size() == 1 && carrayFields[0].description == "Delta field");

	// 3. Omittable rejects explicit null on Identify.eventSubscriptions
	const auto badId = rfl::json::read<IdentifyData>(R"({"rpcVersion":1,"eventSubscriptions":null})");
	OBS_CHECK(!badId.has_value());

	// 4. Enum reflection check across all 7 published enums
	const auto statusNames = rfl::get_enum_wire_names<RequestStatus::RequestStatus>();
	OBS_CHECK(statusNames.size() == 34);
	const auto subNames = rfl::get_enum_wire_names<EventSubscription::EventSubscription>();
	OBS_CHECK(subNames.size() == 18);
	const auto closeNames = rfl::get_enum_wire_names<WebSocketCloseCode::WebSocketCloseCode>();
	OBS_CHECK(closeNames.size() == 13);

	return 0;
}
