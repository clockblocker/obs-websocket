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

#include <cstdint>
#include <string>

#include <rfl/Size.hpp>
#include <rfl/Validator.hpp>
#include <rfl/comparisons.hpp>

#include "EmptyPayload.h"

namespace ObsWebSocket::Protocol {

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

} // namespace ObsWebSocket::Protocol
