#include "../protocol_test_verify.h"

#include <tuple>

#include "protocol/catalog/events/SceneItems.h"
#include "protocol/events/SceneItems.h"

namespace ObsWebSocket::ProtocolTest {

using namespace ObsWebSocket::Protocol;

void RunEventTests_SceneItems(CategoryCoverage &cov)
{
	VerifyEventTuple<std::tuple<
		SceneItemCreatedEvent,
		SceneItemRemovedEvent,
		SceneItemListReindexedEvent,
		SceneItemEnableStateChangedEvent,
		SceneItemLockStateChangedEvent,
		SceneItemSelectedEvent,
		SceneItemTransformChangedEvent
	>, TestDocCatalog<SceneItemsEventDocs>>(cov);
}

} // namespace ObsWebSocket::ProtocolTest
