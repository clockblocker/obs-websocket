include(FetchContent)

# Native JSON engine (zero runtime yyjson, zero nlohmann bridge), NVIDIA DTO
# utilities (#372-#374: Metadata, Pick/Omit/Extend, Partial/Required/Readonly,
# Omittable/Present, hardened SchemaName, guarded #368 compile optimization),
# RPC lane (#347: Raw, FieldIssues, Manifest), and #375 public introspection
# (`WireTypeInfo`), exporter-only `DocCatalog`, Qt macro hygiene, constrained
# Validator comparisons, nested RPC groups, WireMetadata/Documentation
# separation, zero-overhead Flatten, and JSON DirectJsonReader optimizations.
#
# Overrides:
#   - Local checkout (skips FetchContent download completely):
#       -DFETCHCONTENT_SOURCE_DIR_REFLECTCPP=/path/to/reflect-cpp
#   - Alternate branch/tag/commit:
#       -DOBS_WEBSOCKET_REFLECTCPP_GIT_TAG=<ref>
set(OBS_WEBSOCKET_REFLECTCPP_GIT_REPOSITORY
    "https://github.com/clockblocker/reflect-cpp.git"
    CACHE STRING "Git repository URL for reflect-cpp")
set(OBS_WEBSOCKET_REFLECTCPP_GIT_TAG
    "bb2c100ccf8be29d0f0da09a825b41f399d0ac60"
    CACHE STRING
          "Pinned public clockblocker/reflect-cpp commit (PR #375 ssotmaxx)")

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
