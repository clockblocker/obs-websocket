#include "../protocol_test_verify.h"

#include "protocol/catalog/requests/Sources.h"
#include "protocol/procedures/Sources.h"

namespace ObsWebSocket::ProtocolTest {

using namespace ObsWebSocket::Protocol;

void RunCategoryTests_Sources(CategoryCoverage &cov)
{
	VerifyPublishedRequestGroup<SourcesRequestProcedures, TestDocCatalog<SourcesRequestDocs>>(cov);
	VerifyPrivateRequestGroup<SourcesPrivateRequestProcedures>(cov);
}

} // namespace ObsWebSocket::ProtocolTest
