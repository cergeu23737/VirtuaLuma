#pragma once

#include "virtualuma/adapter.h"

namespace Core {
class System;
}

namespace virtualuma {

// Read-only adapter implemented against AzaharPlus' in-process Core::System.
// This file is compiled only by an AzaharPlus build, not by the standalone target.
class AzaharPlusAdapter final : public RuntimeAdapter {
public:
    explicit AzaharPlusAdapter(Core::System& system);

    RuntimeInfo runtime_info() const override;
    std::vector<ServiceInfo> inspect_services() const override;

private:
    Core::System& system_;
};

} // namespace virtualuma
