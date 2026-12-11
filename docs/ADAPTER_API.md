# Runtime Adapter and Host Bridge API

## Purpose

VirtuaLuma has two distinct integration mechanisms:

1. `RuntimeAdapter` is an internal C++ diagnostics abstraction used by code compiled in the emulator process.
2. The guest-visible `vlu:U` HLE service is the IPC boundary between the installed CIA and a compatible AzaharPlus build.

They are not interchangeable. A standalone CIA cannot construct an in-process C++ adapter or inspect the emulator's service registry directly.

## RuntimeAdapter

```cpp
class RuntimeAdapter {
public:
    virtual ~RuntimeAdapter() = default;
    virtual RuntimeInfo runtime_info() const = 0;
    virtual std::vector<ServiceInfo> inspect_services() const = 0;
};
```

`StandaloneAdapter` reports that no host runtime is connected. `AzaharPlusAdapter` is compiled into AzaharPlus and probes a documented allowlist of named HLE services without connecting to them or sending IPC.

## Guest-visible vlu:U service

The host service is implemented in `integrations/azaharplus/virtualuma_service.cpp`; its C-compatible shared protocol constants live in `include/virtualuma/protocol.h`. The CIA-side client is in `3ds/source/virtualuma_host.c`.

The current protocol is read-only and exposes:
- protocol version;
- capability bitmask;
- ping/magic response;
- status of the existing AzaharPlus PLG_LDR plugin loader.

The service is registered after AzaharPlus `Service::Init()`. The installation hook and optional CMake integration are applied by `integrations/azaharplus/apply_patch.sh`.

## Stability and permissions

This API is experimental and may change before 0.1.0. No ABI compatibility is promised. The bridge does not grant the CIA kernel privileges, read or write guest memory, or execute arbitrary host commands. Future mutating commands require separate review and explicit documentation.
