cmake_minimum_required(VERSION 3.23)

project(obs-websocket-protocol LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include("${CMAKE_CURRENT_SOURCE_DIR}/../../cmake/reflect-cpp.cmake")

add_library(obs-websocket-protocol STATIC
  "${CMAKE_CURRENT_SOURCE_DIR}/../../src/protocol/MsgPack.cpp"
  "${CMAKE_CURRENT_SOURCE_DIR}/../../src/protocol/RequestCodec.cpp"
)
target_include_directories(obs-websocket-protocol PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/../../src")
target_link_libraries(obs-websocket-protocol PUBLIC reflectcpp::reflectcpp)
target_compile_options(obs-websocket-protocol PRIVATE -Wall -Wextra -Werror)

enable_testing()

add_executable(obs-ws-protocol-export "${CMAKE_CURRENT_SOURCE_DIR}/../../tools/obs-protocol-export.cpp")
target_link_libraries(obs-ws-protocol-export PRIVATE obs-websocket-protocol)
target_compile_options(obs-ws-protocol-export PRIVATE -Wall -Wextra -Werror)

add_executable(obs-ws-protocol-smoke smoke_test.cpp)
target_link_libraries(obs-ws-protocol-smoke PRIVATE obs-websocket-protocol)
target_compile_options(obs-ws-protocol-smoke PRIVATE -Wall -Wextra -Werror)
add_test(NAME obs-ws-protocol-smoke COMMAND obs-ws-protocol-smoke)

add_executable(obs-ws-protocol-test protocol_test.cpp)
target_link_libraries(obs-ws-protocol-test PRIVATE obs-websocket-protocol)
target_compile_options(obs-ws-protocol-test PRIVATE -Wall -Wextra -Werror)
target_compile_definitions(obs-ws-protocol-test PRIVATE
  OBS_WS_PROTOCOL_JSON_PATH="${CMAKE_CURRENT_SOURCE_DIR}/../../docs/generated/protocol.json"
)

# Optional nlohmann_json cross-verification for MsgPack wire parity (test-only)
find_package(nlohmann_json QUIET)
if(nlohmann_json_FOUND)
  target_link_libraries(obs-ws-protocol-test PRIVATE nlohmann_json::nlohmann_json)
  target_compile_definitions(obs-ws-protocol-test PRIVATE OBS_WS_HAVE_NLOHMANN_JSON=1)
else()
  find_path(NLOHMANN_JSON_INCLUDE_DIR nlohmann/json.hpp)
  if(NLOHMANN_JSON_INCLUDE_DIR)
    target_include_directories(obs-ws-protocol-test PRIVATE "${NLOHMANN_JSON_INCLUDE_DIR}")
    target_compile_definitions(obs-ws-protocol-test PRIVATE OBS_WS_HAVE_NLOHMANN_JSON=1)
  endif()
endif()

add_test(NAME obs-ws-protocol-test COMMAND obs-ws-protocol-test)

add_executable(obs-ws-protocol-bench bench_protocol.cpp)
target_link_libraries(obs-ws-protocol-bench PRIVATE obs-websocket-protocol)
target_compile_options(obs-ws-protocol-bench PRIVATE -Wall -Wextra -Werror)
if(nlohmann_json_FOUND)
  target_link_libraries(obs-ws-protocol-bench PRIVATE nlohmann_json::nlohmann_json)
  target_compile_definitions(obs-ws-protocol-bench PRIVATE OBS_WS_HAVE_NLOHMANN_JSON=1)
elseif(NLOHMANN_JSON_INCLUDE_DIR)
  target_include_directories(obs-ws-protocol-bench PRIVATE "${NLOHMANN_JSON_INCLUDE_DIR}")
  target_compile_definitions(obs-ws-protocol-bench PRIVATE OBS_WS_HAVE_NLOHMANN_JSON=1)
endif()

option(OBS_WS_BUILD_PLUGIN_SMOKE "Build hermetic mock-OBS real-source smoke harness and loopback server" ON)
if(OBS_WS_BUILD_PLUGIN_SMOKE AND EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/../plugin_smoke/CMakeLists.txt")
  add_subdirectory("${CMAKE_CURRENT_SOURCE_DIR}/../plugin_smoke" "${CMAKE_CURRENT_BINARY_DIR}/plugin_smoke")
endif()
