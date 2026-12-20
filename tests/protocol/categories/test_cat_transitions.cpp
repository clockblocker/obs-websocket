#include "../protocol_test_verify.h"

#include <tuple>

#include "protocol/catalog/events/Transitions.h"
#include "protocol/catalog/requests/Transitions.h"
#include "protocol/events/Transitions.h"
#include "protocol/procedures/Transitions.h"

namespace ObsWebSocket::ProtocolTest {

using namespace ObsWebSocket::Protocol;

void RunCategoryTests_Transitions(CategoryCoverage &cov)
{
	VerifyPublishedRequestGroup<TransitionsRequestProcedures, TestDocCatalog<TransitionsRequestDocs>>(cov);
	VerifyEventTuple<std::tuple<
		CurrentSceneTransitionChangedEvent,
		CurrentSceneTransitionDurationChangedEvent,
		SceneTransitionStartedEvent,
		SceneTransitionEndedEvent,
		SceneTransitionVideoEndedEvent
	>, TestDocCatalog<TransitionsEventDocs>>(cov);
}

} // namespace ObsWebSocket::ProtocolTest
