#include "../protocol_test_verify.h"

#include <tuple>
#include <type_traits>

#include "protocol/catalog/events/Scenes.h"
#include "protocol/catalog/requests/Scenes.h"
#include "protocol/events/Scenes.h"
#include "protocol/procedures/Scenes.h"

namespace ObsWebSocket::ProtocolTest {

using namespace ObsWebSocket::Protocol;

void RunCategoryTests_Scenes(CategoryCoverage &cov)
{
	static_assert(std::is_same_v<SetCurrentProgramSceneRequest, SceneSelector>);
	static_assert(std::is_same_v<SetCurrentPreviewSceneRequest, SceneSelector>);
	static_assert(std::is_same_v<RemoveSceneRequest, SceneSelector>);
	static_assert(RequestHiddenFields<SetCurrentProgramSceneProc>::fields.size() == 1);
	static_assert(RequestHiddenFields<SetCurrentPreviewSceneProc>::fields.size() == 1);
	static_assert(RequestHiddenFields<RemoveSceneProc>::fields.empty());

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
