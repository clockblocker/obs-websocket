#include "protocol_test_support.h"
#include "protocol_test_verify.h"

#include <cmath>
#include <cstdint>
#include <string>
#include <tuple>

#include <rfl/Flatten.hpp>
#include <rfl/enums.hpp>
#include <rfl/json/read.hpp>
#include <rfl/json/to_schema.hpp>
#include <rfl/json/write.hpp>

#include "protocol/EnumWireNames.h"
#include "protocol/Envelopes.h"
#include "protocol/MsgPack.h"
#include "protocol/catalog/CommonProse.h"
#include "protocol/catalog/SelectorProse.h"
#include "protocol/types/Audio.h"
#include "protocol/types/Outputs.h"
#include "protocol/types/Selectors.h"

namespace ObsWebSocket::ProtocolTestHelpers {

struct FlattenedSelectorProbe {
	rfl::Flatten<ObsWebSocket::Protocol::InputSelector> input;
	bool extraFlag = false;
};

struct BadUnknownDocProbe {
	int alpha = 0;
};

struct BadDuplicateDocProbe {
	int alpha = 0;
};

struct BadDocCatalog {
	template <class T>
	static constexpr auto doc = rfl::no_doc;
};

template <>
inline constexpr auto BadDocCatalog::doc<BadUnknownDocProbe> = rfl::doc({
	{.name = "doesNotExist", .description = "Typo"},
});

template <>
inline constexpr auto BadDocCatalog::doc<BadDuplicateDocProbe> = rfl::doc({
	{.name = "alpha", .description = "First"},
	{.name = "alpha", .description = "Duplicate"},
});

} // namespace ObsWebSocket::ProtocolTestHelpers

namespace rfl {

template <>
struct WireMetadata<ObsWebSocket::ProtocolTestHelpers::FlattenedSelectorProbe> {
	static constexpr std::array<FieldWireMeta, 1> fields = {{
		{.name = "extraFlag", .rename = "extra-flag"},
	}};
};

} // namespace rfl

namespace ObsWebSocket::ProtocolTestHelpers {

struct FlattenedProbeDocs {
	static constexpr auto entries = rfl::doc_section(rfl::type_doc<FlattenedSelectorProbe>(rfl::fields({
		{"inputName", "Custom inputName override"},
		{"extraFlag", "Additional test flag"},
	})));
};

} // namespace ObsWebSocket::ProtocolTestHelpers

namespace ObsWebSocket::ProtocolTest {

using namespace ObsWebSocket::Protocol;

namespace {

void TestAllOpCodesRoundtrip()
{
	// Op 0: Hello (with and without auth)
	{
		HelloData withAuth{
			.obsStudioVersion = "31.0.2",
			.obsWebSocketVersion = "5.7.6",
			.rpcVersion = 1,
			.authentication = HelloAuthentication{.challenge = "ch==", .salt = "sa=="},
		};
		const std::string wire = EncodeEnvelope(WebSocketOpCode::Hello, withAuth);
		CheckJsonMsgPackRoundtrip(wire);
		const auto env = rfl::json::read<IncomingWireEnvelope>(wire);
		OBS_CHECK(env.has_value() && env->op->str() == "0");
		const auto inner = rfl::json::read<HelloData>(env->d->str());
		OBS_CHECK(inner.has_value() && inner->authentication.has_value());
		OBS_CHECK(inner->authentication->challenge == "ch==" && inner->authentication->salt == "sa==");

		HelloData noAuth{
			.obsStudioVersion = "31.0.2",
			.obsWebSocketVersion = "5.7.6",
			.rpcVersion = 1,
			.authentication = {},
		};
		const std::string noAuthWire = EncodeEnvelope(WebSocketOpCode::Hello, noAuth);
		OBS_CHECK(noAuthWire.find("authentication") == std::string::npos);
		CheckJsonMsgPackRoundtrip(noAuthWire);
	}

	// Op 1: Identify
	{
		IdentifyData id{
			.rpcVersion = 1,
			.authentication = std::string("authToken=="),
			.eventSubscriptions = static_cast<uint64_t>(EventSubscription::All),
		};
		const std::string wire = EncodeEnvelope(WebSocketOpCode::Identify, id);
		CheckJsonMsgPackRoundtrip(wire);
		const auto env = rfl::json::read<IncomingWireEnvelope>(wire);
		OBS_CHECK(env.has_value() && env->op->str() == "1");
		const auto parsed = rfl::json::read<IdentifyData>(env->d->str());
		OBS_CHECK(parsed.has_value() && parsed->rpcVersion == 1 && parsed->authentication == "authToken==");

		// Omittable rejects explicit null
		OBS_CHECK(!rfl::json::read<IdentifyData>(R"({"rpcVersion":1,"authentication":null})").has_value());
		OBS_CHECK(!rfl::json::read<IdentifyData>(R"({"rpcVersion":1,"eventSubscriptions":null})").has_value());
	}

	// Op 2: Identified
	{
		const std::string wire = EncodeEnvelope(WebSocketOpCode::Identified, IdentifiedData{.negotiatedRpcVersion = 1});
		CheckJsonMsgPackRoundtrip(wire);
		const auto env = rfl::json::read<IncomingWireEnvelope>(wire);
		OBS_CHECK(env.has_value() && env->op->str() == "2");
		const auto inner = rfl::json::read<IdentifiedData>(env->d->str());
		OBS_CHECK(inner.has_value() && inner->negotiatedRpcVersion == 1);
	}

	// Op 3: Reidentify
	{
		const std::string wire =
			EncodeEnvelope(WebSocketOpCode::Reidentify,
				       ReidentifyData{.eventSubscriptions = static_cast<uint64_t>(EventSubscription::Scenes)});
		CheckJsonMsgPackRoundtrip(wire);
		OBS_CHECK(!rfl::json::read<ReidentifyData>(R"({"eventSubscriptions":null})").has_value());
	}

	// Op 5: Event (with and without eventData)
	{
		EventData ev{
			.eventType = NonEmptyWireString("SceneCreated"),
			.eventIntent = static_cast<uint64_t>(EventSubscription::Scenes),
			.eventData = rfl::json::Raw::from_trusted_string(R"({"sceneName":"A","sceneUuid":"u","isGroup":false})"),
		};
		const std::string wire = EncodeEnvelope(WebSocketOpCode::Event, ev);
		CheckJsonMsgPackRoundtrip(wire);

		EventData emptyEv{
			.eventType = NonEmptyWireString("ExitStarted"),
			.eventIntent = static_cast<uint64_t>(EventSubscription::General),
			.eventData = {},
		};
		const std::string emptyWire = EncodeEnvelope(WebSocketOpCode::Event, emptyEv);
		OBS_CHECK(emptyWire.find("eventData") == std::string::npos);
		CheckJsonMsgPackRoundtrip(emptyWire);
	}

	// Op 6: Request
	{
		RequestEnvelopeData req{
			.requestType = "GetSceneList",
			.requestId = rfl::json::Raw::from_trusted_string(R"("req-1")"),
			.requestData = rfl::json::Raw::from_trusted_string(R"({"canvasUuid":"main"})"),
		};
		const std::string wire = EncodeEnvelope(WebSocketOpCode::Request, req);
		CheckJsonMsgPackRoundtrip(wire);
	}

	// Op 7: RequestResponse (with and without comment/responseData)
	{
		RequestResponseData ok{
			.requestType = "GetVersion",
			.requestId = rfl::json::Raw::from_trusted_string(R"("req-1")"),
			.requestStatus = RequestStatusPayload{.result = true, .code = 100, .comment = {}},
			.responseData = rfl::json::Raw::from_trusted_string(R"({"rpcVersion":1})"),
		};
		const std::string okWire = EncodeEnvelope(WebSocketOpCode::RequestResponse, ok);
		OBS_CHECK(okWire.find("comment") == std::string::npos);
		CheckJsonMsgPackRoundtrip(okWire);

		RequestResponseData err{
			.requestType = "CreateScene",
			.requestId = rfl::json::Raw::from_trusted_string("42"),
			.requestStatus = RequestStatusPayload{.result = false, .code = 403, .comment = std::string("empty")},
			.responseData = {},
		};
		const std::string errWire = EncodeEnvelope(WebSocketOpCode::RequestResponse, err);
		OBS_CHECK(errWire.find("responseData") == std::string::npos);
		CheckJsonMsgPackRoundtrip(errWire);
	}

	// Op 8: RequestBatch
	{
		const std::string batchWire =
			R"({"op":8,"d":{"requestId":"b-1","haltOnFailure":true,"executionType":0,"requests":[{"requestType":"GetVersion","requestId":"r-1"},{"requestType":"Sleep","requestData":{"sleepMillis":10}}]}})";
		CheckJsonMsgPackRoundtrip(batchWire);
	}

	// Op 9: RequestBatchResponse
	{
		RequestBatchResponseData batchResp{
			.requestId = rfl::json::Raw::from_trusted_string(R"("b-1")"),
			.results = {
				RequestResponseData{
					.requestType = "GetVersion",
					.requestId = rfl::json::Raw::from_trusted_string(R"("r-1")"),
					.requestStatus = RequestStatusPayload{.result = true, .code = 100, .comment = {}},
					.responseData = rfl::json::Raw::from_trusted_string(R"({"rpcVersion":1})"),
				},
			},
		};
		const std::string wire = EncodeEnvelope(WebSocketOpCode::RequestBatchResponse, batchResp);
		CheckJsonMsgPackRoundtrip(wire);
	}
}

template <class Enum>
void CheckStringEnumRoundtripAndNamesOnly()
{
	const auto wireNames = rfl::get_enum_wire_names<Enum>();
	OBS_CHECK(!wireNames.empty());
	for (const auto &[name, val] : wireNames) {
		const std::string written = rfl::json::write(val);
		OBS_CHECK(written == std::string("\"") + name + "\"");
		const auto back = rfl::json::read<Enum, rfl::EnumNamesOnly>(written);
		OBS_CHECK(back.has_value());
		OBS_CHECK(*back == val);
	}
	// rfl::EnumNamesOnly MUST reject numeric encodings for string enums
	const auto numericRejected = rfl::json::read<Enum, rfl::EnumNamesOnly>("0");
	OBS_CHECK(!numericRejected.has_value());
}

EnumCoverage TestAllEnums()
{
	EnumCoverage cov{};
	const auto recordPublished = [&](size_t actual, size_t expected) {
		OBS_CHECK(actual == expected);
		++cov.enumCount;
		cov.identifierCount += actual;
	};

	// Published integer/bitmask enums
	recordPublished(rfl::get_enum_wire_names<WebSocketOpCode::WebSocketOpCode>().size(), 9);
	recordPublished(rfl::get_enum_wire_names<WebSocketCloseCode::WebSocketCloseCode>().size(), 13);
	recordPublished(rfl::get_enum_wire_names<RequestStatus::RequestStatus>().size(), 34);
	recordPublished(rfl::get_enum_wire_names<RequestBatchExecutionType::RequestBatchExecutionType>().size(), 4);
	recordPublished(rfl::get_enum_wire_names<EventSubscription::EventSubscription>().size(), 18);

	// Published string enums
	recordPublished(rfl::get_enum_wire_names<ObsMediaInputAction>().size(), 7);
	recordPublished(rfl::get_enum_wire_names<ObsOutputState>().size(), 9);
	CheckStringEnumRoundtripAndNamesOnly<ObsMediaInputAction>();
	CheckStringEnumRoundtripAndNamesOnly<ObsOutputState>();

	// Internal libobs-mirror string enums
	CheckStringEnumRoundtripAndNamesOnly<ObsSourceType>();
	CheckStringEnumRoundtripAndNamesOnly<ObsMonitoringType>();
	CheckStringEnumRoundtripAndNamesOnly<ObsMediaState>();
	CheckStringEnumRoundtripAndNamesOnly<ObsBoundsType>();
	CheckStringEnumRoundtripAndNamesOnly<ObsBlendingType>();
	CheckStringEnumRoundtripAndNamesOnly<ObsBlendingMethod>();
	CheckStringEnumRoundtripAndNamesOnly<ObsDeinterlaceMode>();
	CheckStringEnumRoundtripAndNamesOnly<ObsDeinterlaceFieldOrder>();

	return cov;
}

void TestMsgPackEdgeCasesAndErrors()
{
	// All numeric ranges, strings (including str8/str16/str32), arrays (array16), maps (map16), UTF-8 & escapes
	const std::string longStr(300, 'a');
	const std::string veryLongStr(70000, 'b');
	const std::string complexJson =
		std::string(R"({"nil":null,"t":true,"f":false,)") +
		R"("posFix":127,"u8":200,"u16":65000,"u32":4000000000,"u64":18446744073709551615,)" +
		R"("negFix":-32,"i8":-100,"i16":-32000,"i32":-2000000000,"i64":-9000000000000000000,)" +
		R"("dbl":3.141592653589793,"negDbl":-0.000125,"zero":0,)" +
		R"("esc":"line1\nline2\t\"quoted\"\\slash\u0001",)" +
		R"("utf8":"日本語🚀é",)" +
		R"("str8":")" + longStr + R"(",)" +
		R"("str32":")" + veryLongStr + R"(",)" +
		R"("emptyArr":[],"emptyObj":{},)" +
		R"("arr16":[0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19],)" +
		R"("map16":{"k0":0,"k1":1,"k2":2,"k3":3,"k4":4,"k5":5,"k6":6,"k7":7,"k8":8,"k9":9,"k10":10,"k11":11,"k12":12,"k13":13,"k14":14,"k15":15,"k16":16}})";
	CheckJsonMsgPackRoundtrip(complexJson);

	// Float32 MsgPack decoding (0xca + IEEE-754 big-endian 1.5f = 0x3fc00000)
	{
		const std::string f32Mp("\xca\x3f\xc0\x00\x00", 5);
		const auto decoded = MsgPack::DecodeToJson(f32Mp);
		OBS_CHECK(decoded.has_value());
		const auto val = rfl::json::read<double>(*decoded);
		OBS_CHECK(val.has_value() && std::abs(*val - 1.5) < 1e-6);
	}

	// Error cases
	OBS_CHECK(!MsgPack::DecodeToJson("").has_value());                             // empty
	OBS_CHECK(!MsgPack::DecodeToJson(std::string("\xa5" "abc", 4)).has_value());   // truncated fixstr
	OBS_CHECK(!MsgPack::DecodeToJson(std::string("\x81\x01\x02", 3)).has_value()); // non-string map key
	OBS_CHECK(!MsgPack::DecodeToJson(std::string("\xc0\xc0", 2)).has_value());     // trailing bytes
	OBS_CHECK(!MsgPack::DecodeToJson(std::string("\xc4\x01\x00", 3)).has_value()); // unsupported bin8
	OBS_CHECK(!MsgPack::DecodeToJson(std::string("\xd4\x01\x00", 3)).has_value()); // unsupported fixext1
	OBS_CHECK(!MsgPack::DecodeToJson(std::string("\xc1", 1)).has_value());         // never-used 0xc1
	OBS_CHECK(!MsgPack::EncodeFromJson("{bad json").has_value());
	OBS_CHECK(!MsgPack::EncodeFromJson("123 trailing").has_value());

	// Excessive nesting depth rejected safely without stack overflow
	std::string deepArr(300, '\x91'); // 300 nested 1-element fixarrays
	deepArr.push_back('\x00');
	OBS_CHECK(!MsgPack::DecodeToJson(deepArr).has_value());
}

void TestWireRenamesAndOpCodeProseSeparation()
{
	using WireCatalog = TestDocCatalog<ObsWebSocket::ProtocolTestHelpers::FlattenedProbeDocs>;
	using WireDocs = rfl::CatalogDocs<WireCatalog>;
	static_assert(WireCatalog::validate_unique_keys());

	// 1. Verify the 4 wire-rename DTOs use rfl::WireMetadata (zero prose on runtime path)
	//    and resolve C++ member names in rfl::DocCatalog through WireMetadata.
	static_assert(rfl::has_wire_metadata_v<InputAudioTracks>);
	static_assert(rfl::has_wire_metadata_v<InputAudioTracksPatch>);
	static_assert(rfl::has_wire_metadata_v<OutputFlags>);
	static_assert(rfl::has_wire_metadata_v<IncomingWireEnvelope>);
	VerifyStructProseMatchesWireFields<InputAudioTracks, WireCatalog>();
	VerifyStructProseMatchesWireFields<InputAudioTracksPatch, WireCatalog>();
	VerifyStructProseMatchesWireFields<OutputFlags, WireCatalog>();
	VerifyStructProseMatchesWireFields<IncomingWireEnvelope, WireCatalog>();

	constexpr auto trackDocs = rfl::constexpr_field_docs<InputAudioTracks, WireDocs>();
	constexpr auto trackWire = rfl::wire_metadata<InputAudioTracks>();
	const auto t1 = rfl::find_field_doc(trackDocs, "1", "track1", trackWire);
	OBS_CHECK(t1.has_value() && t1->description == "Audio track 1 enabled");
	const auto t6 = rfl::find_field_doc(rfl::constexpr_field_docs<InputAudioTracksPatch, WireDocs>(), "6", "track6",
					    rfl::wire_metadata<InputAudioTracksPatch>());
	OBS_CHECK(t6.has_value() && t6->description == "Audio track 6 enabled");
	const auto legacy = rfl::find_field_doc(rfl::constexpr_field_docs<IncomingWireEnvelope, WireDocs>(), "request-type",
						"requestTypeLegacy", rfl::wire_metadata<IncomingWireEnvelope>());
	OBS_CHECK(legacy.has_value() && legacy->description == "Legacy 4.x sentinel");
	static_assert(rfl::constexpr_struct_description<KeyModifiers, WireDocs>() ==
		      "Object containing key modifiers to apply");
	static_assert(rfl::constexpr_struct_description<CanvasVideoSettings, WireDocs>() ==
		      "Video settings of an OBS canvas");

	// 1b. Verify reflect-cpp to_schema interop with rfl::CatalogDocs<rfl::DocCatalog> + rfl::UnqualifiedSchemaNames
	const std::string helloSchemaDefault = rfl::json::to_schema<HelloData>();
	const std::string helloSchemaCatalog = rfl::json::to_schema<HelloData, WireDocs, rfl::UnqualifiedSchemaNames>();
	OBS_CHECK(helloSchemaDefault.find("Current OBS Studio version") == std::string::npos);
	OBS_CHECK(helloSchemaCatalog.find("Current OBS Studio version") != std::string::npos);
	OBS_CHECK(helloSchemaCatalog.find("\"$ref\":\"#/$defs/HelloData\"") != std::string::npos);
	OBS_CHECK(helloSchemaCatalog.find("\"$ref\":\"#/$defs/HelloAuthentication\"") != std::string::npos);
	OBS_CHECK(helloSchemaCatalog.find("ObsWebSocket__") == std::string::npos);
	const std::string tracksSchemaCatalog =
		rfl::json::to_schema<InputAudioTracks, WireDocs, rfl::UnqualifiedSchemaNames>();
	OBS_CHECK(tracksSchemaCatalog.find("\"1\"") != std::string::npos);
	OBS_CHECK(tracksSchemaCatalog.find("Audio track 1 enabled") != std::string::npos);
	OBS_CHECK(tracksSchemaCatalog.find("ObsWebSocket__") == std::string::npos);

	// 1b-ii. Verify compile-time unknown and duplicate FieldDoc detection
	using BadDocs = rfl::CatalogDocs<ObsWebSocket::ProtocolTestHelpers::BadDocCatalog>;
	static_assert(!rfl::validate_field_docs<ObsWebSocket::ProtocolTestHelpers::BadUnknownDocProbe, BadDocs>());
	static_assert(rfl::find_invalid_field_doc<ObsWebSocket::ProtocolTestHelpers::BadUnknownDocProbe, BadDocs>() ==
		      "doesNotExist");
	static_assert(!rfl::validate_field_docs<ObsWebSocket::ProtocolTestHelpers::BadDuplicateDocProbe, BadDocs>());
	static_assert(rfl::find_invalid_field_doc<ObsWebSocket::ProtocolTestHelpers::BadDuplicateDocProbe, BadDocs>() ==
		      "alpha");

	// 1c. Flattened selector + outer WireMetadata rename composition:
	//     inherits inputUuid prose from InputSelector, overrides inputName locally,
	//     and resolves extraFlag prose through outer WireMetadata rename ("extra-flag")
	{
		using Probe = ObsWebSocket::ProtocolTestHelpers::FlattenedSelectorProbe;
		static_assert(rfl::validate_field_docs<Probe, WireDocs>());
		constexpr auto d0 = rfl::constexpr_field_doc<Probe, WireDocs>(0, "canvasUuid");
		constexpr auto d1 = rfl::constexpr_field_doc<Probe, WireDocs>(1, "inputName");
		constexpr auto d2 = rfl::constexpr_field_doc<Probe, WireDocs>(2, "inputUuid");
		constexpr auto d3 = rfl::constexpr_field_doc<Probe, WireDocs>(3, "extra-flag", "extraFlag");
		static_assert(d0.has_value() && d0->description == "UUID of the canvas the input is in, if using the inputName field");
		static_assert(d1.has_value() && d1->description == "Custom inputName override");
		static_assert(d2.has_value() && d2->description == "UUID of the input");
		static_assert(d3.has_value() && d3->description == "Additional test flag");
		size_t probeFields = 0;
		bool seenCanvasUuid = false;
		bool seenInputName = false;
		bool seenInputUuid = false;
		bool seenExtraFlag = false;
		rfl::for_each_field<Probe, WireDocs>([&](const auto &fd) {
			++probeFields;
			if (fd.name == "canvasUuid") {
				seenCanvasUuid = true;
				OBS_CHECK(fd.description == "UUID of the canvas the input is in, if using the inputName field");
			} else if (fd.name == "inputName") {
				seenInputName = true;
				OBS_CHECK(fd.description == "Custom inputName override");
			} else if (fd.name == "inputUuid") {
				seenInputUuid = true;
				OBS_CHECK(fd.description == "UUID of the input");
			} else if (fd.name == "extra-flag") {
				seenExtraFlag = true;
				OBS_CHECK(fd.description == "Additional test flag");
			} else {
				OBS_CHECK(false);
			}
		});
		OBS_CHECK(probeFields == 4 && seenCanvasUuid && seenInputName && seenInputUuid && seenExtraFlag);
		const std::string probeSchemaDefault = rfl::json::to_schema<Probe>();
		const std::string probeSchemaCatalog = rfl::json::to_schema<Probe, WireDocs>();
		OBS_CHECK(probeSchemaDefault.find("UUID of the input") == std::string::npos);
		OBS_CHECK(probeSchemaDefault.find("\"extra-flag\"") != std::string::npos);
		OBS_CHECK(probeSchemaCatalog.find("UUID of the canvas the input is in") != std::string::npos);
		OBS_CHECK(probeSchemaCatalog.find("UUID of the input") != std::string::npos);
		OBS_CHECK(probeSchemaCatalog.find("Custom inputName override") != std::string::npos);
		OBS_CHECK(probeSchemaCatalog.find("Additional test flag") != std::string::npos);

		const Probe probeVal{
			.input = InputSelector{.canvasUuid = std::nullopt, .inputName = NonEmptyString("Mic"), .inputUuid = std::nullopt},
			.extraFlag = true,
		};
		const std::string probeWire = rfl::json::write(probeVal);
		OBS_CHECK(probeWire.find("\"inputName\":\"Mic\"") != std::string::npos);
		OBS_CHECK(probeWire.find("\"extra-flag\":true") != std::string::npos);
		const auto probeRoundtrip = rfl::json::read<Probe>(probeWire);
		OBS_CHECK(probeRoundtrip.has_value() && probeRoundtrip->input.value().inputName.has_value() &&
			  probeRoundtrip->input.value().inputName->value() == "Mic" && probeRoundtrip->extraFlag);
	}

	// 2. Verify all 9 OpCode envelopes match wire fields and carry zero prose on runtime path
	using OpCodeEnvelopes = std::tuple<
		HelloData,
		IdentifyData,
		IdentifiedData,
		ReidentifyData,
		EventData,
		RequestEnvelopeData,
		RequestResponseData,
		RequestBatchData,
		RequestBatchResponseData
	>;
	rfl::rpc::for_each_procedure<OpCodeEnvelopes>([](auto tag) {
		using Env = typename decltype(tag)::type;
		VerifyStructProseMatchesWireFields<Env, WireCatalog>();
	});
}

} // namespace

EnumCoverage RunWireAndEnumTests()
{
	TestAllOpCodesRoundtrip();
	const EnumCoverage cov = TestAllEnums();
	TestMsgPackEdgeCasesAndErrors();
	TestWireRenamesAndOpCodeProseSeparation();
	return cov;
}

} // namespace ObsWebSocket::ProtocolTest
