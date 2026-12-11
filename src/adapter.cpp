#include "virtualuma/adapter.h"

namespace virtualuma {

RuntimeInfo StandaloneAdapter::runtime_info() const {
    return RuntimeInfo{
        RuntimeKind::Standalone,
        "standalone",
        "not-detected",
        false
    };
}

std::vector<ServiceInfo> StandaloneAdapter::inspect_services() const {
    // The standalone executable has no access to AzaharPlus' in-process
    // service registry. Returning an empty list avoids implying otherwise.
    return {};
}

} // namespace virtualuma
