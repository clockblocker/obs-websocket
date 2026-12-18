#pragma once

#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <string>
#include <vector>

#define OBS_CHECK(expr)                                                                                  \
	do {                                                                                             \
		if (!(expr)) {                                                                           \
			std::fprintf(stderr, "CHECK FAILED (%s:%d): %s\n", __FILE__, __LINE__, #expr);   \
			std::abort();                                                                    \
		}                                                                                        \
	} while (0)

namespace ObsWebSocket::ProtocolTest {

struct EnumCoverage {
	size_t enumCount = 0;
	size_t identifierCount = 0;
};

struct CategoryCoverage {
	std::vector<std::string> publishedRequests;
	std::vector<std::string> privateRequests;
	std::vector<std::string> events;
};

std::string ReadWholeFile(const std::string &path);
void CheckJsonMsgPackRoundtrip(const std::string &jsonWire);
std::string RunProtocolExportBinary();

EnumCoverage RunWireAndEnumTests();
void RunValidationAndProjectionTests();
void RunCatalogParityTests(const EnumCoverage &enums, const CategoryCoverage &coverage);

void RunCategoryTests_Canvases(CategoryCoverage &cov);
void RunCategoryTests_Config(CategoryCoverage &cov);
void RunCategoryTests_Filters(CategoryCoverage &cov);
void RunCategoryTests_General(CategoryCoverage &cov);
void RunRequestTests_Inputs(CategoryCoverage &cov);
void RunEventTests_Inputs(CategoryCoverage &cov);
void RunCategoryTests_MediaInputs(CategoryCoverage &cov);
void RunRequestTests_Outputs(CategoryCoverage &cov);
void RunEventTests_Outputs(CategoryCoverage &cov);
void RunCategoryTests_Record(CategoryCoverage &cov);
void RunRequestTests_SceneItems(CategoryCoverage &cov);
void RunEventTests_SceneItems(CategoryCoverage &cov);
void RunCategoryTests_Scenes(CategoryCoverage &cov);
void RunCategoryTests_Sources(CategoryCoverage &cov);
void RunCategoryTests_Stream(CategoryCoverage &cov);
void RunCategoryTests_Transitions(CategoryCoverage &cov);
void RunCategoryTests_Ui(CategoryCoverage &cov);

} // namespace ObsWebSocket::ProtocolTest
