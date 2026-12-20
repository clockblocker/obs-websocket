#include "../protocol_test_verify.h"

#include <type_traits>

#include <rfl/json/to_schema.hpp>

#include "protocol/catalog/requests/Inputs.h"
#include "protocol/procedures/Inputs.h"

namespace ObsWebSocket::ProtocolTest {

using namespace ObsWebSocket::Protocol;

void RunRequestTests_Inputs(CategoryCoverage &cov)
{
	using InputsCatalog = TestDocCatalog<InputsRequestDocs>;
	using InputsDocs = rfl::CatalogDocs<InputsCatalog>;
	VerifyPublishedRequestGroup<InputsRequestProcedures, InputsCatalog>(cov);

	// Direct selector alias identity + rfl::Flatten inherited docs vs local overrides
	static_assert(std::is_same_v<GetInputMuteRequest, InputSelector>);
	static_assert(std::is_same_v<GetInputAudioTracksRequest, InputSelector>);

	rfl::for_each_field<SetInputAudioTracksRequest, InputsDocs>([](const auto &fd) {
		if (fd.name == "inputName")
			OBS_CHECK(fd.description == "Name of the input");
		else if (fd.name == "inputUuid")
			OBS_CHECK(fd.description == "UUID of the input");
		else if (fd.name == "inputAudioTracks")
			OBS_CHECK(fd.description == "Track settings to apply");
	});
	rfl::for_each_field<SetInputMuteRequest, InputsDocs>([](const auto &fd) {
		if (fd.name == "inputName")
			OBS_CHECK(fd.description == "Name of the input to set the mute state of");
		else if (fd.name == "inputUuid")
			OBS_CHECK(fd.description == "UUID of the input to set the mute state of");
	});
	const std::string tracksDefault = rfl::json::to_schema<SetInputAudioTracksRequest>();
	const std::string tracksCatalog = rfl::json::to_schema<SetInputAudioTracksRequest, InputsDocs>();
	OBS_CHECK(tracksDefault.find("Name of the input") == std::string::npos);
	OBS_CHECK(tracksCatalog.find("Name of the input") != std::string::npos);
	OBS_CHECK(tracksCatalog.find("Track settings to apply") != std::string::npos);
}

} // namespace ObsWebSocket::ProtocolTest
