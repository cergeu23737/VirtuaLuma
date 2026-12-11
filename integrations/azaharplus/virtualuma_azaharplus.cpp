#include "virtualuma/azaharplus_adapter.h"

#include <array>
#include <memory>

#include "core/core.h"
#include "core/hle/kernel/client_port.h"
#include "core/hle/service/sm/sm.h"

#ifndef VIRTUALUMA_AZAHARPLUS_BUILD
#define VIRTUALUMA_AZAHARPLUS_BUILD "unknown"
#endif

namespace virtualuma {

AzaharPlusAdapter::AzaharPlusAdapter(Core::System& system) : system_(system) {}

RuntimeInfo AzaharPlusAdapter::runtime_info() const {
    return RuntimeInfo{
        RuntimeKind::AzaharPlus,
        "AzaharPlus",
        VIRTUALUMA_AZAHARPLUS_BUILD,
        true
    };
}

std::vector<ServiceInfo> AzaharPlusAdapter::inspect_services() const {
    // ServiceManager exposes named-port lookup, but intentionally does not expose
    // its private registry. Probe a small, documented set of common service names.
    // This performs lookups only; it does not connect to services or send IPC.
    static constexpr std::array<const char*, 9> known_services{
        "APT:U", "cfg:u", "fs:USER", "gsp::Gpu", "hid:USER",
        "mic:u", "nwm::UDS", "ptm:u", "srv:"
    };

    std::vector<ServiceInfo> result;
    result.reserve(known_services.size());

    for (const char* name : known_services) {
        std::shared_ptr<Kernel::ClientPort> port;
        const auto lookup = system_.ServiceManager().GetServicePort(&port, name);
        if (lookup.IsSuccess() && port) {
            result.push_back(ServiceInfo{
                name,
                true,
                "AzaharPlus HLE ServiceManager",
                "Named service port is registered; no connection or IPC was performed."
            });
        }
    }

    return result;
}

} // namespace virtualuma
