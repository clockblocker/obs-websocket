include(FetchContent)

# Native JSON engine (zero runtime yyjson, zero nlohmann bridge) + NVIDIA DTO
# utilities (#372-#374: Metadata, Pick/Omit/Extend, Partial/Required/Readonly,
# Omittable/Present, hardened SchemaName, guarded #368 compile optimization)
# + RPC lane (#347: Raw, FieldIssues, Manifest).
#
# Reproducible public assembly (default when OBS_WEBSOCKET_REFLECTCPP_GIT_TAG
# is empty and FETCHCONTENT_SOURCE_DIR_REFLECTCPP is not set):
#   1. Public NVIDIA lane commit (nvidia/16-direct-processed-t-guarded, PR #374):
#        672404f0c03edf4e23c2086303d616c6240fdd60
#   2. Public RPC lane commit (test/json-and-effect-rpc-tests, PR #347):
#        a3d2a6e0599f5f3b2d580022b6579d359c61acb8
#   3. Minimal 5-file integration delta (`cmake/reflect-cpp-integration.patch`):
#        - NamedTupleParser::build_schema Metadata forwarding
#        - Manifest::to_manifest shared SchemaName finalization
#        - Raw.cpp RFL_HAS_EXCEPTIONS guards
#        - to_schema.cpp NoOptionals + Omittable/Present EmitContext forwarding
#        - tests/CMakeLists.txt no_exceptions subdirectory
#   This reproduces the verified combined `include/` + `src/` tree byte-for-byte
#   using only publicly fetchable GitHub refs.
#
# Overrides:
#   - Local checkout (skips FetchContent download/patch completely):
#       -DFETCHCONTENT_SOURCE_DIR_REFLECTCPP=/path/to/reflect-cpp
#   - Single published combined branch/tag/commit (skips dual-lane assembly):
#       -DOBS_WEBSOCKET_REFLECTCPP_GIT_TAG=<ref>
set(OBS_WEBSOCKET_REFLECTCPP_GIT_REPOSITORY
    "https://github.com/clockblocker/reflect-cpp.git"
    CACHE STRING "Git repository URL for reflect-cpp")
set(OBS_WEBSOCKET_REFLECTCPP_NVIDIA_REF
    "672404f0c03edf4e23c2086303d616c6240fdd60"
    CACHE STRING "Public NVIDIA-lane commit (nvidia/16-direct-processed-t-guarded, PR #374)")
set(OBS_WEBSOCKET_REFLECTCPP_RPC_REF
    "a3d2a6e0599f5f3b2d580022b6579d359c61acb8"
    CACHE STRING "Public RPC-lane commit (test/json-and-effect-rpc-tests, PR #347)")
set(OBS_WEBSOCKET_REFLECTCPP_GIT_TAG
    ""
    CACHE STRING
          "Optional single combined reflect-cpp branch/tag/commit; if empty, assembles NVIDIA_REF + RPC_REF + cmake/reflect-cpp-integration.patch")

set(REFLECTCPP_JSON ON CACHE BOOL "" FORCE)
set(REFLECTCPP_USE_BUNDLED_DEPENDENCIES ON CACHE BOOL "" FORCE)
set(REFLECTCPP_USE_VCPKG OFF CACHE BOOL "" FORCE)
set(REFLECTCPP_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(REFLECTCPP_BUILD_BENCHMARKS OFF CACHE BOOL "" FORCE)
set(REFLECTCPP_INSTALL OFF CACHE BOOL "" FORCE)

if(OBS_WEBSOCKET_REFLECTCPP_GIT_TAG)
  FetchContent_Declare(
    reflectcpp
    GIT_REPOSITORY "${OBS_WEBSOCKET_REFLECTCPP_GIT_REPOSITORY}"
    GIT_TAG "${OBS_WEBSOCKET_REFLECTCPP_GIT_TAG}"
    GIT_SHALLOW FALSE)
else()
  FetchContent_Declare(
    reflectcpp
    GIT_REPOSITORY "${OBS_WEBSOCKET_REFLECTCPP_GIT_REPOSITORY}"
    GIT_TAG "${OBS_WEBSOCKET_REFLECTCPP_NVIDIA_REF}"
    GIT_SHALLOW FALSE
    PATCH_COMMAND
      "${CMAKE_COMMAND}"
      "-DREPO_URL=${OBS_WEBSOCKET_REFLECTCPP_GIT_REPOSITORY}"
      "-DNVIDIA_REF=${OBS_WEBSOCKET_REFLECTCPP_NVIDIA_REF}"
      "-DRPC_REF=${OBS_WEBSOCKET_REFLECTCPP_RPC_REF}"
      "-DPATCH_FILE=${CMAKE_CURRENT_LIST_DIR}/reflect-cpp-integration.patch"
      -P "${CMAKE_CURRENT_LIST_DIR}/assemble-reflect-cpp.cmake")
endif()

FetchContent_MakeAvailable(reflectcpp)
