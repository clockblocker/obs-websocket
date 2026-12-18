#include "protocol_test_support.h"

#include <cstdio>

int main()
{
	using namespace ObsWebSocket::ProtocolTest;

	const EnumCoverage enums = RunWireAndEnumTests();

	CategoryCoverage coverage;
	RunCategoryTests_Canvases(coverage);
	RunCategoryTests_Config(coverage);
	RunCategoryTests_Filters(coverage);
	RunCategoryTests_General(coverage);
	RunRequestTests_Inputs(coverage);
	RunEventTests_Inputs(coverage);
	RunCategoryTests_MediaInputs(coverage);
	RunRequestTests_Outputs(coverage);
	RunEventTests_Outputs(coverage);
	RunCategoryTests_Record(coverage);
	RunRequestTests_SceneItems(coverage);
	RunEventTests_SceneItems(coverage);
	RunCategoryTests_Scenes(coverage);
	RunCategoryTests_Sources(coverage);
	RunCategoryTests_Stream(coverage);
	RunCategoryTests_Transitions(coverage);
	RunCategoryTests_Ui(coverage);

	RunValidationAndProjectionTests();
	RunCatalogParityTests(enums, coverage);

	std::printf(
		"ALL protocol_test checks passed (%zu published + %zu private requests, %zu events, %zu enums [%zu ids], 9 opcodes, MsgPack, WireMetadata/Documentation, golden VolumeMeter)!\n",
		coverage.publishedRequests.size(), coverage.privateRequests.size(), coverage.events.size(),
		enums.enumCount, enums.identifierCount);
	return 0;
}
