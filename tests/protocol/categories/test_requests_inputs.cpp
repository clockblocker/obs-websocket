#include "../protocol_test_verify.h"

#include "protocol/catalog/requests/Inputs.h"
#include "protocol/procedures/Inputs.h"

namespace ObsWebSocket::ProtocolTest {

using namespace ObsWebSocket::Protocol;

void RunRequestTests_Inputs(CategoryCoverage &cov)
{
	VerifyPublishedRequestGroup<InputsRequestProcedures>(cov);
}

} // namespace ObsWebSocket::ProtocolTest
