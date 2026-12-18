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
