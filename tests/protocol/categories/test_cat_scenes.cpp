#include "../protocol_test_verify.h"

#include <tuple>

#include "protocol/catalog/events/Scenes.h"
#include "protocol/catalog/requests/Scenes.h"
#include "protocol/events/Scenes.h"
#include "protocol/procedures/Scenes.h"

namespace ObsWebSocket::ProtocolTest {

using namespace ObsWebSocket::Protocol;

void RunCategoryTests_Scenes(CategoryCoverage &cov)
{
	VerifyPublishedRequestGroup<ScenesRequestProcedures>(cov);
	VerifyEventTuple<std::tuple<
		SceneCreatedEvent,
		SceneRemovedEvent,
		SceneNameChangedEvent,
		CurrentProgramSceneChangedEvent,
		CurrentPreviewSceneChangedEvent,
		SceneListChangedEvent
	>>(cov);
}

} // namespace ObsWebSocket::ProtocolTest
