set(OBS_WS_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/../..")

add_library(obs-ws-core STATIC
  # Core plumbing
  "${OBS_WS_ROOT}/src/Config.cpp"
  "${OBS_WS_ROOT}/src/WebSocketApi.cpp"
  "${OBS_WS_ROOT}/src/websocketserver/WebSocketServer_Protocol.cpp"

  # Request RPC & batch engine
  "${OBS_WS_ROOT}/src/requesthandler/RequestBatchHandler.cpp"
  "${OBS_WS_ROOT}/src/requesthandler/RequestHandler.cpp"
  "${OBS_WS_ROOT}/src/requesthandler/rpc/Request.cpp"
  "${OBS_WS_ROOT}/src/requesthandler/rpc/RequestBatchRequest.cpp"
  "${OBS_WS_ROOT}/src/requesthandler/rpc/RequestResult.cpp"

  # All 14 real request handler modules
  "${OBS_WS_ROOT}/src/requesthandler/RequestHandler_Canvases.cpp"
  "${OBS_WS_ROOT}/src/requesthandler/RequestHandler_Config.cpp"
  "${OBS_WS_ROOT}/src/requesthandler/RequestHandler_Filters.cpp"
  "${OBS_WS_ROOT}/src/requesthandler/RequestHandler_General.cpp"
  "${OBS_WS_ROOT}/src/requesthandler/RequestHandler_Inputs.cpp"
  "${OBS_WS_ROOT}/src/requesthandler/RequestHandler_MediaInputs.cpp"
  "${OBS_WS_ROOT}/src/requesthandler/RequestHandler_Outputs.cpp"
  "${OBS_WS_ROOT}/src/requesthandler/RequestHandler_Record.cpp"
  "${OBS_WS_ROOT}/src/requesthandler/RequestHandler_SceneItems.cpp"
  "${OBS_WS_ROOT}/src/requesthandler/RequestHandler_Scenes.cpp"
  "${OBS_WS_ROOT}/src/requesthandler/RequestHandler_Sources.cpp"
  "${OBS_WS_ROOT}/src/requesthandler/RequestHandler_Stream.cpp"
  "${OBS_WS_ROOT}/src/requesthandler/RequestHandler_Transitions.cpp"
  "${OBS_WS_ROOT}/src/requesthandler/RequestHandler_Ui.cpp"

  # All 12 real event handler modules
  "${OBS_WS_ROOT}/src/eventhandler/EventHandler.cpp"
  "${OBS_WS_ROOT}/src/eventhandler/EventHandler_Canvases.cpp"
  "${OBS_WS_ROOT}/src/eventhandler/EventHandler_Config.cpp"
  "${OBS_WS_ROOT}/src/eventhandler/EventHandler_Filters.cpp"
  "${OBS_WS_ROOT}/src/eventhandler/EventHandler_General.cpp"
  "${OBS_WS_ROOT}/src/eventhandler/EventHandler_Inputs.cpp"
  "${OBS_WS_ROOT}/src/eventhandler/EventHandler_MediaInputs.cpp"
  "${OBS_WS_ROOT}/src/eventhandler/EventHandler_Outputs.cpp"
  "${OBS_WS_ROOT}/src/eventhandler/EventHandler_SceneItems.cpp"
  "${OBS_WS_ROOT}/src/eventhandler/EventHandler_Scenes.cpp"
  "${OBS_WS_ROOT}/src/eventhandler/EventHandler_Transitions.cpp"
  "${OBS_WS_ROOT}/src/eventhandler/EventHandler_Ui.cpp"

  # Real utils
  "${OBS_WS_ROOT}/src/utils/Compat.cpp"
  "${OBS_WS_ROOT}/src/utils/Crypto.cpp"
  "${OBS_WS_ROOT}/src/utils/Json.cpp"
  "${OBS_WS_ROOT}/src/utils/Obs_ActionHelper.cpp"
  "${OBS_WS_ROOT}/src/utils/Obs_ArrayHelper.cpp"
  "${OBS_WS_ROOT}/src/utils/Obs_NumberHelper.cpp"
  "${OBS_WS_ROOT}/src/utils/Obs_ObjectHelper.cpp"
  "${OBS_WS_ROOT}/src/utils/Obs_SearchHelper.cpp"
  "${OBS_WS_ROOT}/src/utils/Obs_StringHelper.cpp"
  "${OBS_WS_ROOT}/src/utils/Obs_VolumeMeter.cpp"

  # Hermetic mock OBS/Qt/transport harness
  mock_obs.cpp
)

target_include_directories(obs-ws-core PUBLIC
  "${CMAKE_CURRENT_SOURCE_DIR}"
  "${CMAKE_CURRENT_SOURCE_DIR}/mocks"
  "${OBS_WS_ROOT}/lib"
  "${OBS_WS_ROOT}/src"
)

target_link_libraries(obs-ws-core PUBLIC obs-websocket-protocol pthread)

target_compile_options(obs-ws-core PRIVATE
  -Wall -Wextra
  -Wno-unused-parameter
  -Wno-missing-field-initializers
)

option(OBS_WS_REQUEST_HANDLER_PCH
       "Use a private precompiled header for the 14 RequestHandler_*.cpp modules" OFF)
if(OBS_WS_REQUEST_HANDLER_PCH AND NOT CMAKE_DISABLE_PRECOMPILE_HEADERS)
  target_precompile_headers(
    obs-ws-core
    PRIVATE "${OBS_WS_ROOT}/src/requesthandler/RequestHandler.h"
            "${OBS_WS_ROOT}/src/requesthandler/rpc/Binding.h"
            "${OBS_WS_ROOT}/src/requesthandler/rpc/TypedRequest.h"
  )
  get_target_property(_obs_ws_core_sources obs-ws-core SOURCES)
  foreach(_src IN LISTS _obs_ws_core_sources)
    if(NOT _src MATCHES "RequestHandler_[^/]+\\.cpp$")
      set_source_files_properties("${_src}" PROPERTIES SKIP_PRECOMPILE_HEADERS ON)
    endif()
  endforeach()
endif()

add_executable(obs-ws-plugin-smoke plugin_smoke_test.cpp)
target_link_libraries(obs-ws-plugin-smoke PRIVATE obs-ws-core)
target_compile_options(obs-ws-plugin-smoke PRIVATE -Wall -Wextra -Werror)
add_test(NAME obs-ws-plugin-smoke COMMAND obs-ws-plugin-smoke)

if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/ws_loopback_server.cpp")
  add_executable(obs-ws-loopback-server ws_loopback_server.cpp)
  target_link_libraries(obs-ws-loopback-server PRIVATE obs-ws-core)
  target_compile_options(obs-ws-loopback-server PRIVATE -Wall -Wextra -Werror)
endif()
