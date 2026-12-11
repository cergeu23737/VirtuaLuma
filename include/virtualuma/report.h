#pragma once

#include <string>
#include <vector>

namespace virtualuma {

struct Check {
    std::string id;
    std::string status;
    std::string details;
};

struct Report {
    std::string version;
    std::string runtime;
    std::string integration;
    std::vector<Check> checks;
};

} // namespace virtualuma
