#include "virtualuma_service.h"

#include <memory>

#include "core/hle/ipc_helpers.h"
#include "core/hle/service/service.h"
#include "core/hle/service/sm/sm.h"

namespace VirtuaLuma {
namespace {

constexpr u32 ProtocolMajor = 1;
constexpr u32 ProtocolMinor = 0;
constexpr u32 ProtocolPatch = 0;
constexpr u32 CapabilityBridgeHandshake = 1u << 0;
constexpr u32 BridgeMagic = 0x564C554D; // "VLUM"

class Service final : public Service::ServiceFramework<Service> {
public:
    Service() : ServiceFramework{"vlu:U", 4} {
        static const FunctionInfo functions[] = {
            {0x0001, &Service::GetProtocolVersion, "GetProtocolVersion"},
            {0x0002, &Service::GetCapabilities, "GetCapabilities"},
            {0x0003, &Service::Ping, "Ping"},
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
        IPC::RequestBuilder rb(ctx, 0x0002, 2, 0);
        rb.Push(ResultSuccess);
        rb.Push(CapabilityBridgeHandshake);
    }

    void Ping(Kernel::HLERequestContext& ctx) {
        IPC::RequestBuilder rb(ctx, 0x0003, 2, 0);
        rb.Push(ResultSuccess);
        rb.Push(BridgeMagic);
    }
};

} // namespace

void Install(Core::System& system) {
    auto service = std::make_shared<Service>();
    service->InstallAsService(system.ServiceManager());
}

} // namespace VirtuaLuma
