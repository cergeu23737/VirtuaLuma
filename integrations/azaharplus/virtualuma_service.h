#pragma once

#include <boost/serialization/export.hpp>
#include "core/hle/service/service.h"

namespace Core {
class System;
}

namespace VirtuaLuma {

class VirtuaLumaService final : public ::Service::ServiceFramework<VirtuaLumaService> {
public:
    explicit VirtuaLumaService(Core::System& system);

private:
    void GetProtocolVersion(Kernel::HLERequestContext& ctx);
    void GetCapabilities(Kernel::HLERequestContext& ctx);
    void Ping(Kernel::HLERequestContext& ctx);
    void GetPluginLoaderStatus(Kernel::HLERequestContext& ctx);

    Core::System& system;

    SERVICE_SERIALIZATION_SIMPLE;
};

// Installs the guest-visible vlu:U IPC service into the current emulated system.
// Call once after Service::Init() has created the ServiceManager.
void Install(Core::System& system);

} // namespace VirtuaLuma

BOOST_CLASS_EXPORT_KEY(VirtuaLuma::VirtuaLumaService)
SERVICE_CONSTRUCT(VirtuaLuma::VirtuaLumaService)
