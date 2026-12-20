#include "../protocol_test_verify.h"

#include <tuple>

#include "protocol/catalog/events/General.h"
#include "protocol/catalog/requests/General.h"
#include "protocol/events/General.h"
#include "protocol/procedures/General.h"

namespace ObsWebSocket::ProtocolTest {

using namespace ObsWebSocket::Protocol;

void RunCategoryTests_General(CategoryCoverage &cov)
{
	VerifyPublishedRequestGroup<GeneralRequestProcedures, TestDocCatalog<GeneralRequestDocs>>(cov);
	VerifyEventTuple<std::tuple<
		ExitStartedEvent,
		VendorEventEvent,
		CustomEventEvent
	>, TestDocCatalog<GeneralEventDocs>>(cov);
}

} // namespace ObsWebSocket::ProtocolTest
