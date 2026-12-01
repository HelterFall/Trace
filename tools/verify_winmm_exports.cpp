#include <windows.h>

#include <cctype>
#include <cstdio>
#include <fstream>
#include <string>
#include <vector>

static std::string Trim(const std::string& value) {
    const size_t first = value.find_first_not_of(" \t\r\n");
    if (first == std::string::npos) return {};
    const size_t last = value.find_last_not_of(" \t\r\n");
    return value.substr(first, last - first + 1);
}

int wmain(int argc, wchar_t** argv) {
    if (argc != 3) {
        std::fwprintf(stderr, L"Usage: verify_winmm_exports.exe <winmm.dll> <winmm.def>\n");
        return 2;
    }

    HMODULE module = LoadLibraryW(argv[1]);
    if (!module) {
        std::fwprintf(stderr, L"LoadLibraryW failed: %lu\n", GetLastError());
        return 3;
    }

    std::ifstream definition(argv[2], std::ios::binary);
    if (!definition) {
        std::fwprintf(stderr, L"Could not open export definition file.\n");
        return 4;
    }

    size_t checked = 0;
    std::vector<std::string> missing;
    std::string line;
    while (std::getline(definition, line)) {
        line = Trim(line);
        if (line.empty() || line == "EXPORTS" ||
            line.rfind("LIBRARY", 0) == 0 || line[0] == ';') {
            continue;
        }

        const size_t equals = line.find('=');
        const std::string exportName = Trim(line.substr(0, equals));
        if (exportName.empty()) continue;

        ++checked;
        if (!GetProcAddress(module, exportName.c_str())) {
            missing.push_back(exportName);
        }
    }

    std::printf("Checked %zu named exports.\n", checked);
    if (!missing.empty()) {
        std::fprintf(stderr, "Missing %zu exports:\n", missing.size());
        for (const auto& name : missing) std::fprintf(stderr, "  %s\n", name.c_str());
        return 5;
    }

    std::printf("All named WinMM exports are present.\n");
    return 0;
}
