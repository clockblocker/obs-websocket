#include "../protocol_test_verify.h"

#include "protocol/catalog/requests/SceneItems.h"
#include "protocol/procedures/SceneItems.h"

namespace ObsWebSocket::ProtocolTest {

using namespace ObsWebSocket::Protocol;

void RunRequestTests_SceneItems(CategoryCoverage &cov)
{
	VerifyPublishedRequestGroup<SceneItemsRequestProcedures>(cov);
	VerifyPrivateRequestGroup<SceneItemsPrivateRequestProcedures>(cov);
}

} // namespace ObsWebSocket::ProtocolTest
