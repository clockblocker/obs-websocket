#include "../protocol_test_verify.h"

#include <cstdint>
#include <cstdio>
#include <string>
#include <tuple>
#include <variant>

#include <rfl/Generic.hpp>
#include <rfl/json/read.hpp>
#include <rfl/json/write.hpp>

#include "protocol/Envelopes.h"
#include "protocol/MsgPack.h"
#include "protocol/catalog/events/Inputs.h"
#include "protocol/events/Inputs.h"

namespace ObsWebSocket::ProtocolTest {

using namespace ObsWebSocket::Protocol;

namespace {

void TestInputVolumeMetersGoldenWireShape()
{
	// Golden nested JSON + MsgPack wire-shape assertion for InputVolumeMeters
	// (independent of CatalogExporter and DTO deserialization roundtrip so any
	// added, removed, or renamed field inside InputVolumeMeter is caught).
	const InputVolumeMetersEventData payload{
		.inputs = {
			InputVolumeMeter{
				.inputName = "Mic/Aux",
				.inputUuid = "11111111-2222-3333-4444-555555555555",
				.inputLevelsMul = {{0.125f, 0.25f, 0.5f}, {0.0f, 0.5f, 1.0f}},
			},
			InputVolumeMeter{
				.inputName = "Desktop Audio",
				.inputUuid = "aaaaaaaa-bbbb-cccc-dddd-eeeeeeeeeeee",
				.inputLevelsMul = {},
			},
		},
	};

	const std::string expectedDataJson =
		R"({"inputs":[{"inputName":"Mic/Aux","inputUuid":"11111111-2222-3333-4444-555555555555","inputLevelsMul":[[0.125,0.25,0.5],[0.0,0.5,1.0]]},{"inputName":"Desktop Audio","inputUuid":"aaaaaaaa-bbbb-cccc-dddd-eeeeeeeeeeee","inputLevelsMul":[]}]})";

	const std::string actualDataJson = rfl::json::write(payload);
	if (actualDataJson != expectedDataJson) {
		std::fprintf(stderr,
			     "WIRE REGRESSION: InputVolumeMeters.event.inputs[].inputLevelsMul must contain "
			     "3-element channel triples and preserve the published keys and wire shape.\n"
			     "  expected: %s\n"
			     "  actual:   %s\n",
			     expectedDataJson.c_str(), actualDataJson.c_str());
	}
	OBS_CHECK(actualDataJson == expectedDataJson);

	// Full OpCode 5 Event envelope JSON golden check
	constexpr auto &rtMeta = EventRuntimeInfo<InputVolumeMetersEvent>::meta;
	const EventData evEnvelope{
		.eventType = NonEmptyWireString(std::string(rtMeta.eventType)),
		.eventIntent = static_cast<uint64_t>(rtMeta.subscription),
		.eventData = rfl::json::Raw::from_trusted_string(actualDataJson),
	};
	const std::string expectedEnvelopeJson =
		std::string(R"({"op":5,"d":{"eventType":"InputVolumeMeters","eventIntent":65536,"eventData":)") +
		expectedDataJson + "}}";
	const std::string actualEnvelopeJson = EncodeEnvelope(WebSocketOpCode::Event, evEnvelope);
	OBS_CHECK(actualEnvelopeJson == expectedEnvelopeJson);

	// Independent MsgPack roundtrip + structural shape check (exact keys, exact triples)
	const auto mpBytes = MsgPack::EncodeFromJson(actualEnvelopeJson);
	OBS_CHECK(mpBytes.has_value());
	const auto decodedJson = MsgPack::DecodeToJson(*mpBytes);
	OBS_CHECK(decodedJson.has_value());

	const auto parsed = rfl::json::read<rfl::Generic>(*decodedJson);
	OBS_CHECK(parsed.has_value());
	const auto rootObj = std::get<rfl::Generic::Object>(parsed->get());
	OBS_CHECK(rootObj.size() == 2);
	OBS_CHECK(std::get<int64_t>(rootObj.get("op").value().get()) == 5);

	const auto dObj = std::get<rfl::Generic::Object>(rootObj.get("d").value().get());
	OBS_CHECK(dObj.size() == 3);
	OBS_CHECK(std::get<std::string>(dObj.get("eventType").value().get()) == "InputVolumeMeters");
	OBS_CHECK(std::get<int64_t>(dObj.get("eventIntent").value().get()) == 65536);

	const auto evDataObj = std::get<rfl::Generic::Object>(dObj.get("eventData").value().get());
	OBS_CHECK(evDataObj.size() == 1);
	const auto inputsArr = std::get<rfl::Generic::Array>(evDataObj.get("inputs").value().get());
	OBS_CHECK(inputsArr.size() == 2);

	const auto getNum = [](const rfl::Generic &g) -> double {
		if (const auto *d = std::get_if<double>(&g.get()))
			return *d;
		return static_cast<double>(std::get<int64_t>(g.get()));
	};

	const auto m0 = std::get<rfl::Generic::Object>(inputsArr[0].get());
	OBS_CHECK(m0.size() == 3);
	OBS_CHECK(std::get<std::string>(m0.get("inputName").value().get()) == "Mic/Aux");
	OBS_CHECK(std::get<std::string>(m0.get("inputUuid").value().get()) == "11111111-2222-3333-4444-555555555555");
	const auto levels0 = std::get<rfl::Generic::Array>(m0.get("inputLevelsMul").value().get());
	OBS_CHECK(levels0.size() == 2);
	const auto &ch0 = std::get<rfl::Generic::Array>(levels0[0].get());
	const auto &ch1 = std::get<rfl::Generic::Array>(levels0[1].get());
	OBS_CHECK(ch0.size() == 3 && ch1.size() == 3);
	OBS_CHECK(getNum(ch0[0]) == 0.125 && getNum(ch0[1]) == 0.25 && getNum(ch0[2]) == 0.5);
	OBS_CHECK(getNum(ch1[0]) == 0.0 && getNum(ch1[1]) == 0.5 && getNum(ch1[2]) == 1.0);

	const auto m1 = std::get<rfl::Generic::Object>(inputsArr[1].get());
	OBS_CHECK(m1.size() == 3);
	OBS_CHECK(std::get<std::string>(m1.get("inputName").value().get()) == "Desktop Audio");
	OBS_CHECK(std::get<std::string>(m1.get("inputUuid").value().get()) == "aaaaaaaa-bbbb-cccc-dddd-eeeeeeeeeeee");
	const auto levels1 = std::get<rfl::Generic::Array>(m1.get("inputLevelsMul").value().get());
	OBS_CHECK(levels1.empty());
}

} // namespace

void RunEventTests_Inputs(CategoryCoverage &cov)
{
	VerifyEventTuple<std::tuple<
		InputCreatedEvent,
		InputRemovedEvent,
		InputNameChangedEvent,
		InputSettingsChangedEvent,
		InputActiveStateChangedEvent,
		InputShowStateChangedEvent,
		InputMuteStateChangedEvent,
		InputVolumeChangedEvent,
		InputAudioBalanceChangedEvent,
		InputAudioSyncOffsetChangedEvent,
		InputAudioTracksChangedEvent,
		InputAudioMonitorTypeChangedEvent,
		InputVolumeMetersEvent
	>, TestDocCatalog<InputsEventDocs>>(cov);
	TestInputVolumeMetersGoldenWireShape();
}

} // namespace ObsWebSocket::ProtocolTest
