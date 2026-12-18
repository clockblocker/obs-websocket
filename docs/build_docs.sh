#!/bin/bash
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
REPO_ROOT="$(cd "${SCRIPT_DIR}/.." && pwd)"

RPC_VERSION="$(python3 -c "import json; print(json.load(open('${SCRIPT_DIR}/versions.json'))['rpcVersion'])")"

if [ -n "${OBS_WS_EXPORT_BIN:-}" ] && [ -x "${OBS_WS_EXPORT_BIN}" ]; then
	EXPORT_BIN="${OBS_WS_EXPORT_BIN}"
else
	BUILD_DIR="${OBS_WS_DOCS_BUILD_DIR:-${REPO_ROOT}/build-docs-export}"
	cmake -S "${REPO_ROOT}/tests/protocol" -B "${BUILD_DIR}" ${OBS_WS_DOCS_CMAKE_ARGS:-}
	cmake --build "${BUILD_DIR}" --target obs-ws-protocol-export
	EXPORT_BIN="${BUILD_DIR}/obs-ws-protocol-export"
fi

mkdir -p "${SCRIPT_DIR}/generated"
"${EXPORT_BIN}" --rpc-version "${RPC_VERSION}" -o "${SCRIPT_DIR}/generated/protocol.json"

cd "${SCRIPT_DIR}/docs"
python3 generate_md.py
