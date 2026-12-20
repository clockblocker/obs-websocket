#include "../protocol_test_verify.h"

#include <tuple>

#include "protocol/catalog/events/Outputs.h"
#include "protocol/events/Outputs.h"

namespace ObsWebSocket::ProtocolTest {

using namespace ObsWebSocket::Protocol;

void RunEventTests_Outputs(CategoryCoverage &cov)
{
	VerifyEventTuple<std::tuple<
		StreamStateChangedEvent,
		RecordStateChangedEvent,
		RecordFileChangedEvent,
		ReplayBufferStateChangedEvent,
		VirtualcamStateChangedEvent,
		ReplayBufferSavedEvent
	>, TestDocCatalog<OutputsEventDocs>>(cov);
}

} // namespace ObsWebSocket::ProtocolTest
