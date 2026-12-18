#include "../protocol_test_verify.h"

#include <tuple>

#include "protocol/catalog/events/Ui.h"
#include "protocol/catalog/requests/Ui.h"
#include "protocol/events/Ui.h"
#include "protocol/procedures/Ui.h"

namespace ObsWebSocket::ProtocolTest {

using namespace ObsWebSocket::Protocol;

void RunCategoryTests_Ui(CategoryCoverage &cov)
{
	VerifyPublishedRequestGroup<UiRequestProcedures>(cov);
	VerifyEventTuple<std::tuple<
		StudioModeStateChangedEvent,
		ScreenshotSavedEvent
	>>(cov);
}

} // namespace ObsWebSocket::ProtocolTest
