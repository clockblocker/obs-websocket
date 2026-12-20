#include "../protocol_test_verify.h"

#include <type_traits>

#include <rfl/json/to_schema.hpp>

#include "protocol/catalog/requests/SceneItems.h"
#include "protocol/procedures/SceneItems.h"

namespace ObsWebSocket::ProtocolTest {

using namespace ObsWebSocket::Protocol;

void RunRequestTests_SceneItems(CategoryCoverage &cov)
{
	using SceneItemsCatalog = TestDocCatalog<SceneItemsRequestDocs>;
	using SceneItemsDocs = rfl::CatalogDocs<SceneItemsCatalog>;
	VerifyPublishedRequestGroup<SceneItemsRequestProcedures, SceneItemsCatalog>(cov);
	VerifyPrivateRequestGroup<SceneItemsPrivateRequestProcedures>(cov);

	// Direct selector alias identity + rfl::Flatten inherited docs
	static_assert(std::is_same_v<GetSceneItemTransformRequest, SceneItemSelector>);
	static_assert(std::is_same_v<GetSceneItemListRequest, SceneSelector>);

	size_t transformFields = 0;
	rfl::for_each_field<SetSceneItemTransformRequest, SceneItemsDocs>([&](const auto &fd) {
		++transformFields;
		if (fd.name == "sceneItemId")
			OBS_CHECK(fd.description == "Numeric ID of the scene item");
		else if (fd.name == "sceneName")
			OBS_CHECK(fd.description == "Name of the scene the item is in");
		else
			OBS_CHECK(!fd.description.empty());
	});
	OBS_CHECK(transformFields == 5);

	const std::string defaultSchema = rfl::json::to_schema<SetSceneItemTransformRequest>();
	const std::string catalogSchema = rfl::json::to_schema<SetSceneItemTransformRequest, SceneItemsDocs>();
	OBS_CHECK(defaultSchema.find("Numeric ID of the scene item") == std::string::npos);
	OBS_CHECK(catalogSchema.find("Numeric ID of the scene item") != std::string::npos);
	OBS_CHECK(catalogSchema.find("Object containing scene item transform info to update") != std::string::npos);
}

} // namespace ObsWebSocket::ProtocolTest
