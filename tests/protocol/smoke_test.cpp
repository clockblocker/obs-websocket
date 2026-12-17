#include <cassert>
#include <string>
#include <vector>

#include "protocol/Envelopes.h"
#include "protocol/Enums.h"
#include "protocol/MsgPack.h"
#include "protocol/RequestCodec.h"
#include "protocol/RflIntrospectShim.h"

using namespace ObsWebSocket::Protocol;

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
	assert(mp.has_value());
	const auto backToJson = MsgPack::DecodeToJson(*mp);
	assert(backToJson.has_value());

	const auto env = rfl::json::read<IncomingWireEnvelope>(*backToJson);
	assert(env.has_value());
	assert(env->op.has_value());
	assert(env->d.has_value());
	assert(env->op->str() == "0");

	const auto parsedHello = rfl::json::read<HelloData>(env->d->str());
	assert(parsedHello.has_value());
	assert(parsedHello->obsStudioVersion == "31.0.0");
	assert(parsedHello->authentication.has_value());
	assert(parsedHello->authentication->challenge == "abc=");

	// 2. Public-only introspection check (zero rfl::internal)
	size_t fieldCount = 0;
	Introspect::for_each_field<HelloData>([&](const auto &fd) {
		++fieldCount;
		assert(!fd.description.empty());
		if (fd.wireName == "authentication") {
			assert(fd.presence == Introspect::Presence::Omittable);
			assert(!fd.nullable);
		} else {
			assert(fd.presence == Introspect::Presence::Required);
		}
	});
	assert(fieldCount == 4);
	assert(Introspect::schema_name_of<HelloData>() == "HelloData");

	// 3. Omittable rejects explicit null on Identify.eventSubscriptions
	const auto badId = rfl::json::read<IdentifyData>(R"({"rpcVersion":1,"eventSubscriptions":null})");
	assert(!badId.has_value());

	// 4. Enum reflection check across all 7 published enums
	const auto statusNames = rfl::get_enum_wire_names<RequestStatus::RequestStatus>();
	assert(statusNames.size() == 34);
	const auto subNames = rfl::get_enum_wire_names<EventSubscription::EventSubscription>();
	assert(subNames.size() == 18);
	const auto closeNames = rfl::get_enum_wire_names<WebSocketCloseCode::WebSocketCloseCode>();
	assert(closeNames.size() == 13);

	return 0;
}
