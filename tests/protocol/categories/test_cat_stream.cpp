#include "../protocol_test_verify.h"

#include "protocol/catalog/requests/Stream.h"
#include "protocol/procedures/Stream.h"

namespace ObsWebSocket::ProtocolTest {

using namespace ObsWebSocket::Protocol;

void RunCategoryTests_Stream(CategoryCoverage &cov)
{
	VerifyPublishedRequestGroup<StreamRequestProcedures, TestDocCatalog<StreamRequestDocs>>(cov);
}

} // namespace ObsWebSocket::ProtocolTest
