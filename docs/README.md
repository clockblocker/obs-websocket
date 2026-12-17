# obs-websocket documentation

## If you're looking for the documentation page, it's [here](generated/protocol.md)

This is the documentation for obs-websocket. Run `build_docs.sh` to auto-generate the latest docs directly from the C++ protocol contracts under `src/protocol/`. There are 2 stages in docs generation:

- `tools/obs-protocol-export.cpp` (via `src/protocol/CatalogExporter.h`): Introspects `ObsWebSocket::Protocol::ObsApi` (C++ DTOs, `rfl::Metadata<T>`, validator constraints, enum reflection, and OBS contract traits) to emit `generated/protocol.json`, the machine-readable specification consumed by obs-websocket client libraries.
- `docs/generate_md.py`: Processes `generated/protocol.json` to create `generated/protocol.md`, the human-readable protocol reference.

### Single Source of Truth

All protocol enums, WebSocket opcodes, request payloads/responses, validation ranges, presence/nullability rules, and events are declared in C++ under `src/protocol/`:

- `src/protocol/Enums.h`: Protocol enum wire-name specializations and `ProtocolEnumCatalog<E>` metadata.
- `src/protocol/CommonTypes.h`: Shared validated scalar aliases and domain DTOs.
- `src/protocol/requests/*.h`: Per-category request/response DTOs, `rfl::Metadata<T>`, `FieldCatalogExtras<T>`, `rfl::rpc::Procedure` definitions, and `RequestContract<Proc>`.
- `src/protocol/events/*.h`: Per-category event DTOs, `rfl::Metadata<T>`, and `EventContract<Event>`.
- `src/protocol/Catalog.h`: Unified `ObsApi` catalog binding all 7 enums, 9 opcodes, 149 published requests, and 60 events.

### Running `build_docs.sh`

```bash
cd docs
./build_docs.sh
```

Environment variables supported by `docs/build_docs.sh`:

- `OBS_WS_EXPORT_BIN`: Path to a prebuilt `obs-ws-protocol-export` executable (skips configuring/building).
- `OBS_WS_DOCS_BUILD_DIR`: Build directory used when building `obs-ws-protocol-export` on demand.
- `OBS_WS_DOCS_CMAKE_ARGS`: Extra CMake flags forwarded during configure. By default, `cmake/reflect-cpp.cmake` automatically fetches the two public `clockblocker/reflect-cpp` commits (`672404f0` + `a3d2a6e0`) and applies `cmake/reflect-cpp-integration.patch`. You may optionally pass `-DFETCHCONTENT_SOURCE_DIR_REFLECTCPP=/path/to/reflect-cpp` (local checkout) or `-DOBS_WEBSOCKET_REFLECTCPP_GIT_TAG=<ref>` (single published combined branch/commit).
