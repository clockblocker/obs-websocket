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

#include <array>
#include <cstdint>
#include <limits>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

#include <rfl/Extend.hpp>
#include <rfl/Field.hpp>
#include <rfl/Generic.hpp>
#include <rfl/Metadata.hpp>
#include <rfl/Omit.hpp>
#include <rfl/Omittable.hpp>
#include <rfl/Partial.hpp>
#include <rfl/Pick.hpp>
#include <rfl/Present.hpp>
#include <rfl/Readonly.hpp>
#include <rfl/Ref.hpp>
#include <rfl/Required.hpp>
#include <rfl/Result.hpp>
#include <rfl/SchemaName.hpp>
#include <rfl/Size.hpp>
#include <rfl/Validator.hpp>
#include <rfl/Variant.hpp>
#include <rfl/comparisons.hpp>
#include <rfl/json/Raw.hpp>

#include "Enums.h"
#include "RawJsonHelpers.h"

namespace ObsWebSocket::Protocol {

// ============================================================================
// Zero-DOM validated dynamic JSON object wrappers
// ============================================================================
// Distinct from bare `rfl::json::Raw` (which represents `Any`, e.g. persistent
// data slot values): these validate at parse time that the JSON value is an
// object (and optionally non-empty) without allocating any intermediate DOM.
//
// Note: `ComparableRawJson` provides `operator<=>` around `rfl::json::Raw`
// because upstream `rfl::Validator::operator<=>` (`rfl/Validator.hpp:234`) is
// unconstrained (`_v1.value() <=> _v2.value()`), causing a hard error when
// `rfl::Present<std::optional<rfl::Validator<rfl::json::Raw, ...>>>` checks
// `std::three_way_comparable_with` via `Present::operator<=> = default`.

struct ComparableRawJson {
	using ReflectionType = rfl::json::Raw;

	rfl::json::Raw raw;

	ComparableRawJson() : raw(rfl::json::Raw::from_trusted_string("{}")) {}
	ComparableRawJson(rfl::json::Raw r) noexcept : raw(std::move(r)) {}

	const rfl::json::Raw &reflection() const noexcept { return raw; }
	const std::string &str() const noexcept { return raw.str(); }

	bool operator==(const ComparableRawJson &other) const noexcept { return raw == other.raw; }
	auto operator<=>(const ComparableRawJson &other) const noexcept { return raw.str() <=> other.raw.str(); }
};

struct NonNullJsonConstraint {
	static rfl::Result<ComparableRawJson> validate(ComparableRawJson raw) noexcept
	{
		if (IsRawJsonNull(raw.str()))
			return rfl::error("Field is required.");
		return raw;
	}

	template <class T>
	static rfl::parsing::schema::ValidationType to_schema()
	{
		return rfl::parsing::schema::ValidationType{rfl::parsing::schema::ValidationType::AllOf{}};
	}
};

struct JsonObjectConstraint {
	static rfl::Result<ComparableRawJson> validate(ComparableRawJson raw) noexcept
	{
		if (!IsRawJsonObject(raw.str()))
			return rfl::error("Could not cast to Object.");
		return raw;
	}

	template <class T>
	static rfl::parsing::schema::ValidationType to_schema()
	{
		return rfl::parsing::schema::ValidationType{rfl::parsing::schema::ValidationType::AllOf{}};
	}
};

struct NonEmptyJsonObjectConstraint {
	static rfl::Result<ComparableRawJson> validate(ComparableRawJson raw) noexcept
	{
		if (!IsRawJsonObject(raw.str()))
			return rfl::error("Could not cast to Object.");
		if (IsRawJsonEmptyObject(raw.str()))
			return rfl::error("Size validation failed: object must not be empty.");
		return raw;
	}

	template <class T>
	static rfl::parsing::schema::ValidationType to_schema()
	{
		return rfl::parsing::schema::ValidationType{rfl::parsing::schema::ValidationType::Size{
			.size_limit_ = rfl::Ref<rfl::parsing::schema::ValidationType>::make(
				rfl::parsing::schema::ValidationType{rfl::parsing::schema::ValidationType::Minimum{
					.value_ = rfl::Variant<double, int>(1),
				}})}};
	}
};

using NonNullRawJson = rfl::Validator<ComparableRawJson, NonNullJsonConstraint>;
using RawJsonObject = rfl::Validator<ComparableRawJson, JsonObjectConstraint>;
using NonEmptyRawJsonObject = rfl::Validator<ComparableRawJson, NonEmptyJsonObjectConstraint>;

inline RawJsonObject MakeEmptyRawJsonObject()
{
	return RawJsonObject(ComparableRawJson(rfl::json::Raw::from_trusted_string("{}")));
}

inline RawJsonObject MakeRawJsonObjectFromTrusted(std::string jsonObj)
{
	if (!IsRawJsonObject(jsonObj))
		return MakeEmptyRawJsonObject();
	return RawJsonObject(ComparableRawJson(rfl::json::Raw::from_trusted_string(std::move(jsonObj))));
}

// ============================================================================
// Shared validated scalar aliases (single source of truth for runtime + docs)
// ============================================================================

using NonEmptyString = rfl::Validator<std::string, rfl::Size<rfl::Minimum<1>>>;
using SleepMillis = rfl::Validator<int64_t, rfl::Minimum<0>, rfl::Maximum<50000>>;
using SleepFrames = rfl::Validator<int64_t, rfl::Minimum<0>, rfl::Maximum<10000>>;
using NonNegativeInt = rfl::Validator<int64_t, rfl::Minimum<0>>;
using FilterIndex = rfl::Validator<int64_t, rfl::Minimum<0>, rfl::Maximum<8192>>;
using SceneItemIndex = rfl::Validator<int64_t, rfl::Minimum<0>, rfl::Maximum<8192>>;
using SearchOffset = rfl::Validator<int64_t, rfl::Minimum<-1>>;
using VideoFpsComponent = rfl::Validator<uint32_t, rfl::Minimum<1>>;
using VideoResolution = rfl::Validator<uint32_t, rfl::Minimum<8>, rfl::Maximum<4096>>;
using ScreenshotDimension = rfl::Validator<uint32_t, rfl::Minimum<8>, rfl::Maximum<4096>>;
using ScreenshotQuality = rfl::Validator<int, rfl::Minimum<-1>, rfl::Maximum<100>>;
using VolumeMul = rfl::Validator<double, rfl::Minimum<0>, rfl::Maximum<20>>;
using VolumeDb = rfl::Validator<double, rfl::Minimum<-100>, rfl::Maximum<26>>;
using NormalizedFloat = rfl::Validator<double, rfl::Minimum<0.0>, rfl::Maximum<1.0>>;
using AudioSyncOffset = rfl::Validator<int64_t, rfl::Minimum<-950>, rfl::Maximum<20000>>;
using TransitionDuration = rfl::Validator<int64_t, rfl::Minimum<50>, rfl::Maximum<20000>>;
using MonitorIndex = rfl::Validator<int, rfl::Minimum<-1>, rfl::Maximum<9>>;

using TransformPosition = rfl::Validator<double, rfl::Minimum<-90001.0>, rfl::Maximum<90001.0>>;
using TransformRotation = rfl::Validator<double, rfl::Minimum<-360.0>, rfl::Maximum<360.0>>;
using TransformBoundsDim = rfl::Validator<double, rfl::Minimum<1.0>, rfl::Maximum<90001.0>>;
using TransformCrop = rfl::Validator<double, rfl::Minimum<0.0>, rfl::Maximum<100000.0>>;

// ============================================================================
// Shared domain DTOs (reused across requests, events, and OBS helpers)
// ============================================================================

/// Empty payload for parameterless requests and void responses/events.
struct EmptyPayload {};

/// Key modifier flags nested inside `TriggerHotkeyByKeySequenceRequest`.
struct KeyModifiers {
	std::optional<bool> shift;
	std::optional<bool> control;
	std::optional<bool> alt;
	std::optional<bool> command;
};

/// Video settings for a canvas (all 6 fields are present and nullable when
/// the canvas has no video info configured).
struct CanvasVideoSettings {
	rfl::Present<std::optional<uint32_t>> fpsNumerator;
	rfl::Present<std::optional<uint32_t>> fpsDenominator;
	rfl::Present<std::optional<uint32_t>> baseWidth;
	rfl::Present<std::optional<uint32_t>> baseHeight;
	rfl::Present<std::optional<uint32_t>> outputWidth;
	rfl::Present<std::optional<uint32_t>> outputHeight;
};

struct CanvasFlags {
	bool MAIN = false;
	bool ACTIVATE = false;
	bool MIX_AUDIO = false;
	bool SCENE_REF = false;
	bool EPHEMERAL = false;
};

struct CanvasEntry {
	std::string canvasName;
	std::string canvasUuid;
	CanvasFlags canvasFlags;
	CanvasVideoSettings canvasVideoSettings;
};

/// Scene object returned by `GetSceneList` and `SceneListChanged`.
/// `sceneIndex` is an integer for main-canvas scenes and explicit `null` for
/// non-main-canvas scenes (`GetCanvasSceneList`).
struct SceneEntry {
	std::string sceneName;
	std::string sceneUuid;
	rfl::Present<std::optional<int64_t>> sceneIndex;
};

/// Full transform and crop info returned by `GetSceneItemTransform`,
/// `GetSceneItemList`, and `SceneItemTransformChanged`.
struct SceneItemTransform {
	float sourceWidth = 0.0f;
	float sourceHeight = 0.0f;
	float positionX = 0.0f;
	float positionY = 0.0f;
	float rotation = 0.0f;
	float scaleX = 0.0f;
	float scaleY = 0.0f;
	float width = 0.0f;
	float height = 0.0f;
	uint32_t alignment = 0;
	ObsBoundsType boundsType = ObsBoundsType::OBS_BOUNDS_NONE;
	uint32_t boundsAlignment = 0;
	float boundsWidth = 0.0f;
	float boundsHeight = 0.0f;
	int cropLeft = 0;
	int cropRight = 0;
	int cropTop = 0;
	int cropBottom = 0;
	bool cropToBounds = false;
};

/// Writable partial transform patch accepted by `SetSceneItemTransform`.
/// Uses `std::optional` so explicit `null` matches `Request::Contains` semantics
/// while present values are validated with exact OBS bounds.
struct SceneItemTransformPatch {
	std::optional<TransformPosition> positionX;
	std::optional<TransformPosition> positionY;
	std::optional<TransformRotation> rotation;
	std::optional<double> scaleX;
	std::optional<TransformPosition> scaleY;
	std::optional<uint32_t> alignment;
	std::optional<ObsBoundsType> boundsType;
	std::optional<uint32_t> boundsAlignment;
	std::optional<TransformBoundsDim> boundsWidth;
	std::optional<TransformBoundsDim> boundsHeight;
	std::optional<TransformCrop> cropLeft;
	std::optional<TransformCrop> cropRight;
	std::optional<TransformCrop> cropTop;
	std::optional<TransformCrop> cropBottom;
	std::optional<bool> cropToBounds;
};

/// Full scene item object returned by `GetSceneItemList` and `GetGroupSceneItemList`.
struct SceneItemEntry {
	int64_t sceneItemId = 0;
	size_t sceneItemIndex = 0;
	bool sceneItemEnabled = false;
	bool sceneItemLocked = false;
	SceneItemTransform sceneItemTransform;
	ObsBlendingType sceneItemBlendMode = ObsBlendingType::OBS_BLEND_NORMAL;
	ObsBlendingMethod sceneItemBlendMethod = ObsBlendingMethod::OBS_BLEND_METHOD_DEFAULT;
	std::string sourceName;
	std::string sourceUuid;
	ObsSourceType sourceType = ObsSourceType::OBS_SOURCE_TYPE_INPUT;
	rfl::Present<std::optional<std::string>> inputKind;
	rfl::Present<std::optional<bool>> isGroup;
};

/// Basic scene item projection (`{ sceneItemId, sceneItemIndex }`) used in
/// `SceneItemListReindexed` — derived directly from `SceneItemEntry` via `rfl::Pick`.
using SceneItemBasic = rfl::Pick<SceneItemEntry, "sceneItemId", "sceneItemIndex">;

struct InputEntry {
	std::string inputName;
	std::string inputUuid;
	std::string inputKind;
	std::string unversionedInputKind;
	uint32_t inputKindCaps = 0;
};

/// Audio tracks map (`{"1": bool, ..., "6": bool}`) using out-of-band
/// `rfl::Metadata` wire renames.
struct InputAudioTracks {
	bool track1 = false;
	bool track2 = false;
	bool track3 = false;
	bool track4 = false;
	bool track5 = false;
	bool track6 = false;
};

/// Nullable audio track patch accepted by `SetInputAudioTracks`.
struct InputAudioTracksPatch {
	std::optional<bool> track1;
	std::optional<bool> track2;
	std::optional<bool> track3;
	std::optional<bool> track4;
	std::optional<bool> track5;
	std::optional<bool> track6;
};

struct ListPropertyItem {
	std::string itemName;
	bool itemEnabled = false;
	rfl::Present<std::optional<rfl::Generic>> itemValue;
};

struct SceneTransitionEntry {
	std::string transitionName;
	std::string transitionUuid;
	std::string transitionKind;
	bool transitionFixed = false;
	bool transitionConfigurable = false;
};

struct SourceFilterEntry {
	bool filterEnabled = false;
	size_t filterIndex = 0;
	std::string filterKind;
	std::string filterName;
	RawJsonObject filterSettings = MakeEmptyRawJsonObject();
};

/// Single-filter view derived from `SourceFilterEntry` via `rfl::Omit`.
using SourceFilterDetail = rfl::Omit<SourceFilterEntry, "filterName">;

// Uses rfl::Metadata wire renames so member names never collide with libobs
// C macros (`#define OBS_OUTPUT_VIDEO ...`, etc.).
struct OutputFlags {
	bool audio = false;
	bool video = false;
	bool encoded = false;
	bool multiTrack = false;
	bool service = false;
};

struct OutputEntry {
	std::string outputName;
	std::string outputKind;
	uint32_t outputWidth = 0;
	uint32_t outputHeight = 0;
	bool outputActive = false;
	OutputFlags outputFlags;
};

/// Core OBS statistics produced by `Utils::Obs::ObjectHelper::GetStats()`.
struct ObsStats {
	double cpuUsage = 0.0;
	double memoryUsage = 0.0;
	double availableDiskSpace = 0.0;
	double activeFps = 0.0;
	double averageFrameRenderTime = 0.0;
	uint32_t renderSkippedFrames = 0;
	uint32_t renderTotalFrames = 0;
	uint32_t outputSkippedFrames = 0;
	uint32_t outputTotalFrames = 0;
};

/// Session message count fields appended to `ObsStats` for `GetStatsResponse`.
struct SessionMessageCounts {
	rfl::Present<std::optional<uint64_t>> webSocketSessionIncomingMessages;
	rfl::Present<std::optional<uint64_t>> webSocketSessionOutgoingMessages;
};

/// Immutable snapshot view of `ObsStats` via `rfl::Readonly`.
using ReadonlyObsStats = rfl::Readonly<ObsStats>;

/// Monitor entry returned by `GetMonitorList`.
struct MonitorEntry {
	std::string monitorName;
	int monitorIndex = 0;
	int monitorWidth = 0;
	int monitorHeight = 0;
	int monitorPositionX = 0;
	int monitorPositionY = 0;
};

/// Audio meter entry emitted in `InputVolumeMeters`.
struct InputVolumeMeter {
	std::string inputName;
	std::string inputUuid;
	std::vector<std::array<float, 3>> inputLevelsMul;
};

} // namespace ObsWebSocket::Protocol

namespace rfl {

template <>
struct Metadata<ObsWebSocket::Protocol::KeyModifiers> {
	static constexpr std::string_view description = "Object containing key modifiers to apply";
	static constexpr std::array<FieldMeta, 4> fields = {{
		{.name = "shift", .description = "Press Shift"},
		{.name = "control", .description = "Press CTRL"},
		{.name = "alt", .description = "Press ALT"},
		{.name = "command", .description = "Press CMD (Mac)"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::CanvasVideoSettings> {
	static constexpr std::string_view description = "Video settings of an OBS canvas";
	static constexpr std::array<FieldMeta, 6> fields = {{
		{.name = "fpsNumerator", .description = "Numerator of the fractional FPS value"},
		{.name = "fpsDenominator", .description = "Denominator of the fractional FPS value"},
		{.name = "baseWidth", .description = "Width of the base (canvas) resolution in pixels"},
		{.name = "baseHeight", .description = "Height of the base (canvas) resolution in pixels"},
		{.name = "outputWidth", .description = "Width of the output resolution in pixels"},
		{.name = "outputHeight", .description = "Height of the output resolution in pixels"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::InputAudioTracks> {
	static constexpr std::string_view description = "Enable states of OBS audio mixer tracks 1-6";
	static constexpr std::array<FieldMeta, 6> fields = {{
		{.name = "track1", .description = "Audio track 1 enabled", .rename = "1"},
		{.name = "track2", .description = "Audio track 2 enabled", .rename = "2"},
		{.name = "track3", .description = "Audio track 3 enabled", .rename = "3"},
		{.name = "track4", .description = "Audio track 4 enabled", .rename = "4"},
		{.name = "track5", .description = "Audio track 5 enabled", .rename = "5"},
		{.name = "track6", .description = "Audio track 6 enabled", .rename = "6"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::InputAudioTracksPatch> {
	static constexpr std::string_view description = "Partial audio track enable states to apply";
	static constexpr std::array<FieldMeta, 6> fields = {{
		{.name = "track1", .description = "Audio track 1 enabled", .rename = "1"},
		{.name = "track2", .description = "Audio track 2 enabled", .rename = "2"},
		{.name = "track3", .description = "Audio track 3 enabled", .rename = "3"},
		{.name = "track4", .description = "Audio track 4 enabled", .rename = "4"},
		{.name = "track5", .description = "Audio track 5 enabled", .rename = "5"},
		{.name = "track6", .description = "Audio track 6 enabled", .rename = "6"},
	}};
};

template <>
struct Metadata<ObsWebSocket::Protocol::OutputFlags> {
	static constexpr std::array<FieldMeta, 5> fields = {{
		{.name = "audio", .rename = "OBS_OUTPUT_AUDIO"},
		{.name = "video", .rename = "OBS_OUTPUT_VIDEO"},
		{.name = "encoded", .rename = "OBS_OUTPUT_ENCODED"},
		{.name = "multiTrack", .rename = "OBS_OUTPUT_MULTI_TRACK"},
		{.name = "service", .rename = "OBS_OUTPUT_SERVICE"},
	}};
};

template <> struct SchemaName<ObsWebSocket::Protocol::KeyModifiers> { static constexpr std::string_view value = "KeyModifiers"; };
template <> struct SchemaName<ObsWebSocket::Protocol::CanvasVideoSettings> { static constexpr std::string_view value = "CanvasVideoSettings"; };
template <> struct SchemaName<ObsWebSocket::Protocol::CanvasFlags> { static constexpr std::string_view value = "CanvasFlags"; };
template <> struct SchemaName<ObsWebSocket::Protocol::CanvasEntry> { static constexpr std::string_view value = "CanvasEntry"; };
template <> struct SchemaName<ObsWebSocket::Protocol::SceneEntry> { static constexpr std::string_view value = "SceneEntry"; };
template <> struct SchemaName<ObsWebSocket::Protocol::SceneItemTransform> { static constexpr std::string_view value = "SceneItemTransform"; };
template <> struct SchemaName<ObsWebSocket::Protocol::SceneItemTransformPatch> { static constexpr std::string_view value = "SceneItemTransformPatch"; };
template <> struct SchemaName<ObsWebSocket::Protocol::SceneItemEntry> { static constexpr std::string_view value = "SceneItemEntry"; };
template <> struct SchemaName<ObsWebSocket::Protocol::SceneItemBasic> { static constexpr std::string_view value = "SceneItemBasic"; };
template <> struct SchemaName<ObsWebSocket::Protocol::InputEntry> { static constexpr std::string_view value = "InputEntry"; };
template <> struct SchemaName<ObsWebSocket::Protocol::InputAudioTracks> { static constexpr std::string_view value = "InputAudioTracks"; };
template <> struct SchemaName<ObsWebSocket::Protocol::InputAudioTracksPatch> { static constexpr std::string_view value = "InputAudioTracksPatch"; };
template <> struct SchemaName<ObsWebSocket::Protocol::ListPropertyItem> { static constexpr std::string_view value = "ListPropertyItem"; };
template <> struct SchemaName<ObsWebSocket::Protocol::SceneTransitionEntry> { static constexpr std::string_view value = "SceneTransitionEntry"; };
template <> struct SchemaName<ObsWebSocket::Protocol::SourceFilterEntry> { static constexpr std::string_view value = "SourceFilterEntry"; };
template <> struct SchemaName<ObsWebSocket::Protocol::SourceFilterDetail> { static constexpr std::string_view value = "SourceFilterDetail"; };
template <> struct SchemaName<ObsWebSocket::Protocol::OutputFlags> { static constexpr std::string_view value = "OutputFlags"; };
template <> struct SchemaName<ObsWebSocket::Protocol::OutputEntry> { static constexpr std::string_view value = "OutputEntry"; };
template <> struct SchemaName<ObsWebSocket::Protocol::ObsStats> { static constexpr std::string_view value = "ObsStats"; };
template <> struct SchemaName<ObsWebSocket::Protocol::MonitorEntry> { static constexpr std::string_view value = "MonitorEntry"; };
template <> struct SchemaName<ObsWebSocket::Protocol::InputVolumeMeter> { static constexpr std::string_view value = "InputVolumeMeter"; };

} // namespace rfl

namespace ObsWebSocket::Protocol {

/// Strict omittable projection of `InputAudioTracks` via `rfl::Partial` (rejects null),
/// declared after `rfl::Metadata<InputAudioTracks>` so `"1".."6"` wire renames propagate.
using StrictInputAudioTracksPatch = rfl::Partial<InputAudioTracks>;

} // namespace ObsWebSocket::Protocol
