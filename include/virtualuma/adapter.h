#pragma once

#include <string>
#include <vector>

namespace virtualuma {

enum class RuntimeKind {
    Standalone,
    AzaharPlus
};

struct RuntimeInfo {
    RuntimeKind kind{RuntimeKind::Standalone};
    std::string name{"standalone"};
    std::string version{"unknown"};
    bool connected{false};
};

struct ServiceInfo {
    std::string name;
    bool observable{false};
    std::string implementation{"unknown"};
    std::string note;
};

// Read-only boundary between VirtuaLuma and an emulator runtime.
// An AzaharPlus implementation must be provided inside a compatible
// AzaharPlus build; this interface does not attach to external processes.
class RuntimeAdapter {
public:
    virtual ~RuntimeAdapter() = default;
    virtual RuntimeInfo runtime_info() const = 0;
    virtual std::vector<ServiceInfo> inspect_services() const = 0;
};

class StandaloneAdapter final : public RuntimeAdapter {
public:
    RuntimeInfo runtime_info() const override;
    std::vector<ServiceInfo> inspect_services() const override;
};

} // namespace virtualuma
