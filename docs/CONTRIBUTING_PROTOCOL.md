# Contributing OBS WebSocket v5 Requests and Events

The C++ protocol DTOs and procedure declarations under `src/protocol/` are the single source of truth for runtime validation, JSON/MessagePack serialization, dispatch binding, and `docs/generated/protocol.json`.

## Header Boundaries

- `src/protocol/types/*.h` — Shared domain DTOs, validators, and `rfl::WireMetadata` wire traits (zero catalog prose).
- `src/protocol/procedures/<Category>.h` — Category-private request/response DTOs, `rfl::rpc::Procedure<"WireName", Req, Resp>` bindings, and `<Category>RequestProcedures` group (zero catalog prose).
- `src/protocol/catalog/requests/<Category>.h` — Exporter-only `consteval auto DescribeFields(DocFor<Dto>)`, `FieldCatalogExtras`, and `consteval ContractDoc Describe(DocFor<Proc>)` metadata (zero `template<>` specializations for ordinary DTOs or procedures; plain structs derive unqualified schema names via `rfl::UnqualifiedSchemaNames`). Editing prose here rebuilds only the exporter and its category test TU — zero runtime plugin TUs.
- `src/requesthandler/RequestHandler_<Category>.cpp` — Business logic handlers bound automatically via `OBS_BIND_CATEGORY(<Category>, <Category>RequestProcedures)`. No edits to `RequestHandler.h`, `RequestHandler.cpp`, `Catalog.h`, or `Requests.h` are needed when adding a request to an existing category.

## Adding a Request

Adding a request to an existing category touches **at most 3 files** (`procedures/<Category>.h`, `catalog/requests/<Category>.h`, and `RequestHandler_<Category>.cpp`).

### 1. Request/Response DTOs & Procedure Declaration (`src/protocol/procedures/<Category>.h`)

For a request with no parameters or no response payload, reuse `EmptyPayload` (`src/protocol/types/EmptyPayload.h`) directly — no DTO edit needed!

For a request targeting a standard OBS resource, reuse the shared domain selectors in `src/protocol/types/Selectors.h` (direct `using` alias for selector-only requests, or `rfl::Flatten<*Selector>` when adding extra fields), then declare the procedure and append it to `<Category>RequestProcedures` in the same file:

```cpp
// Selector-only request (reuses shared InputSelector codec + inherited selector prose):
using GetInputMuteRequest = InputSelector;

// Composite request with extra fields:
struct SetInputMuteRequest {
    rfl::Flatten<InputSelector> input;
    bool inputMuted = false;
};

struct GetInputMuteResponse {
    bool inputMuted = false;
};

// Zero-payload procedure:
using SplitRecordFileProc = rfl::rpc::Procedure<"SplitRecordFile", EmptyPayload, EmptyPayload>;

// Typed-payload procedure:
using GetInputMuteProc = rfl::rpc::Procedure<"GetInputMute", GetInputMuteRequest, GetInputMuteResponse>;
```

`OBS_BIND_CATEGORY` enforces compile-time uniqueness of wire names within the category and rejects missing or mistyped handlers with a single `static_assert`.

### 2. Exporter-Only Documentation (`src/protocol/catalog/requests/<Category>.h`)

Add `consteval auto DescribeFields(DocFor<Dto>)` returning `rfl::doc({...})` for any new DTO with fields (flattened `rfl::Flatten<*Selector>` fields inherit shared selector prose automatically via `rfl::constexpr_field_doc`, and unknown/duplicate field names are rejected at compile time) plus a `consteval ContractDoc Describe(DocFor<Proc>)` overload for the procedure (omitting default `.complexity = 1`, `.initialVersion = "5.0.0"`, `.rpcVersion = -1` when unchanged; for events, `EventContract` automatically derives `eventType`, `subscription`, and `eventSubscriptionName` from `EventProcedure` + `EnumNames`). Plain structs do **not** need `rfl::SchemaName<T>` (the 5 explicit `rfl::SchemaName<T>` overrides for projected `rfl::NamedTuple` aliases and published string enums are co-located with their declarations / `EnumWireNames.h`, so standalone `Requests.h` / `Events.h` and `Catalog.h` emit identical schema names with zero `namespace rfl` specializations in `src/protocol/catalog/`):

```cpp
consteval auto DescribeFields(DocFor<GetInputMuteResponse>)
{
    return rfl::doc({
        {.name = "inputMuted", .description = "Whether the input is muted"},
    });
}

consteval ContractDoc Describe(DocFor<SplitRecordFileProc>)
{
    return {.description = "Splits the current file being recorded into a new file.",
        .category = "record", .complexity = 2, .initialVersion = "5.5.0"};
}
```

### 3. Typed Business Handler (`src/requesthandler/RequestHandler_<Category>.cpp`)

Write a `static` `Handle(Of<Proc>, ...)` returning `RpcResult<Proc::Success>` (add an optional trailing `RequestContext &` only if you need the session or execution type):

```cpp
// Zero-payload handler:
static RpcResult<EmptyPayload> Handle(Of<SplitRecordFileProc>)
{
    if (!obs_frontend_recording_active())
        return RpcError{RequestStatus::OutputNotRunning};
    if (!obs_frontend_recording_split_file())
        return RpcError{RequestStatus::RequestProcessingFailed,
                "Verify that file splitting is enabled in the output settings."};
    return {};
}

// Typed-payload handler:
static RpcResult<GetInputMuteResponse> Handle(Of<GetInputMuteProc>, const GetInputMuteRequest &req)
{
    auto input = TryAcquireInput(req);
    if (!input)
        return std::move(input).error();
    if (!(obs_source_get_output_flags(*input) & OBS_SOURCE_AUDIO))
        return RpcError{RequestStatus::InvalidResourceState, "The specified input does not support audio."};
    return GetInputMuteResponse{.inputMuted = obs_source_muted(*input)};
}
```

## Regenerating Protocol Docs & Checking Compatibility

1. Build and run the C++ exporter to regenerate `docs/generated/protocol.json`:

   ```bash
   cmake --build <build-dir> --target obs-ws-protocol-export
   <build-dir>/obs-ws-protocol-export --rpc-version 1 -o docs/generated/protocol.json
   ```

2. Regenerate `docs/generated/protocol.md` from `docs/generated/protocol.json`:

   ```bash
   (cd docs/docs && python3 -B generate_md.py --input ../generated/protocol.json)
   ```

3. Run the protocol & compatibility tests:

   ```bash
   ctest --test-dir <build-dir> --output-on-failure
   python3 -B tests/protocol/protocol_compat.py <base_protocol.json> docs/generated/protocol.json
   ```

## Intentional Wire & Validation Deltas (Migration Notes)

Compared to the legacy `nlohmann::json` request parser, the typed C++ protocol layer intentionally enforces a small set of stricter wire and safety guarantees:

- **Non-null, non-object `requestData` (`401 InvalidRequestFieldType`)**: In both single requests (`OpCode 6`) and batch requests (`OpCode 8`, JSON and MessagePack), supplying a non-null, non-object `requestData` value (such as `[]`, `123`, `"str"`, or `true`) is rejected upfront via `Request::InvalidRequestDataType` with `401 InvalidRequestFieldType`. Legacy `obs-websocket` treated non-object `requestData` as absent (returning `301 MissingRequestData` for required-field requests such as `CreateScene` and `100 Success` for all-optional requests such as `GetInputList`). Omitted `requestData`, explicit `null`, and `{}` retain legacy behavior. For a parameterless call, omit `requestData` or send `{}`. For a call with required fields, send an object containing those fields.
- **Upfront field type and emptiness validation (`401` / `403`)**: Supplied non-null field values on a request DTO (including optional or fallback selector values such as `inputName`, `inputUuid`, and `canvasUuid`; optional `null` may still denote an absent field where allowed) are type- and empty-validated upfront during deserialization (`401 InvalidRequestFieldType` / `403 RequestFieldEmpty`) rather than being silently ignored or collapsed into `300 MissingRequestField`.
- **Non-main `GetSceneList` & corrupt persistent-data protection**: Non-main canvas `GetSceneList` responses emit all four nullable scene fields (`currentProgramSceneName`, `currentProgramSceneUuid`, `currentPreviewSceneName`, `currentPreviewSceneUuid`) as `null` per `protocol.json`, and `SetPersistentData` returns `702 RequestProcessingFailed` without truncating an existing corrupt or non-object persistent-data file while preserving lossless 64-bit integer precision across JSON and MessagePack.
