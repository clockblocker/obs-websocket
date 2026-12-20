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
	using ScenesCatalog = TestDocCatalog<ScenesRequestDocs, ScenesEventDocs>;
	static_assert(std::is_same_v<SetCurrentProgramSceneRequest, SceneSelector>);
	static_assert(std::is_same_v<SetCurrentPreviewSceneRequest, SceneSelector>);
	static_assert(std::is_same_v<RemoveSceneRequest, SceneSelector>);
	static_assert(ScenesCatalog::hidden_req_fields<SetCurrentProgramSceneProc>().size() == 1);
	static_assert(ScenesCatalog::hidden_req_fields<SetCurrentPreviewSceneProc>().size() == 1);
	static_assert(ScenesCatalog::hidden_req_fields<RemoveSceneProc>().empty());

	VerifyPublishedRequestGroup<ScenesRequestProcedures, ScenesCatalog>(cov);
	VerifyEventTuple<std::tuple<
		SceneCreatedEvent,
		SceneRemovedEvent,
		SceneNameChangedEvent,
		CurrentProgramSceneChangedEvent,
		CurrentPreviewSceneChangedEvent,
		SceneListChangedEvent
	>, ScenesCatalog>(cov);
}

} // namespace ObsWebSocket::ProtocolTest
