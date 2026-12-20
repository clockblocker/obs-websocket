#include "../protocol_test_verify.h"

#include "protocol/catalog/requests/Record.h"
#include "protocol/procedures/Record.h"

namespace ObsWebSocket::ProtocolTest {

using namespace ObsWebSocket::Protocol;

void RunCategoryTests_Record(CategoryCoverage &cov)
{
	VerifyPublishedRequestGroup<RecordRequestProcedures, TestDocCatalog<RecordRequestDocs>>(cov);
}

} // namespace ObsWebSocket::ProtocolTest
