#include "virtualuma/adapter.h"
#include "virtualuma/report.h"
#include "virtualuma/version.h"

#include <iostream>
#include <string>

namespace {

std::string escape_json(const std::string& input) {
    std::string output;
    output.reserve(input.size() + 8);
    for (unsigned char c : input) {
        switch (c) {
        case '"': output += "\\\""; break;
        case '\\': output += "\\\\"; break;
        case '\b': output += "\\b"; break;
        case '\f': output += "\\f"; break;
        case '\n': output += "\\n"; break;
        case '\r': output += "\\r"; break;
        case '\t': output += "\\t"; break;
        default:
            if (c < 0x20) {
                const char hex[] = "0123456789abcdef";
                output += "\\u00";
                output += hex[(c >> 4) & 0x0f];
                output += hex[c & 0x0f];
            } else {
                output += static_cast<char>(c);
            }
        }
    }
    return output;
}

virtualuma::Report make_report() {
    virtualuma::StandaloneAdapter adapter;
    const auto runtime = adapter.runtime_info();
    virtualuma::Report report;
    report.version = VIRTUALUMA_VERSION_STRING;
    report.runtime = runtime.name;
    report.integration = runtime.connected ? "connected" : "not-connected";
    report.checks = {
        {"cli.initialized", "pass", "Diagnostic command-line interface initialized."},
        {"report.schema", "pass", "The local diagnostic report model is available."},
        {"azaharplus.connection", "not-tested",
         "This build is not linked to or running inside AzaharPlus."},
        {"system_services", "not-tested",
         "No emulated system services are queried by this standalone build."}
    };
    const auto services = adapter.inspect_services();
    report.checks.push_back({"adapter.runtime", "pass", "Runtime adapter initialized: " + runtime.name + "."});
    report.checks.push_back({"adapter.services", services.empty() ? "not-tested" : "pass",
        services.empty() ? "No in-process service registry is available in standalone mode." : "Service metadata collected."});
    return report;
}

void print_report(const virtualuma::Report& report) {
    std::cout << "{\n"
              << "  \"project\": \"VirtuaLuma\",\n"
              << "  \"version\": \"" << escape_json(report.version) << "\",\n"
              << "  \"runtime\": \"" << escape_json(report.runtime) << "\",\n"
              << "  \"integration\": \"" << escape_json(report.integration) << "\",\n"
              << "  \"checks\": [\n";
    for (std::size_t i = 0; i < report.checks.size(); ++i) {
        const auto& check = report.checks[i];
        std::cout << "    {\"id\": \"" << escape_json(check.id)
                  << "\", \"status\": \"" << escape_json(check.status)
                  << "\", \"details\": \"" << escape_json(check.details) << "\"}";
        if (i + 1 != report.checks.size()) {
            std::cout << ',';
        }
        std::cout << '\n';
    }
    std::cout << "  ]\n}\n";
}

bool run_self_test() {
    const auto report = make_report();
    if (report.version != VIRTUALUMA_VERSION_STRING ||
        report.runtime != "standalone" ||
        report.checks.size() != 6) {
        return false;
    }
    for (const auto& check : report.checks) {
        if (check.id.empty() || check.status.empty() || check.details.empty()) {
            return false;
        }
    }
    return escape_json("quote: \" slash: \\ newline:\n") ==
           "quote: \\\" slash: \\\\ newline:\\n";
}

void print_help() {
    std::cout << "VirtuaLuma " << VIRTUALUMA_VERSION_STRING << "\n"
              << "Read-only standalone diagnostics prototype\n\n"
              << "Usage:\n"
              << "  virtualuma --version     Print version\n"
              << "  virtualuma --report      Print diagnostic report as JSON\n"
              << "  virtualuma --self-test   Run built-in checks\n"
              << "  virtualuma --help        Show this help\n";
}

} // namespace

int main(int argc, char* argv[]) {
    const std::string command = argc > 1 ? argv[1] : "--help";

    if (command == "--version") {
        std::cout << VIRTUALUMA_VERSION_STRING << '\n';
        return 0;
    }
    if (command == "--report") {
        print_report(make_report());
        return 0;
    }
    if (command == "--self-test") {
        if (run_self_test()) {
            std::cout << "VirtuaLuma self-test: PASS\n";
            return 0;
        }
        std::cerr << "VirtuaLuma self-test: FAIL\n";
        return 1;
    }
    if (command == "--help" || command == "-h") {
        print_help();
        return 0;
    }

    std::cerr << "Unknown command: " << command << "\n";
    print_help();
    return 2;
}
