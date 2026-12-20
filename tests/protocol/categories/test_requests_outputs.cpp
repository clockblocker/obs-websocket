#include "../protocol_test_verify.h"

#include "protocol/catalog/requests/Outputs.h"
#include "protocol/procedures/Outputs.h"

namespace ObsWebSocket::ProtocolTest {

using namespace ObsWebSocket::Protocol;

void RunRequestTests_Outputs(CategoryCoverage &cov)
{
	VerifyPublishedRequestGroup<OutputsRequestProcedures, TestDocCatalog<OutputsRequestDocs>>(cov);
}

} // namespace ObsWebSocket::ProtocolTest
