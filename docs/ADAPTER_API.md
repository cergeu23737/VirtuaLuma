# Runtime Adapter API

## Purpose

The adapter is the boundary between VirtuaLuma diagnostics and an emulator
runtime. It is intentionally read-only: it can describe the runtime and
report service metadata, but it cannot register services, alter processes,
patch memory, or load firmware.

## Current implementation

```cpp
class RuntimeAdapter {
public:
    virtual ~RuntimeAdapter() = default;
    virtual RuntimeInfo runtime_info() const = 0;
    virtual std::vector<ServiceInfo> inspect_services() const = 0;
};
```

`StandaloneAdapter` is the only implementation in this
release. It reports `connected = false` and returns no service
records because a standalone process cannot inspect AzaharPlus' internal
service registry.

## Future AzaharPlus bridge

A future bridge must be compiled into a compatible AzaharPlus build and use
its own documented internal interfaces. It must not pretend that an external
process can inspect emulator internals through a public plugin API. Service
records should distinguish observed availability from assumptions and should
include provenance (HLE, LLE, file dependency, or unknown) only when verified.

## Stability

This API is experimental and may change before 0.1.0. No ABI compatibility is
promised.
