#include "../protocol_test_verify.h"

#include <tuple>

#include "protocol/catalog/events/MediaInputs.h"
#include "protocol/catalog/requests/MediaInputs.h"
#include "protocol/events/MediaInputs.h"
#include "protocol/procedures/MediaInputs.h"

namespace ObsWebSocket::ProtocolTest {

using namespace ObsWebSocket::Protocol;

void RunCategoryTests_MediaInputs(CategoryCoverage &cov)
{
	VerifyPublishedRequestGroup<MediaInputsRequestProcedures>(cov);
	VerifyEventTuple<std::tuple<
		MediaInputPlaybackStartedEvent,
		MediaInputPlaybackEndedEvent,
		MediaInputActionTriggeredEvent
	>>(cov);
}

} // namespace ObsWebSocket::ProtocolTest
