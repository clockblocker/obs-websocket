/*
obs-websocket
Copyright (C) 2016-2021 Stephane Lepin <stephane.lepin@gmail.com>
Copyright (C) 2020-2021 Kyle Manning <tt2468@gmail.com>

This program is free software; you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation; either version 2 of the License, or
(at your option) any later version.

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License along
with this program. If not, see <https://www.gnu.org/licenses/>
*/

#pragma once

#include <optional>

#include "Validation.h"

namespace ObsWebSocket::Protocol {

/// Shared target selectors reused directly (via type aliases for selector-only
/// requests) or composed via `rfl::Flatten` (for requests with extra fields).

struct InputSelector {
	std::optional<NonEmptyString> canvasUuid;
	std::optional<NonEmptyString> inputName;
	std::optional<NonEmptyString> inputUuid;
};

struct SceneSelector {
	std::optional<NonEmptyString> canvasUuid;
	std::optional<NonEmptyString> sceneName;
	std::optional<NonEmptyString> sceneUuid;
};

struct SceneItemSelector {
	std::optional<NonEmptyString> canvasUuid;
	std::optional<NonEmptyString> sceneName;
	std::optional<NonEmptyString> sceneUuid;
	NonNegativeInt sceneItemId;
};

struct SourceSelector {
	std::optional<NonEmptyString> canvasUuid;
	std::optional<NonEmptyString> sourceName;
	std::optional<NonEmptyString> sourceUuid;
};

struct SourceFilterSelector {
	std::optional<NonEmptyString> canvasUuid;
	std::optional<NonEmptyString> sourceName;
	std::optional<NonEmptyString> sourceUuid;
	NonEmptyString filterName;
};

struct OutputSelector {
	NonEmptyString outputName;
};

struct ProfileSelector {
	NonEmptyString profileName;
};

struct SceneCollectionSelector {
	NonEmptyString sceneCollectionName;
};

} // namespace ObsWebSocket::Protocol
