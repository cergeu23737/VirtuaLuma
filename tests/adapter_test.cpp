#include "virtualuma/adapter.h"

#include <iostream>
#include <string>

int main() {
    virtualuma::StandaloneAdapter adapter;

    const auto runtime = adapter.runtime_info();
    if (runtime.kind != virtualuma::RuntimeKind::Standalone) {
        std::cerr << "Expected standalone runtime kind\n";
        return 1;
    }
    if (runtime.name != "standalone") {
        std::cerr << "Unexpected runtime name: " << runtime.name << '\n';
        return 1;
    }
    if (runtime.version != "not-detected") {
        std::cerr << "Unexpected runtime version: " << runtime.version << '\n';
        return 1;
    }
    if (runtime.connected) {
        std::cerr << "Standalone adapter must not report a connection\n";
        return 1;
    }
    if (!adapter.inspect_services().empty()) {
        std::cerr << "Standalone adapter must not invent service metadata\n";
        return 1;
    }

    std::cout << "Standalone adapter test: PASS\n";
    return 0;
}
