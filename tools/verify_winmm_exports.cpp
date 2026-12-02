#include <windows.h>

#include <cstdio>
#include <fstream>
#include <iterator>
#include <string>
#include <unordered_map>
#include <vector>

struct ExportTable {
    DWORD ordinalBase = 0;
    std::unordered_map<std::string, DWORD> nameOrdinals;
    std::vector<bool> ordinalPresent;
};

static std::string Trim(const std::string& value) {
    const size_t first = value.find_first_not_of(" \t\r\n");
    if (first == std::string::npos) return {};
    const size_t last = value.find_last_not_of(" \t\r\n");
    return value.substr(first, last - first + 1);
}

static bool ReadExportTable(HMODULE module, ExportTable& table, const char* label) {
    const auto* base = reinterpret_cast<const unsigned char*>(module);
    const auto* dos = reinterpret_cast<const IMAGE_DOS_HEADER*>(base);
    if (!module || dos->e_magic != IMAGE_DOS_SIGNATURE || dos->e_lfanew <= 0) {
        std::fprintf(stderr, "%s: invalid DOS header.\n", label);
        return false;
    }

    const auto* nt = reinterpret_cast<const IMAGE_NT_HEADERS32*>(base + dos->e_lfanew);
    if (nt->Signature != IMAGE_NT_SIGNATURE ||
        nt->OptionalHeader.Magic != IMAGE_NT_OPTIONAL_HDR32_MAGIC) {
        std::fprintf(stderr, "%s: expected a 32-bit PE image.\n", label);
        return false;
    }

    const IMAGE_DATA_DIRECTORY& directory =
        nt->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_EXPORT];
    if (!directory.VirtualAddress || directory.Size < sizeof(IMAGE_EXPORT_DIRECTORY)) {
        std::fprintf(stderr, "%s: no export directory.\n", label);
        return false;
    }

    const auto* exports = reinterpret_cast<const IMAGE_EXPORT_DIRECTORY*>(
        base + directory.VirtualAddress);
    const auto* functions = reinterpret_cast<const DWORD*>(base + exports->AddressOfFunctions);
    const auto* names = reinterpret_cast<const DWORD*>(base + exports->AddressOfNames);
    const auto* nameOrdinals = reinterpret_cast<const WORD*>(base + exports->AddressOfNameOrdinals);

    table.ordinalBase = exports->Base;
    table.ordinalPresent.resize(exports->NumberOfFunctions, false);
    for (DWORD i = 0; i < exports->NumberOfFunctions; ++i) {
        table.ordinalPresent[i] = functions[i] != 0;
    }

    for (DWORD i = 0; i < exports->NumberOfNames; ++i) {
        const WORD functionIndex = nameOrdinals[i];
        if (functionIndex >= exports->NumberOfFunctions) {
            std::fprintf(stderr, "%s: export name points outside the function table.\n", label);
            return false;
        }
        const char* name = reinterpret_cast<const char*>(base + names[i]);
        table.nameOrdinals.emplace(name, exports->Base + functionIndex);
    }
    return true;
}

static bool HasOrdinal(HMODULE module, DWORD ordinal) {
    if (ordinal == 0 || ordinal > 0xffff) return false;
    return GetProcAddress(module, reinterpret_cast<LPCSTR>(static_cast<ULONG_PTR>(ordinal))) != nullptr;
}

static bool CheckForwardingCall(HMODULE module, const char* name, bool noArguments) {
    FARPROC address = GetProcAddress(module, name);
    if (!address) {
        std::fprintf(stderr, "Forwarding smoke test: %s is missing.\n", name);
        return false;
    }

    if (noArguments) {
        using NoArgFn = UINT(WINAPI*)();
        const auto function = reinterpret_cast<NoArgFn>(address);
        volatile UINT result = function();
        (void)result;
    }
    std::printf("Forwarding call passed: %s\n", name);
    return true;
}

int wmain(int argc, wchar_t** argv) {
    if (argc != 3) {
        std::fwprintf(stderr, L"Usage: verify_winmm_exports.exe <proxy-winmm.dll> <winmm.def>\n");
        return 2;
    }

    HMODULE proxy = LoadLibraryW(argv[1]);
    if (!proxy) {
        std::fwprintf(stderr, L"Proxy LoadLibraryW failed: %lu\n", GetLastError());
        return 3;
    }

    wchar_t systemDirectory[MAX_PATH]{};
    const UINT directoryLength = GetSystemDirectoryW(
        systemDirectory, static_cast<UINT>(std::size(systemDirectory)));
    if (!directoryLength || directoryLength >= std::size(systemDirectory)) {
        std::fwprintf(stderr, L"GetSystemDirectoryW failed: %lu\n", GetLastError());
        return 4;
    }

    std::wstring systemPath(systemDirectory, directoryLength);
    systemPath += L"\\winmm.dll";
    HMODULE systemWinmm = LoadLibraryW(systemPath.c_str());
    if (!systemWinmm) {
        std::fwprintf(stderr, L"System WinMM LoadLibraryW failed: %lu\n", GetLastError());
        return 5;
    }

    std::wstring systemDdrawPath(systemDirectory, directoryLength);
    systemDdrawPath += L"\\ddraw.dll";
    HMODULE systemDdraw = LoadLibraryW(systemDdrawPath.c_str());
    if (!systemDdraw || !GetProcAddress(systemDdraw, "DirectDrawCreateEx")) {
        std::fwprintf(stderr, L"System DirectDrawCreateEx is unavailable: %lu\n", GetLastError());
        return 11;
    }

    std::wstring systemDsoundPath(systemDirectory, directoryLength);
    systemDsoundPath += L"\\dsound.dll";
    HMODULE systemDsound = LoadLibraryW(systemDsoundPath.c_str());
    FARPROC directSoundCreate8 = systemDsound ? GetProcAddress(
        systemDsound, MAKEINTRESOURCEA(11)) : nullptr;
    if (!directSoundCreate8) {
        std::fwprintf(stderr, L"System DirectSound ordinal 11 (DirectSoundCreate8) is unavailable: %lu\n", GetLastError());
        return 12;
    }
    std::printf("System DirectDrawCreateEx export is present.\n");
    std::printf("System DirectSound ordinal 11 is present.\n");

    ExportTable proxyExports, systemExports;
    if (!ReadExportTable(proxy, proxyExports, "Proxy WinMM") ||
        !ReadExportTable(systemWinmm, systemExports, "System WinMM")) {
        return 6;
    }

    std::ifstream definition(argv[2], std::ios::binary);
    if (!definition) {
        std::fwprintf(stderr, L"Could not open export definition file.\n");
        return 7;
    }

    size_t definitionNames = 0;
    std::vector<std::string> missingDefinitionNames;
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
        if (line.find("NONAME") != std::string::npos) continue;
        ++definitionNames;
        if (!GetProcAddress(proxy, exportName.c_str())) {
            missingDefinitionNames.push_back(exportName);
        }
    }

    std::vector<std::string> missingSystemNames;
    std::vector<std::string> ordinalMismatches;
    size_t checkedOrdinals = 0;
    for (const auto& item : systemExports.nameOrdinals) {
        const std::string& name = item.first;
        const DWORD systemOrdinal = item.second;
        const auto proxyName = proxyExports.nameOrdinals.find(name);
        if (proxyName == proxyExports.nameOrdinals.end() ||
            !GetProcAddress(proxy, name.c_str())) {
            missingSystemNames.push_back(name);
            continue;
        }
        if (proxyName->second != systemOrdinal) {
            ordinalMismatches.push_back(name + ": system ordinal " +
                std::to_string(systemOrdinal) + ", proxy ordinal " +
                std::to_string(proxyName->second));
        }
    }

    std::vector<DWORD> unnamedSystemOrdinals;
    for (DWORD i = 0; i < systemExports.ordinalPresent.size(); ++i) {
        if (!systemExports.ordinalPresent[i]) continue;
        ++checkedOrdinals;
        const DWORD ordinal = systemExports.ordinalBase + i;
        bool hasName = false;
        for (const auto& named : systemExports.nameOrdinals) {
            if (named.second == ordinal) {
                hasName = true;
                break;
            }
        }
        if (!hasName) unnamedSystemOrdinals.push_back(ordinal);
        if (!HasOrdinal(proxy, ordinal)) {
            ordinalMismatches.push_back("missing ordinal " + std::to_string(ordinal));
        }
    }
    std::printf("System ordinal-only exports:");
    if (unnamedSystemOrdinals.empty()) std::printf(" none");
    for (DWORD ordinal : unnamedSystemOrdinals)
        std::printf(" %lu", static_cast<unsigned long>(ordinal));
    std::printf("\n");

    std::printf("Definition names checked: %zu\n", definitionNames);
    std::printf("System WinMM named exports: %zu\n", systemExports.nameOrdinals.size());
    std::printf("System WinMM ordinal slots checked: %zu\n", checkedOrdinals);

    if (!missingDefinitionNames.empty() || !missingSystemNames.empty() ||
        !ordinalMismatches.empty()) {
        for (const auto& name : missingDefinitionNames)
            std::fprintf(stderr, "Missing .def export: %s\n", name.c_str());
        for (const auto& name : missingSystemNames)
            std::fprintf(stderr, "Missing system export name: %s\n", name.c_str());
        for (const auto& mismatch : ordinalMismatches)
            std::fprintf(stderr, "Ordinal mismatch: %s\n", mismatch.c_str());

        std::fprintf(stderr, "\nSystem export ordinal map for updating the .def file:\n");
        for (const auto& item : systemExports.nameOrdinals)
            std::fprintf(stderr, "    %s @%lu\n", item.first.c_str(),
                static_cast<unsigned long>(item.second));
        return 8;
    }

    if (!CheckForwardingCall(proxy, "mixerGetNumDevs", true) ||
        !CheckForwardingCall(proxy, "mmsystemGetVersion", true) ||
        !CheckForwardingCall(proxy, "joyGetNumDevs", true) ||
        !CheckForwardingCall(proxy, "midiOutGetNumDevs", true) ||
        !CheckForwardingCall(proxy, "waveInGetNumDevs", true)) {
        return 9;
    }

    FARPROC ordinalTwo = GetProcAddress(proxy,
        reinterpret_cast<LPCSTR>(static_cast<ULONG_PTR>(2)));
    if (!ordinalTwo) {
        std::fprintf(stderr, "Ordinal 2 forwarding smoke test: export is missing.\n");
        return 10;
    }
    using PlaySoundFn = BOOL(WINAPI*)(LPCSTR, HMODULE, DWORD);
    const auto playSound = reinterpret_cast<PlaySoundFn>(ordinalTwo);
    volatile BOOL playSoundResult = playSound(nullptr, nullptr, 0);
    (void)playSoundResult;
    std::printf("Forwarding call passed: ordinal 2 (PlaySoundA)\n");

    std::printf("All named exports, system ordinals, and forwarding smoke tests passed.\n");
    return 0;
}
