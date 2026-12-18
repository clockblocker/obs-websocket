cmake_minimum_required(VERSION 3.28...3.30)

set(obs-websocket_VERSION 5.7.6)
set(OBS_WEBSOCKET_RPC_VERSION 1)

include(cmake/obs-websocket-api.cmake)

option(ENABLE_WEBSOCKET "Enable building OBS with websocket plugin" ON)
option(OBS_WS_REQUEST_HANDLER_PCH "Use a private precompiled header for the 14 RequestHandler_*.cpp modules" OFF)
if(NOT ENABLE_WEBSOCKET)
  target_disable(obs-websocket)
  return()
endif()

# Find Qt
find_package(Qt6 REQUIRED Core Widgets Svg Network)

# Fetch reflect-cpp (native zero-DOM JSON, Metadata, SchemaName, RPC contracts)
include(cmake/reflect-cpp.cmake)

# Find qrcodegencpp
set(CMAKE_FIND_PACKAGE_PREFER_CONFIG ON)
find_package(qrcodegencpp REQUIRED)
set(CMAKE_FIND_PACKAGE_PREFER_CONFIG OFF)

# Find WebSocket++
find_package(Websocketpp 0.8 REQUIRED)

# Find Asio
find_package(Asio 1.12.1 REQUIRED)

add_library(obs-websocket MODULE)
add_library(OBS::websocket ALIAS obs-websocket)

target_sources(
  obs-websocket
  PRIVATE # cmake-format: sortable
          src/Config.cpp
          src/Config.h
          src/forms/ConnectInfo.cpp
          src/forms/ConnectInfo.h
          src/forms/resources.qrc
          src/forms/SettingsDialog.cpp
          src/forms/SettingsDialog.h
          src/obs-websocket.cpp
          src/obs-websocket.h
          src/WebSocketApi.cpp
          src/WebSocketApi.h)

target_sources(
  obs-websocket
  PRIVATE # cmake-format: sortable
          src/websocketserver/rpc/WebSocketSession.h
          src/websocketserver/types/WebSocketCloseCode.h
          src/websocketserver/types/WebSocketOpCode.h
          src/websocketserver/WebSocketServer.cpp
          src/websocketserver/WebSocketServer.h
          src/websocketserver/WebSocketServer_Protocol.cpp)

target_sources(
  obs-websocket
  PRIVATE # cmake-format: sortable
          src/eventhandler/EventHandler.cpp
          src/eventhandler/EventHandler.h
          src/eventhandler/EventHandler_Canvases.cpp
          src/eventhandler/EventHandler_Config.cpp
          src/eventhandler/EventHandler_Filters.cpp
          src/eventhandler/EventHandler_General.cpp
          src/eventhandler/EventHandler_Inputs.cpp
          src/eventhandler/EventHandler_MediaInputs.cpp
          src/eventhandler/EventHandler_Outputs.cpp
          src/eventhandler/EventHandler_SceneItems.cpp
          src/eventhandler/EventHandler_Scenes.cpp
          src/eventhandler/EventHandler_Transitions.cpp
          src/eventhandler/EventHandler_Ui.cpp
          src/eventhandler/types/EventSubscription.h)

target_sources(
  obs-websocket
  PRIVATE # cmake-format: sortable
          src/protocol/Catalog.h
          src/protocol/CatalogExporter.h
          src/protocol/CommonTypes.h
          src/protocol/ContractMeta.h
          src/protocol/EnumWireNames.h
          src/protocol/Enums.h
          src/protocol/EnvelopeCodec.h
          src/protocol/Envelopes.h
          src/protocol/EventRuntime.h
          src/protocol/Events.h
          src/protocol/MsgPack.cpp
          src/protocol/MsgPack.h
          src/protocol/ObsProtocolEnums.h
          src/protocol/RawJsonHelpers.h
          src/protocol/RequestCodec.cpp
          src/protocol/RequestCodec.h
          src/protocol/RequestCodecCore.h
          src/protocol/Requests.h
          src/protocol/catalog/CatalogMeta.h
          src/protocol/catalog/CommonProse.h
          src/protocol/catalog/EnumCatalog.h
          src/protocol/catalog/SelectorProse.h
          src/protocol/catalog/events/Canvases.h
          src/protocol/catalog/events/Config.h
          src/protocol/catalog/events/Filters.h
          src/protocol/catalog/events/General.h
          src/protocol/catalog/events/Inputs.h
          src/protocol/catalog/events/MediaInputs.h
          src/protocol/catalog/events/Outputs.h
          src/protocol/catalog/events/SceneItems.h
          src/protocol/catalog/events/Scenes.h
          src/protocol/catalog/events/Transitions.h
          src/protocol/catalog/events/Ui.h
          src/protocol/catalog/requests/Canvases.h
          src/protocol/catalog/requests/Config.h
          src/protocol/catalog/requests/Filters.h
          src/protocol/catalog/requests/General.h
          src/protocol/catalog/requests/Inputs.h
          src/protocol/catalog/requests/MediaInputs.h
          src/protocol/catalog/requests/Outputs.h
          src/protocol/catalog/requests/Record.h
          src/protocol/catalog/requests/SceneItems.h
          src/protocol/catalog/requests/Scenes.h
          src/protocol/catalog/requests/Sources.h
          src/protocol/catalog/requests/Stream.h
          src/protocol/catalog/requests/Transitions.h
          src/protocol/catalog/requests/Ui.h
          src/protocol/events/Canvases.h
          src/protocol/events/Config.h
          src/protocol/events/Filters.h
          src/protocol/events/General.h
          src/protocol/events/Inputs.h
          src/protocol/events/MediaInputs.h
          src/protocol/events/Outputs.h
          src/protocol/events/SceneItems.h
          src/protocol/events/Scenes.h
          src/protocol/events/Transitions.h
          src/protocol/events/Ui.h
          src/protocol/procedures/Canvases.h
          src/protocol/procedures/Config.h
          src/protocol/procedures/Filters.h
          src/protocol/procedures/General.h
          src/protocol/procedures/Inputs.h
          src/protocol/procedures/MediaInputs.h
          src/protocol/procedures/Outputs.h
          src/protocol/procedures/Record.h
          src/protocol/procedures/SceneItems.h
          src/protocol/procedures/Scenes.h
          src/protocol/procedures/Sources.h
          src/protocol/procedures/Stream.h
          src/protocol/procedures/Transitions.h
          src/protocol/procedures/Ui.h
          src/protocol/requests/Canvases.h
          src/protocol/requests/Config.h
          src/protocol/requests/Filters.h
          src/protocol/requests/General.h
          src/protocol/requests/Inputs.h
          src/protocol/requests/MediaInputs.h
          src/protocol/requests/Outputs.h
          src/protocol/requests/Record.h
          src/protocol/requests/SceneItems.h
          src/protocol/requests/Scenes.h
          src/protocol/requests/Sources.h
          src/protocol/requests/Stream.h
          src/protocol/requests/Transitions.h
          src/protocol/requests/Ui.h
          src/protocol/types/Audio.h
          src/protocol/types/DynamicObject.h
          src/protocol/types/EmptyPayload.h
          src/protocol/types/Filters.h
          src/protocol/types/ListProperty.h
          src/protocol/types/Literals.h
          src/protocol/types/Outputs.h
          src/protocol/types/SceneItems.h
          src/protocol/types/SceneTransform.h
          src/protocol/types/Scenes.h
          src/protocol/types/Selectors.h
          src/protocol/types/Stats.h
          src/protocol/types/StatsSession.h
          src/protocol/types/Transitions.h
          src/protocol/types/Ui.h
          src/protocol/types/Validation.h
          src/protocol/types/Video.h
          src/protocol/types/VolumeMeter.h)

set(_obs_ws_request_handler_sources
    # cmake-format: sortable
    src/requesthandler/RequestHandler_Canvases.cpp
    src/requesthandler/RequestHandler_Config.cpp
    src/requesthandler/RequestHandler_Filters.cpp
    src/requesthandler/RequestHandler_General.cpp
    src/requesthandler/RequestHandler_Inputs.cpp
    src/requesthandler/RequestHandler_MediaInputs.cpp
    src/requesthandler/RequestHandler_Outputs.cpp
    src/requesthandler/RequestHandler_Record.cpp
    src/requesthandler/RequestHandler_SceneItems.cpp
    src/requesthandler/RequestHandler_Scenes.cpp
    src/requesthandler/RequestHandler_Sources.cpp
    src/requesthandler/RequestHandler_Stream.cpp
    src/requesthandler/RequestHandler_Transitions.cpp
    src/requesthandler/RequestHandler_Ui.cpp)

target_sources(
  obs-websocket
  PRIVATE # cmake-format: sortable
          src/requesthandler/RequestBatchHandler.cpp
          src/requesthandler/RequestBatchHandler.h
          src/requesthandler/RequestHandler.cpp
          src/requesthandler/RequestHandler.h
          src/requesthandler/rpc/Binding.h
          src/requesthandler/rpc/BindingType.h
          src/requesthandler/rpc/Request.cpp
          src/requesthandler/rpc/Request.h
          src/requesthandler/rpc/RequestBatchRequest.cpp
          src/requesthandler/rpc/RequestBatchRequest.h
          src/requesthandler/rpc/RequestResult.cpp
          src/requesthandler/rpc/RequestResult.h
          src/requesthandler/rpc/RpcResult.h
          src/requesthandler/rpc/TypedRequest.h
          src/requesthandler/types/RequestBatchExecutionType.h
          src/requesthandler/types/RequestStatus.h)

target_sources(
  obs-websocket
  PRIVATE # cmake-format: sortable
          src/utils/Compat.cpp
          src/utils/Compat.h
          src/utils/Crypto.cpp
          src/utils/Crypto.h
          src/utils/Json.cpp
          src/utils/Json.h
          src/utils/Obs.cpp
          src/utils/Obs.h
          src/utils/ObsEnumConvert.h
          src/utils/Obs_ActionHelper.cpp
          src/utils/Obs_ActionHelper.h
          src/utils/Obs_ArrayHelper.cpp
          src/utils/Obs_ArrayHelper.h
          src/utils/Obs_ArrayHelper_SceneItems.h
          src/utils/Obs_Common.h
          src/utils/Obs_NumberHelper.cpp
          src/utils/Obs_NumberHelper.h
          src/utils/Obs_ObjectHelper.cpp
          src/utils/Obs_ObjectHelper.h
          src/utils/Obs_SearchHelper.cpp
          src/utils/Obs_SearchHelper.h
          src/utils/Obs_StringHelper.cpp
          src/utils/Obs_StringHelper.h
          src/utils/Obs_VolumeMeter.cpp
          src/utils/Obs_VolumeMeter.h
          src/utils/Obs_VolumeMeter_Helpers.h
          src/utils/Platform.cpp
          src/utils/Platform.h
          src/utils/Utils.h)

configure_file(src/plugin-macros.h.in plugin-macros.generated.h)
target_sources(obs-websocket PRIVATE plugin-macros.generated.h)

set(_obs_ws_compile_definitions
    ASIO_STANDALONE $<$<BOOL:${PLUGIN_TESTS}>:PLUGIN_TESTS> $<$<PLATFORM_ID:Windows>:_WEBSOCKETPP_CPP11_STL_>
    $<$<PLATFORM_ID:Windows>:_WIN32_WINNT=0x0603>)

target_compile_definitions(obs-websocket PRIVATE ${_obs_ws_compile_definitions})

set(_obs_ws_compile_options
    $<$<PLATFORM_ID:Windows>:/wd4267>
    $<$<PLATFORM_ID:Windows>:/wd4996>
    $<$<COMPILE_LANG_AND_ID:CXX,GNU,AppleClang,Clang>:-Wall>
    $<$<COMPILE_LANG_AND_ID:CXX,GNU,AppleClang,Clang>:-Wno-error=float-conversion>
    $<$<COMPILE_LANG_AND_ID:CXX,GNU,AppleClang,Clang>:-Wno-error=shadow>
    $<$<COMPILE_LANG_AND_ID:CXX,GNU>:-Wno-error=format-overflow>
    $<$<COMPILE_LANG_AND_ID:CXX,GNU>:-Wno-error=int-conversion>
    $<$<COMPILE_LANG_AND_ID:CXX,GNU>:-Wno-error=comment>
    $<$<COMPILE_LANG_AND_ID:CXX,GNU>:-Wno-error=deprecated-declarations>
    $<$<COMPILE_LANG_AND_ID:CXX,AppleClang,Clang>:-Wno-error=null-pointer-subtraction>
    $<$<COMPILE_LANG_AND_ID:CXX,AppleClang,Clang>:-Wno-error=deprecated-declarations>
    $<$<COMPILE_LANG_AND_ID:CXX,AppleClang,Clang>:-Wno-error=implicit-int-conversion>
    $<$<COMPILE_LANG_AND_ID:CXX,AppleClang,Clang>:-Wno-error=shorten-64-to-32>
    $<$<COMPILE_LANG_AND_ID:CXX,AppleClang,Clang>:-Wno-comma>
    $<$<COMPILE_LANG_AND_ID:CXX,AppleClang,Clang>:-Wno-quoted-include-in-framework-header>)

target_compile_options(obs-websocket PRIVATE ${_obs_ws_compile_options})

target_compile_features(obs-websocket PRIVATE cxx_std_20)

set(_obs_ws_common_link_libraries
    OBS::libobs
    OBS::frontend-api
    OBS::websocket-api
    Qt::Core
    Qt::Widgets
    Qt::Svg
    Qt::Network
    reflectcpp::reflectcpp
    Websocketpp::Websocketpp
    Asio::Asio)

target_link_libraries(obs-websocket PRIVATE ${_obs_ws_common_link_libraries} qrcodegencpp::qrcodegencpp)

if(OBS_WS_REQUEST_HANDLER_PCH AND NOT CMAKE_DISABLE_PRECOMPILE_HEADERS)
  # Isolate the private PCH in an AUTOMOC-free OBJECT library so Qt autogen
  # (mocs_compilation.cpp), forms/*.cpp, EventHandler_*.cpp, and rfl-free TUs
  # never inherit RequestHandler.h / reflect-cpp headers.
  add_library(obs-websocket-request-handlers OBJECT ${_obs_ws_request_handler_sources})
  set_target_properties(
    obs-websocket-request-handlers
    PROPERTIES POSITION_INDEPENDENT_CODE ON
               AUTOMOC OFF
               AUTOUIC OFF
               AUTORCC OFF)
  target_include_directories(obs-websocket-request-handlers PRIVATE "${CMAKE_CURRENT_BINARY_DIR}")
  target_compile_definitions(obs-websocket-request-handlers PRIVATE ${_obs_ws_compile_definitions})
  target_compile_options(obs-websocket-request-handlers PRIVATE ${_obs_ws_compile_options})
  target_compile_features(obs-websocket-request-handlers PRIVATE cxx_std_20)
  target_link_libraries(obs-websocket-request-handlers PRIVATE ${_obs_ws_common_link_libraries})
  target_precompile_headers(
    obs-websocket-request-handlers
    PRIVATE src/requesthandler/RequestHandler.h
            src/requesthandler/rpc/Binding.h
            src/requesthandler/rpc/TypedRequest.h)
  target_link_libraries(obs-websocket PRIVATE obs-websocket-request-handlers)
else()
  target_sources(obs-websocket PRIVATE ${_obs_ws_request_handler_sources})
endif()

target_link_options(obs-websocket PRIVATE $<$<PLATFORM_ID:Windows>:/IGNORE:4099>)

set_target_properties_obs(
  obs-websocket
  PROPERTIES FOLDER plugins
             PREFIX ""
             AUTOMOC ON
             AUTOUIC ON
             AUTORCC ON)

if(OS_WINDOWS)
  configure_file(cmake/windows/obs-module.rc.in obs-websocket.rc)
  target_sources(obs-websocket PRIVATE obs-websocket.rc)
  set_property(
    TARGET obs-websocket
    APPEND
    PROPERTY AUTORCC_OPTIONS --format-version 1)
endif()
