#include "virtualuma_service.h"

#include <memory>

#include "core/core.h"
#include "core/hle/ipc_helpers.h"
#include "core/hle/result.h"
#include "core/hle/service/plgldr/plgldr.h"
#include "core/hle/service/service.h"
#include "core/hle/service/sm/sm.h"

namespace VirtuaLuma {
namespace {

constexpr u32 ProtocolMajor = 1;
constexpr u32 ProtocolMinor = 0;
constexpr u32 ProtocolPatch = 0;
constexpr u32 CapabilityBridgeHandshake = 1u << 0;
constexpr u32 CapabilityPluginLoaderStatus = 1u << 1;
constexpr u32 PluginLoaderAvailable = 1u << 0;
constexpr u32 PluginLoaderEnabled = 1u << 1;
constexpr u32 PluginLoaderAllowsGameChange = 1u << 2;
constexpr u32 PluginLoaded = 1u << 3;
constexpr u32 BridgeMagic = 0x564C554D; // "VLUM"

class VirtuaLumaService final : public ::Service::ServiceFramework<VirtuaLumaService> {
public:
    explicit VirtuaLumaService(Core::System& system_)
        : ServiceFramework{"vlu:U", 4}, system(system_) {
        static const FunctionInfo functions[] = {
            {0x0001, &VirtuaLumaService::GetProtocolVersion, "GetProtocolVersion"},
            {0x0002, &VirtuaLumaService::GetCapabilities, "GetCapabilities"},
            {0x0003, &VirtuaLumaService::Ping, "Ping"},
            {0x0004, &VirtuaLumaService::GetPluginLoaderStatus, "GetPluginLoaderStatus"},
        };
        RegisterHandlers(functions);
    }

private:
    void GetProtocolVersion(Kernel::HLERequestContext& ctx) {
        IPC::RequestBuilder rb(ctx, 0x0001, 4, 0);
        rb.Push(ResultSuccess);
        rb.Push(ProtocolMajor);
        rb.Push(ProtocolMinor);
        rb.Push(ProtocolPatch);
    }

    void GetCapabilities(Kernel::HLERequestContext& ctx) {
        u32 capabilities = CapabilityBridgeHandshake;
        if (::Service::PLGLDR::GetService(system)) {
            capabilities |= CapabilityPluginLoaderStatus;
        }

        IPC::RequestBuilder rb(ctx, 0x0002, 2, 0);
        rb.Push(ResultSuccess);
        rb.Push(capabilities);
    }

    void Ping(Kernel::HLERequestContext& ctx) {
        IPC::RequestBuilder rb(ctx, 0x0003, 2, 0);
        rb.Push(ResultSuccess);
        rb.Push(BridgeMagic);
    }

    void GetPluginLoaderStatus(Kernel::HLERequestContext& ctx) {
        u32 flags = 0;
        const auto plugin_loader = ::Service::PLGLDR::GetService(system);
        if (plugin_loader) {
            flags |= PluginLoaderAvailable;
            if (plugin_loader->GetEnabled()) {
                flags |= PluginLoaderEnabled;
            }
            if (plugin_loader->GetAllowGameChangeState()) {
                flags |= PluginLoaderAllowsGameChange;
            }
            if (plugin_loader->GetPluginLoaderContext().plugin_loaded) {
                flags |= PluginLoaded;
            }
        }

        IPC::RequestBuilder rb(ctx, 0x0004, 2, 0);
        rb.Push(ResultSuccess);
        rb.Push(flags);
    }

    Core::System& system;
};

} // namespace

void Install(Core::System& system) {
    auto service = std::make_shared<VirtuaLumaService>(system);
    service->InstallAsService(system.ServiceManager());
}

} // namespace VirtuaLuma
