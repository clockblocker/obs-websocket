# Reproducibly assembles the combined reflect-cpp NVIDIA + RPC source tree from
# two publicly fetchable commits on clockblocker/reflect-cpp plus the minimal
# 5-file integration patch (`cmake/reflect-cpp-integration.patch`).
#
# Invoked automatically as a FetchContent PATCH_COMMAND with working directory
# set to the FetchContent-populated reflect-cpp checkout.

cmake_minimum_required(VERSION 3.28)

foreach(_var IN ITEMS REPO_URL NVIDIA_REF RPC_REF PATCH_FILE)
  if(NOT DEFINED "${_var}" OR "${${_var}}" STREQUAL "")
    message(FATAL_ERROR "assemble-reflect-cpp.cmake: missing required -D${_var}=...")
  endif()
endforeach()

if(NOT EXISTS "${PATCH_FILE}")
  message(FATAL_ERROR "assemble-reflect-cpp.cmake: patch file not found: ${PATCH_FILE}")
endif()

get_filename_component(WORK_DIR "${CMAKE_CURRENT_BINARY_DIR}" ABSOLUTE)
file(SHA256 "${PATCH_FILE}" PATCH_HASH)
set(STAMP_FILE "${WORK_DIR}/.obs-websocket-reflect-cpp-assembled")
set(EXPECTED_STAMP "${NVIDIA_REF}|${RPC_REF}|${PATCH_HASH}")

if(EXISTS "${STAMP_FILE}")
  file(READ "${STAMP_FILE}" CURRENT_STAMP)
  string(STRIP "${CURRENT_STAMP}" CURRENT_STAMP)
  if(CURRENT_STAMP STREQUAL EXPECTED_STAMP)
    message(STATUS "reflect-cpp dual-lane tree already assembled (${NVIDIA_REF} + ${RPC_REF})")
    return()
  endif()
endif()

find_package(Git REQUIRED)

execute_process(
  COMMAND "${GIT_EXECUTABLE}" rev-parse HEAD
  WORKING_DIRECTORY "${WORK_DIR}"
  RESULT_VARIABLE HEAD_RES
  OUTPUT_VARIABLE HEAD_SHA
  ERROR_VARIABLE HEAD_ERR
  OUTPUT_STRIP_TRAILING_WHITESPACE)
if(NOT HEAD_RES EQUAL 0)
  message(FATAL_ERROR "assemble-reflect-cpp.cmake: git rev-parse HEAD failed: ${HEAD_ERR}")
endif()
if(NOT HEAD_SHA STREQUAL NVIDIA_REF)
  message(
    FATAL_ERROR
      "assemble-reflect-cpp.cmake: expected HEAD=${NVIDIA_REF}, got ${HEAD_SHA}")
endif()

# Ensure the public RPC commit is available in the FetchContent clone.
execute_process(
  COMMAND "${GIT_EXECUTABLE}" rev-parse --verify "${RPC_REF}^{commit}"
  WORKING_DIRECTORY "${WORK_DIR}"
  RESULT_VARIABLE HAS_RPC
  OUTPUT_QUIET
  ERROR_QUIET)
if(NOT HAS_RPC EQUAL 0)
  message(STATUS "Fetching public reflect-cpp RPC commit ${RPC_REF} from ${REPO_URL}")
  execute_process(
    COMMAND "${GIT_EXECUTABLE}" fetch --no-tags "${REPO_URL}" "${RPC_REF}"
    WORKING_DIRECTORY "${WORK_DIR}"
    RESULT_VARIABLE FETCH_RES
    OUTPUT_VARIABLE FETCH_OUT
    ERROR_VARIABLE FETCH_ERR)
  if(NOT FETCH_RES EQUAL 0)
    message(
      FATAL_ERROR
        "assemble-reflect-cpp.cmake: git fetch ${RPC_REF} failed:\n${FETCH_OUT}\n${FETCH_ERR}")
  endif()
endif()

message(STATUS "Assembling reflect-cpp from public ${NVIDIA_REF} + ${RPC_REF} + integration patch")

execute_process(
  COMMAND
    "${GIT_EXECUTABLE}" -c user.name=obs-websocket-build -c user.email=noreply@obsproject.com
    -c rerere.enabled=false merge -X theirs --no-commit --no-ff "${RPC_REF}"
  WORKING_DIRECTORY "${WORK_DIR}"
  RESULT_VARIABLE MERGE_RES
  OUTPUT_VARIABLE MERGE_OUT
  ERROR_VARIABLE MERGE_ERR)
if(NOT MERGE_RES EQUAL 0)
  message(
    FATAL_ERROR
      "assemble-reflect-cpp.cmake: git merge -X theirs ${RPC_REF} failed:\n${MERGE_OUT}\n${MERGE_ERR}")
endif()

# Clear MERGE_HEAD / staged index while keeping merged files in the working tree
# so subsequent CMake re-configures see HEAD == NVIDIA_REF without an active merge.
execute_process(
  COMMAND "${GIT_EXECUTABLE}" reset --mixed HEAD
  WORKING_DIRECTORY "${WORK_DIR}"
  RESULT_VARIABLE RESET_RES
  OUTPUT_VARIABLE RESET_OUT
  ERROR_VARIABLE RESET_ERR)
if(NOT RESET_RES EQUAL 0)
  message(
    FATAL_ERROR
      "assemble-reflect-cpp.cmake: git reset --mixed HEAD failed:\n${RESET_OUT}\n${RESET_ERR}")
endif()

execute_process(
  COMMAND "${GIT_EXECUTABLE}" apply --whitespace=nowarn "${PATCH_FILE}"
  WORKING_DIRECTORY "${WORK_DIR}"
  RESULT_VARIABLE PATCH_RES
  OUTPUT_VARIABLE PATCH_OUT
  ERROR_VARIABLE PATCH_ERR)
if(NOT PATCH_RES EQUAL 0)
  message(
    FATAL_ERROR
      "assemble-reflect-cpp.cmake: git apply ${PATCH_FILE} failed:\n${PATCH_OUT}\n${PATCH_ERR}")
endif()

file(WRITE "${STAMP_FILE}" "${EXPECTED_STAMP}\n")
