#include "../protocol_test_verify.h"

#include <tuple>

#include "protocol/catalog/events/Filters.h"
#include "protocol/catalog/requests/Filters.h"
#include "protocol/events/Filters.h"
#include "protocol/procedures/Filters.h"

namespace ObsWebSocket::ProtocolTest {

using namespace ObsWebSocket::Protocol;

void RunCategoryTests_Filters(CategoryCoverage &cov)
{
	VerifyPublishedRequestGroup<FiltersRequestProcedures, TestDocCatalog<FiltersRequestDocs>>(cov);
	VerifyEventTuple<std::tuple<
		SourceFilterListReindexedEvent,
		SourceFilterCreatedEvent,
		SourceFilterRemovedEvent,
		SourceFilterNameChangedEvent,
		SourceFilterSettingsChangedEvent,
		SourceFilterEnableStateChangedEvent
	>, TestDocCatalog<FiltersEventDocs>>(cov);
}

} // namespace ObsWebSocket::ProtocolTest
