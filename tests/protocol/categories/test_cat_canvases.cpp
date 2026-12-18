#include "../protocol_test_verify.h"

#include <tuple>

#include "protocol/catalog/events/Canvases.h"
#include "protocol/catalog/requests/Canvases.h"
#include "protocol/events/Canvases.h"
#include "protocol/procedures/Canvases.h"

namespace ObsWebSocket::ProtocolTest {

using namespace ObsWebSocket::Protocol;

void RunCategoryTests_Canvases(CategoryCoverage &cov)
{
	VerifyPublishedRequestGroup<CanvasesRequestProcedures>(cov);
	VerifyEventTuple<std::tuple<
		CanvasCreatedEvent,
		CanvasRemovedEvent,
		CanvasNameChangedEvent
	>>(cov);
}

} // namespace ObsWebSocket::ProtocolTest
