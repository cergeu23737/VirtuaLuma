#include "virtualuma_service.h"
#include "virtualuma/protocol.h"

#include <memory>

#include "common/archives.h"
#include "core/core.h"
#include "core/hle/ipc_helpers.h"
#include "core/hle/result.h"
#include "core/hle/service/plgldr/plgldr.h"
#include "core/hle/service/sm/sm.h"

SERIALIZE_EXPORT_IMPL(VirtuaLuma::VirtuaLumaService)
SERVICE_CONSTRUCT_IMPL(VirtuaLuma::VirtuaLumaService)

namespace VirtuaLuma {
VirtuaLumaService::VirtuaLumaService(Core::System& system_)
    : ServiceFramework{VIRTUALUMA_SERVICE_NAME, 4}, system(system_) {
    static const FunctionInfo functions[] = {
        {VIRTUALUMA_CMD_GET_PROTOCOL_VERSION, &VirtuaLumaService::GetProtocolVersion, "GetProtocolVersion"},
        {VIRTUALUMA_CMD_GET_CAPABILITIES, &VirtuaLumaService::GetCapabilities, "GetCapabilities"},
        {VIRTUALUMA_CMD_PING, &VirtuaLumaService::Ping, "Ping"},
        {VIRTUALUMA_CMD_GET_PLUGIN_STATUS, &VirtuaLumaService::GetPluginLoaderStatus, "GetPluginLoaderStatus"},
    };
    RegisterHandlers(functions);
}

void VirtuaLumaService::GetProtocolVersion(Kernel::HLERequestContext& ctx) {
    IPC::RequestBuilder rb(ctx, VIRTUALUMA_CMD_GET_PROTOCOL_VERSION, 4, 0);
    rb.Push(ResultSuccess);
    rb.Push(VIRTUALUMA_PROTOCOL_MAJOR);
    rb.Push(VIRTUALUMA_PROTOCOL_MINOR);
    rb.Push(VIRTUALUMA_PROTOCOL_PATCH);
}

void VirtuaLumaService::GetCapabilities(Kernel::HLERequestContext& ctx) {
    u32 capabilities = VIRTUALUMA_CAP_BRIDGE_HANDSHAKE |
                       VIRTUALUMA_CAP_LAYEREDFS | VIRTUALUMA_CAP_CHEAT_ENGINE;
    if (::Service::PLGLDR::GetService(system)) {
        capabilities |= VIRTUALUMA_CAP_PLUGIN_LOADER_STATUS;
    }

    IPC::RequestBuilder rb(ctx, VIRTUALUMA_CMD_GET_CAPABILITIES, 2, 0);
    rb.Push(ResultSuccess);
    rb.Push(capabilities);
}

void VirtuaLumaService::Ping(Kernel::HLERequestContext& ctx) {
    IPC::RequestBuilder rb(ctx, VIRTUALUMA_CMD_PING, 2, 0);
    rb.Push(ResultSuccess);
    rb.Push(VIRTUALUMA_BRIDGE_MAGIC);
}

void VirtuaLumaService::GetPluginLoaderStatus(Kernel::HLERequestContext& ctx) {
    u32 flags = 0;
    const auto plugin_loader = ::Service::PLGLDR::GetService(system);
    if (plugin_loader) {
        flags |= VIRTUALUMA_PLUGIN_LOADER_AVAILABLE;
        if (plugin_loader->GetEnabled()) {
            flags |= VIRTUALUMA_PLUGIN_LOADER_ENABLED;
        }
        if (plugin_loader->GetAllowGameChangeState()) {
            flags |= VIRTUALUMA_PLUGIN_LOADER_GAME_CHANGE_ALLOWED;
        }
        if (plugin_loader->GetPluginLoaderContext().plugin_loaded) {
            flags |= VIRTUALUMA_PLUGIN_LOADED;
        }
    }

    IPC::RequestBuilder rb(ctx, VIRTUALUMA_CMD_GET_PLUGIN_STATUS, 2, 0);
    rb.Push(ResultSuccess);
    rb.Push(flags);
}

void Install(Core::System& system) {
    auto service = std::make_shared<VirtuaLumaService>(system);
    service->InstallAsService(system.ServiceManager());
}

} // namespace VirtuaLuma
