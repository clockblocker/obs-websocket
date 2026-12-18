#include "../protocol_test_verify.h"

#include <tuple>

#include "protocol/catalog/events/Config.h"
#include "protocol/catalog/requests/Config.h"
#include "protocol/events/Config.h"
#include "protocol/procedures/Config.h"

namespace ObsWebSocket::ProtocolTest {

using namespace ObsWebSocket::Protocol;

void RunCategoryTests_Config(CategoryCoverage &cov)
{
	VerifyPublishedRequestGroup<ConfigRequestProcedures>(cov);
	VerifyEventTuple<std::tuple<
		CurrentSceneCollectionChangingEvent,
		CurrentSceneCollectionChangedEvent,
		SceneCollectionListChangedEvent,
		CurrentProfileChangingEvent,
		CurrentProfileChangedEvent,
		ProfileListChangedEvent
	>>(cov);
}

} // namespace ObsWebSocket::ProtocolTest
