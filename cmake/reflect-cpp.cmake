include(FetchContent)

# Native JSON engine (zero runtime yyjson, zero nlohmann bridge) + NVIDIA DTO
# utilities (#372-#374: Metadata, Pick/Omit/Extend, Partial/Required/Readonly,
# Omittable/Present, hardened SchemaName, guarded #368 compile optimization)
# + RPC lane (#347: Raw, FieldIssues, Manifest).
#
# Verified combined commit (local integration branch):
#   trial/nvidia-16-rpc @ e6fdb9abf445a1661fdc8ade11a5571b7fc2a11a
#   Assembled from clockblocker/reflect-cpp branches:
#     - origin/nvidia/16-direct-processed-t-guarded @ 672404f0
#     - origin/nvidia/15-schema-name                @ 6be8d1d2
#     - origin/test/json-and-effect-rpc-tests       @ a3d2a6e0
#
# Override with a local checkout via standard CMake FetchContent override:
#   -DFETCHCONTENT_SOURCE_DIR_REFLECTCPP=/path/to/reflect-cpp
# or pin a remote branch/commit via:
#   -DOBS_WEBSOCKET_REFLECTCPP_GIT_TAG=<ref>
set(OBS_WEBSOCKET_REFLECTCPP_GIT_REPOSITORY
    "https://github.com/clockblocker/reflect-cpp.git"
    CACHE STRING "Git repository URL for reflect-cpp")
set(OBS_WEBSOCKET_REFLECTCPP_GIT_TAG
    "trial/nvidia-16-rpc"
    CACHE STRING "Git branch, tag, or commit for reflect-cpp")

set(REFLECTCPP_JSON ON CACHE BOOL "" FORCE)
set(REFLECTCPP_USE_BUNDLED_DEPENDENCIES ON CACHE BOOL "" FORCE)
set(REFLECTCPP_USE_VCPKG OFF CACHE BOOL "" FORCE)
set(REFLECTCPP_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(REFLECTCPP_BUILD_BENCHMARKS OFF CACHE BOOL "" FORCE)
set(REFLECTCPP_INSTALL OFF CACHE BOOL "" FORCE)

FetchContent_Declare(
  reflectcpp
  GIT_REPOSITORY "${OBS_WEBSOCKET_REFLECTCPP_GIT_REPOSITORY}"
  GIT_TAG "${OBS_WEBSOCKET_REFLECTCPP_GIT_TAG}"
  GIT_SHALLOW FALSE)

FetchContent_MakeAvailable(reflectcpp)
