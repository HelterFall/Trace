#define UNICODE
#define _UNICODE
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#define _WIN32_WINNT 0x0601

#include <windows.h>
#include <commdlg.h>
#include <psapi.h>
#include <shellapi.h>

#include <algorithm>
#include <atomic>
#include <cstdint>
#include <ctime>
#include <cstdio>
#include <iterator>
#include <fstream>
#include <iomanip>
#include <map>
#include <memory>
#include <mutex>
#include <sstream>
#include <string>
#include <thread>
#include <vector>

namespace {
constexpr UINT WM_CAPTURE_FINISHED = WM_APP + 10;
constexpr int ID_EXE = 1001;
constexpr int ID_ARGS = 1002;
constexpr int ID_OUT = 1003;
constexpr int ID_BROWSE_EXE = 1004;
constexpr int ID_BROWSE_OUT = 1005;
constexpr int ID_START = 1006;
constexpr int ID_STOP = 1007;
constexpr int ID_COMPARE = 1008;
constexpr int ID_LOG = 1009;
constexpr int ID_STATUS = 1010;
constexpr int ID_PROXY = 1011;
constexpr int ID_BROWSE_PROXY = 1012;
constexpr size_t MAX_DEBUG_STRING_CHARS = 4096;
constexpr size_t MAX_TRACE_RECORDS = 100000;
constexpr unsigned long long MAX_TRACE_BYTES = 512ULL * 1024ULL * 1024ULL;

std::string ToUtf8(const std::wstring& value) {
    if (value.empty()) return {};
    const int size = WideCharToMultiByte(CP_UTF8, 0, value.data(),
        static_cast<int>(value.size()), nullptr, 0, nullptr, nullptr);
    if (size <= 0) return {};
    std::string result(static_cast<size_t>(size), '\0');
    WideCharToMultiByte(CP_UTF8, 0, value.data(), static_cast<int>(value.size()),
        result.data(), size, nullptr, nullptr);
    return result;
}

std::wstring FromUtf8(const std::string& value) {
    if (value.empty()) return {};
    const int size = MultiByteToWideChar(CP_UTF8, 0, value.data(),
        static_cast<int>(value.size()), nullptr, 0);
    if (size <= 0) return {};
    std::wstring result(static_cast<size_t>(size), L'\0');
    MultiByteToWideChar(CP_UTF8, 0, value.data(), static_cast<int>(value.size()),
        result.data(), size);
    return result;
}

std::string JsonQuote(const std::string& value) {
    std::ostringstream out;
    out << '"';
    for (unsigned char c : value) {
        switch (c) {
        case '"': out << "\\\""; break;
        case '\\': out << "\\\\"; break;
        case '\b': out << "\\b"; break;
        case '\f': out << "\\f"; break;
        case '\n': out << "\\n"; break;
        case '\r': out << "\\r"; break;
        case '\t': out << "\\t"; break;
        default:
            if (c < 0x20) {
                out << "\\u" << std::hex << std::setw(4) << std::setfill('0')
                    << static_cast<unsigned int>(c) << std::dec;
            } else {
                out << static_cast<char>(c);
            }
        }
    }
    out << '"';
    return out.str();
}

std::string U64(unsigned long long value) {
    return std::to_string(value);
}

template <typename T>
std::string HexPtr(T value) {
    std::ostringstream out;
    out << "0x" << std::hex << std::uppercase
        << reinterpret_cast<uintptr_t>(value);
    return out.str();
}

std::string NowUtc() {
    SYSTEMTIME st{};
    GetSystemTime(&st);
    char buffer[40]{};
    sprintf_s(buffer, "%04u-%02u-%02uT%02u:%02u:%02u.%03uZ",
        st.wYear, st.wMonth, st.wDay, st.wHour, st.wMinute, st.wSecond,
        st.wMilliseconds);
    return buffer;
}

std::wstring GetHandlePath(HANDLE file) {
    if (!file || file == INVALID_HANDLE_VALUE) return {};
    std::wstring path(32768, L'\0');
    const DWORD length = GetFinalPathNameByHandleW(file, path.data(),
        static_cast<DWORD>(path.size()), FILE_NAME_NORMALIZED);
    if (length == 0 || length >= path.size()) return {};
    path.resize(length);
    return path;
}

bool ReadPeMachine(const std::wstring& path, WORD& machine) {
    HANDLE file = CreateFileW(path.c_str(), GENERIC_READ,
        FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
        nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (file == INVALID_HANDLE_VALUE) return false;

    LARGE_INTEGER fileSize{};
    if (!GetFileSizeEx(file, &fileSize) || fileSize.QuadPart <
        static_cast<LONGLONG>(sizeof(IMAGE_DOS_HEADER))) {
        CloseHandle(file);
        return false;
    }

    HANDLE mapping = CreateFileMappingW(file, nullptr, PAGE_READONLY, 0, 0, nullptr);
    CloseHandle(file);
    if (!mapping) return false;

    const auto* base = static_cast<const unsigned char*>(
        MapViewOfFile(mapping, FILE_MAP_READ, 0, 0, 0));
    if (!base) {
        CloseHandle(mapping);
        return false;
    }

    bool valid = false;
    const auto* dos = reinterpret_cast<const IMAGE_DOS_HEADER*>(base);
    if (dos->e_magic == IMAGE_DOS_SIGNATURE && dos->e_lfanew >= 0) {
        const unsigned long long offset = static_cast<unsigned long long>(dos->e_lfanew);
        const unsigned long long required =
            sizeof(DWORD) + sizeof(IMAGE_FILE_HEADER) + sizeof(WORD);
        if (offset <= static_cast<unsigned long long>(fileSize.QuadPart) &&
            required <= static_cast<unsigned long long>(fileSize.QuadPart) - offset) {
            const auto* signature = reinterpret_cast<const DWORD*>(base + offset);
            const auto* header = reinterpret_cast<const IMAGE_FILE_HEADER*>(signature + 1);
            const auto* optionalMagic = reinterpret_cast<const WORD*>(header + 1);
            if (*signature == IMAGE_NT_SIGNATURE &&
                ((*optionalMagic == IMAGE_NT_OPTIONAL_HDR32_MAGIC &&
                    header->Machine == IMAGE_FILE_MACHINE_I386) ||
                 (*optionalMagic == IMAGE_NT_OPTIONAL_HDR64_MAGIC &&
                    header->Machine == IMAGE_FILE_MACHINE_AMD64))) {
                machine = header->Machine;
                valid = true;
            }
        }
    }

    UnmapViewOfFile(base);
    CloseHandle(mapping);
    return valid;
}

const wchar_t* PeMachineName(WORD machine) {
    if (machine == IMAGE_FILE_MACHINE_I386) return L"x86 (32-bit)";
    if (machine == IMAGE_FILE_MACHINE_AMD64) return L"x64 (64-bit)";
    return L"неизвестная архитектура";
}

bool IsWineEnvironment() {
    HMODULE ntdll = GetModuleHandleW(L"ntdll.dll");
    if (!ntdll) return false;

    const DWORD previousError = GetLastError();
    const bool detected = GetProcAddress(ntdll, "wine_get_version") != nullptr;
    SetLastError(previousError);
    return detected;
}

std::string ExceptionName(DWORD code) {
    switch (code) {
    case EXCEPTION_ACCESS_VIOLATION: return "EXCEPTION_ACCESS_VIOLATION";
    case EXCEPTION_ARRAY_BOUNDS_EXCEEDED: return "EXCEPTION_ARRAY_BOUNDS_EXCEEDED";
    case EXCEPTION_BREAKPOINT: return "EXCEPTION_BREAKPOINT";
    case EXCEPTION_DATATYPE_MISALIGNMENT: return "EXCEPTION_DATATYPE_MISALIGNMENT";
    case EXCEPTION_FLT_DIVIDE_BY_ZERO: return "EXCEPTION_FLT_DIVIDE_BY_ZERO";
    case EXCEPTION_ILLEGAL_INSTRUCTION: return "EXCEPTION_ILLEGAL_INSTRUCTION";
    case EXCEPTION_INT_DIVIDE_BY_ZERO: return "EXCEPTION_INT_DIVIDE_BY_ZERO";
    case EXCEPTION_PRIV_INSTRUCTION: return "EXCEPTION_PRIV_INSTRUCTION";
    case EXCEPTION_SINGLE_STEP: return "EXCEPTION_SINGLE_STEP";
    case STATUS_STACK_OVERFLOW: return "STATUS_STACK_OVERFLOW";
    default: {
        std::ostringstream out;
        out << "0x" << std::hex << std::uppercase << code;
        return out.str();
    }
    }
}

class TraceWriter {
public:
    bool Open(const std::wstring& path) {
        std::lock_guard<std::mutex> guard(mutex_);
        file_.open(path, std::ios::binary | std::ios::out | std::ios::trunc);
        return file_.is_open();
    }

    bool IsOpen() const {
        return file_.is_open();
    }

    void Emit(const std::string& event, const std::string& dataJson = "{}") {
        std::lock_guard<std::mutex> guard(mutex_);
        if (!file_.is_open() || capped_) return;
        const std::string line = "{\"timestampUtc\":" + JsonQuote(NowUtc()) +
            ",\"sequence\":" + U64(++sequence_) +
            ",\"thread\":\"TraceWin32Recorder\",\"event\":" + JsonQuote(event) +
            ",\"data\":" + (dataJson.empty() ? "{}" : dataJson) + "}\n";
        const auto current = file_.tellp();
        if (current >= 0 && static_cast<unsigned long long>(current) + line.size() > MAX_TRACE_BYTES) {
            capped_ = true;
            const std::string capLine = "{\"timestampUtc\":" + JsonQuote(NowUtc()) +
                ",\"sequence\":" + U64(++sequence_) +
                ",\"thread\":\"TraceWin32Recorder\",\"event\":\"trace_size_limit_reached\","
                "\"data\":{\"maxBytes\":" + U64(MAX_TRACE_BYTES) + "}}\n";
            file_ << capLine;
            file_.flush();
            return;
        }
        file_ << line;
        file_.flush();
    }

    void Close() {
        std::lock_guard<std::mutex> guard(mutex_);
        if (file_.is_open()) {
            file_.flush();
            file_.close();
        }
    }

private:
    mutable std::mutex mutex_;
    std::ofstream file_;
    unsigned long long sequence_ = 0;
    bool capped_ = false;
};

struct TraceRecord {
    std::string timestamp;
    std::string event;
    std::string raw;
    unsigned long long sequence = 0;
    double relativeSeconds = 0.0;
};

std::string ExtractJsonString(const std::string& line, const std::string& key) {
    const std::string token = "\"" + key + "\"";
    size_t p = line.find(token);
    if (p == std::string::npos) return {};
    p = line.find(':', p + token.size());
    if (p == std::string::npos) return {};
    p = line.find('"', p + 1);
    if (p == std::string::npos) return {};
    ++p;
    std::string value;
    while (p < line.size()) {
        char c = line[p++];
        if (c == '"') break;
        if (c == '\\' && p < line.size()) {
            const char escaped = line[p++];
            switch (escaped) {
            case '"': value.push_back('"'); break;
            case '\\': value.push_back('\\'); break;
            case '/': value.push_back('/'); break;
            case 'b': value.push_back('\b'); break;
            case 'f': value.push_back('\f'); break;
            case 'n': value.push_back('\n'); break;
            case 'r': value.push_back('\r'); break;
            case 't': value.push_back('\t'); break;
            case 'u':
                // Keep unknown Unicode escapes visible rather than corrupting the source line.
                if (p + 4 <= line.size()) {
                    value += "\\u";
                    value.append(line, p, 4);
                    p += 4;
                }
                break;
            default: value.push_back(escaped); break;
            }
        } else {
            value.push_back(c);
        }
    }
    return value;
}

unsigned long long ExtractJsonUnsigned(const std::string& line, const std::string& key) {
    const std::string token = "\"" + key + "\"";
    size_t p = line.find(token);
    if (p == std::string::npos) return 0;
    p = line.find(':', p + token.size());
    if (p == std::string::npos) return 0;
    ++p;
    while (p < line.size() && (line[p] == ' ' || line[p] == '\t')) ++p;
    try {
        return std::stoull(line.substr(p));
    } catch (...) {
        return 0;
    }
}

// Convert YYYY-MM-DDTHH:MM:SS.mmmZ into milliseconds since Unix epoch.
long long ParseUtcMillis(const std::string& value) {
    int year = 0, month = 0, day = 0, hour = 0, minute = 0, second = 0, millis = 0;
    if (sscanf_s(value.c_str(), "%4d-%2d-%2dT%2d:%2d:%2d.%3d",
        &year, &month, &day, &hour, &minute, &second, &millis) < 6) return -1;

    // Howard Hinnant's civil-date conversion; no local-time or CRT timezone dependency.
    year -= month <= 2;
    const int era = (year >= 0 ? year : year - 399) / 400;
    const unsigned yoe = static_cast<unsigned>(year - era * 400);
    const unsigned doy = (153U * static_cast<unsigned>(month + (month > 2 ? -3 : 9)) + 2U) / 5U
        + static_cast<unsigned>(day - 1);
    const unsigned doe = yoe * 365U + yoe / 4U - yoe / 100U + doy;
    const long long days = static_cast<long long>(era) * 146097LL +
        static_cast<long long>(doe) - 719468LL;
    return (((days * 24 + hour) * 60 + minute) * 60 + second) * 1000 + millis;
}

bool LoadTrace(const std::wstring& path, std::vector<TraceRecord>& records,
    size_t& invalidLines, std::string& error) {
    std::ifstream input(path, std::ios::binary);
    if (!input) {
        error = "Не удалось открыть файл: " + ToUtf8(path);
        return false;
    }
    std::string line;
    while (std::getline(input, line)) {
        if (line.empty()) continue;
        const std::string timestamp = ExtractJsonString(line, "timestampUtc");
        const std::string event = ExtractJsonString(line, "event");
        if (timestamp.empty() || event.empty()) {
            ++invalidLines;
            continue;
        }
        TraceRecord record;
        record.timestamp = timestamp;
        record.event = event;
        record.sequence = ExtractJsonUnsigned(line, "sequence");
        record.raw = std::move(line);
        records.push_back(std::move(record));
        if (records.size() >= MAX_TRACE_RECORDS) break;
    }
    if (records.empty()) {
        error = "В файле не найдено корректных записей JSONL.";
        return false;
    }
    const long long start = ParseUtcMillis(records.front().timestamp);
    for (auto& record : records) {
        const long long time = ParseUtcMillis(record.timestamp);
        record.relativeSeconds = (start >= 0 && time >= 0)
            ? static_cast<double>(time - start) / 1000.0 : 0.0;
    }
    return true;
}

std::string HtmlEscape(const std::string& value) {
    std::string out;
    out.reserve(value.size());
    for (char c : value) {
        switch (c) {
        case '&': out += "&amp;"; break;
        case '<': out += "&lt;"; break;
        case '>': out += "&gt;"; break;
        case '"': out += "&quot;"; break;
        case '\'': out += "&#39;"; break;
        default: out.push_back(c); break;
        }
    }
    return out;
}

std::string FormatSeconds(double seconds) {
    std::ostringstream out;
    out << "+" << std::fixed << std::setprecision(3) << seconds << " s";
    return out.str();
}

std::map<std::string, size_t> CountEvents(const std::vector<TraceRecord>& records) {
    std::map<std::string, size_t> counts;
    for (const auto& record : records) ++counts[record.event];
    return counts;
}

void WriteTraceColumn(std::ofstream& out, const std::string& title,
    const std::vector<TraceRecord>& records, size_t invalidLines) {
    const auto counts = CountEvents(records);
    const double duration = records.empty() ? 0.0 : records.back().relativeSeconds;
    out << "<section class=\"trace\"><h2>" << HtmlEscape(title) << "</h2>";
    out << "<p class=\"summary\">Записей: " << records.size()
        << " · Повреждённых/неподдержанных строк: " << invalidLines
        << " · Длительность: " << FormatSeconds(duration) << "</p>";
    out << "<details><summary>Сводка событий</summary><table><tr><th>event</th><th>count</th></tr>";
    for (const auto& item : counts) {
        out << "<tr><td>" << HtmlEscape(item.first) << "</td><td>" << item.second << "</td></tr>";
    }
    out << "</table></details><div class=\"timeline\">";
    for (const auto& record : records) {
        out << "<article class=\"entry\" data-event=\"" << HtmlEscape(record.event) << "\">";
        out << "<div class=\"entry-head\"><time>" << FormatSeconds(record.relativeSeconds)
            << "</time><span class=\"seq\">#" << record.sequence << "</span><strong>"
            << HtmlEscape(record.event) << "</strong></div>";
        out << "<details><summary>Исходная JSON-запись</summary><pre>"
            << HtmlEscape(record.raw) << "</pre></details></article>";
    }
    out << "</div></section>";
}

std::wstring PickOpenFile(HWND owner, const wchar_t* filter, const wchar_t* title) {
    wchar_t path[32768]{};
    OPENFILENAMEW dialog{};
    dialog.lStructSize = sizeof(dialog);
    dialog.hwndOwner = owner;
    dialog.lpstrFilter = filter;
    dialog.lpstrFile = path;
    dialog.nMaxFile = static_cast<DWORD>(std::size(path));
    dialog.lpstrTitle = title;
    dialog.Flags = OFN_FILEMUSTEXIST | OFN_PATHMUSTEXIST | OFN_NOCHANGEDIR;
    return GetOpenFileNameW(&dialog) ? path : L"";
}

std::wstring PickSaveFile(HWND owner, const wchar_t* filter, const wchar_t* title,
    const wchar_t* extension) {
    wchar_t path[32768] = L"Trace-cmp.html";
    OPENFILENAMEW dialog{};
    dialog.lStructSize = sizeof(dialog);
    dialog.hwndOwner = owner;
    dialog.lpstrFilter = filter;
    dialog.lpstrFile = path;
    dialog.nMaxFile = static_cast<DWORD>(std::size(path));
    dialog.lpstrTitle = title;
    dialog.lpstrDefExt = extension;
    dialog.Flags = OFN_OVERWRITEPROMPT | OFN_PATHMUSTEXIST | OFN_NOCHANGEDIR;
    return GetSaveFileNameW(&dialog) ? path : L"";
}

bool CreateComparisonReport(HWND owner, const std::wstring& ramenPath,
    const std::wstring& windowsPath, const std::wstring& outputPath,
    std::string& error) {
    std::vector<TraceRecord> ramen;
    std::vector<TraceRecord> windows;
    size_t ramenInvalid = 0, windowsInvalid = 0;
    if (!LoadTrace(ramenPath, ramen, ramenInvalid, error)) return false;
    if (!LoadTrace(windowsPath, windows, windowsInvalid, error)) return false;

    std::ofstream out(outputPath, std::ios::binary | std::ios::trunc);
    if (!out) {
        error = "Не удалось создать HTML-отчёт.";
        return false;
    }
    out << "<!doctype html><html lang=\"ru\"><meta charset=\"utf-8\"><meta name=\"viewport\" content=\"width=device-width,initial-scale=1\">";
    out << "<title>Trace — сравнение</title><style>"
        << "body{font:14px/1.45 Segoe UI,Arial,sans-serif;margin:20px;background:#10151c;color:#e7edf5}"
        << "h1{font-size:24px}h2{font-size:19px;margin:8px 0}.note{color:#aab8c8;max-width:1000px}"
        << ".toolbar{position:sticky;top:0;background:#10151c;padding:12px 0;z-index:2}"
        << "input{width:min(600px,90%);padding:9px;background:#1c2632;color:#fff;border:1px solid #465466;border-radius:6px}"
        << ".columns{display:grid;grid-template-columns:1fr 1fr;gap:14px;align-items:start}"
        << ".trace{min-width:0;border:1px solid #344353;border-radius:8px;padding:12px;background:#151e28}"
        << ".summary{color:#aab8c8}.timeline{max-height:75vh;overflow:auto}"
        << ".entry{border-top:1px solid #2b3948;padding:8px 2px}.entry-head{display:flex;gap:10px;align-items:baseline;flex-wrap:wrap}"
        << "time,.seq{font-family:Consolas,monospace;color:#93abc3}.entry strong{overflow-wrap:anywhere}"
        << "details{margin-top:5px;color:#b8c8d8}pre{white-space:pre-wrap;overflow-wrap:anywhere;background:#0c1117;padding:8px;border-radius:5px;font:12px Consolas,monospace}"
        << "table{border-collapse:collapse;width:100%}td,th{text-align:left;border-bottom:1px solid #344353;padding:4px}"
        << "@media(max-width:850px){.columns{grid-template-columns:1fr}.timeline{max-height:65vh}}"
        << "</style><body><h1>Trace — сравнение двух запусков</h1>";
    out << "<p class=\"note\">Слева — трейс Ramen, справа — Windows. Время каждой стороны нормализовано отдельно: 0.000 s — первая запись соответствующего файла. Это сравнение временных последовательностей и событий, а не автоматическое доказательство эквивалентности внутренних команд.</p>";
    out << "<div class=\"toolbar\"><input id=\"filter\" placeholder=\"Фильтр событий по названию…\" oninput=\"filterRows()\"></div>";
    out << "<div class=\"columns\">";
    WriteTraceColumn(out, "Ramen / emulator", ramen, ramenInvalid);
    WriteTraceColumn(out, "Windows / native process", windows, windowsInvalid);
    out << "</div><script>function filterRows(){const q=document.getElementById('filter').value.toLowerCase();document.querySelectorAll('.entry').forEach(e=>{e.style.display=e.dataset.event.toLowerCase().includes(q)?'':'none';});}</script></body></html>";
    out.close();
    if (!out) {
        error = "Ошибка записи HTML-отчёта.";
        return false;
    }
    ShellExecuteW(owner, L"open", outputPath.c_str(), nullptr, nullptr, SW_SHOWNORMAL);
    return true;
}

struct App;
void CALLBACK WinEventCallback(HWINEVENTHOOK, DWORD, HWND, LONG, LONG, DWORD, DWORD);

struct App {
    HWND window = nullptr;
    HWND exeEdit = nullptr;
    HWND argsEdit = nullptr;
    HWND outEdit = nullptr;
    HWND proxyEdit = nullptr;
    HWND status = nullptr;
    HWND log = nullptr;
    std::unique_ptr<TraceWriter> writer;
    PROCESS_INFORMATION process{};
    std::thread debugThread;
    std::atomic<bool> stopRequested{false};
    std::atomic<bool> recording{false};
    DWORD targetPid = 0;
    bool debugBackendActive = true;
    HWINEVENTHOOK hooks[4]{};

    void Log(const std::wstring& text) {
        if (!log) return;
        const int length = GetWindowTextLengthW(log);
        SendMessageW(log, EM_SETSEL, length, length);
        std::wstring line = text + L"\r\n";
        SendMessageW(log, EM_REPLACESEL, FALSE, reinterpret_cast<LPARAM>(line.c_str()));
    }

    void SetStatus(const std::wstring& text) {
        if (status) SetWindowTextW(status, text.c_str());
    }

    std::wstring Read(HWND control) const {
        const int length = GetWindowTextLengthW(control);
        std::wstring value(static_cast<size_t>(length) + 1, L'\0');
        if (length > 0) GetWindowTextW(control, value.data(), length + 1);
        value.resize(static_cast<size_t>(length));
        return value;
    }

    void UnhookWindowsEvents() {
        for (auto& hook : hooks) {
            if (hook) UnhookWinEvent(hook);
            hook = nullptr;
        }
    }

    void FinishOnUi() {
        UnhookWindowsEvents();
        if (debugThread.joinable()) debugThread.join();
        if (process.hThread) CloseHandle(process.hThread);
        if (process.hProcess) CloseHandle(process.hProcess);
        process = {};
        targetPid = 0;
        recording = false;
        if (writer) {
            writer->Close();
            writer.reset();
        }
        EnableWindow(GetDlgItem(window, ID_START), TRUE);
        EnableWindow(GetDlgItem(window, ID_STOP), FALSE);
        SetStatus(L"Запись остановлена. JSONL сохранён.");
        Log(L"Запись завершена.");
    }

    bool StartCapture() {
        if (recording) return false;
        if (debugThread.joinable() || writer) FinishOnUi();
        const std::wstring exe = Read(exeEdit);
        const std::wstring args = Read(argsEdit);
        std::wstring output = Read(outEdit);
        if (exe.empty()) {
            MessageBoxW(window, L"Сначала укажи EXE игры.", L"Trace", MB_ICONINFORMATION);
            return false;
        }
        if (output.empty()) {
            MessageBoxW(window, L"Укажи файл для сохранения JSONL.", L"Trace", MB_ICONINFORMATION);
            return false;
        }

        const std::wstring proxySource = Read(proxyEdit);
        bool proxyConfigCopied = false;
        size_t slash = exe.find_last_of(L"\\/");
        std::wstring workingDirectory = slash == std::wstring::npos ? L"." : exe.substr(0, slash);
        if (!proxySource.empty()) {
            if (GetFileAttributesW(proxySource.c_str()) == INVALID_FILE_ATTRIBUTES) {
                MessageBoxW(window, L"Выбранная proxy DLL не найдена.", L"Trace", MB_ICONERROR);
                return false;
            }

            WORD gameMachine = 0;
            WORD proxyMachine = 0;
            if (!ReadPeMachine(exe, gameMachine)) {
                MessageBoxW(window,
                    L"Не удалось определить архитектуру EXE игры. Выбери настоящий PE-файл игры, а не ярлык или установщик.",
                    L"Trace — проверка игры", MB_ICONERROR);
                return false;
            }
            if (!ReadPeMachine(proxySource, proxyMachine)) {
                MessageBoxW(window,
                    L"Не удалось определить архитектуру выбранной proxy DLL. Возможно, файл повреждён или не является DLL Windows.",
                    L"Trace — проверка proxy DLL", MB_ICONERROR);
                return false;
            }
            if (gameMachine != proxyMachine) {
                const std::wstring message =
                    L"Разрядность игры и proxy DLL не совпадает.\n\nИгра: " +
                    std::wstring(PeMachineName(gameMachine)) +
                    L"\nProxy DLL: " + PeMachineName(proxyMachine) +
                    L"\n\nWindows не сможет загрузить такую DLL в процесс игры.";
                MessageBoxW(window, message.c_str(), L"Trace — несовместимая DLL", MB_ICONERROR);
                return false;
            }
            const std::wstring proxyDestination = workingDirectory + L"\\winmm.dll";
            wchar_t sourceFull[MAX_PATH * 4]{}, destinationFull[MAX_PATH * 4]{};
            GetFullPathNameW(proxySource.c_str(), static_cast<DWORD>(std::size(sourceFull)), sourceFull, nullptr);
            GetFullPathNameW(proxyDestination.c_str(), static_cast<DWORD>(std::size(destinationFull)), destinationFull, nullptr);
            if (CompareStringOrdinal(sourceFull, -1, destinationFull, -1, TRUE) != CSTR_EQUAL) {
                if (GetFileAttributesW(proxyDestination.c_str()) != INVALID_FILE_ATTRIBUTES) {
                    MessageBoxW(window,
                        L"В папке игры уже есть winmm.dll. Trace не будет перезаписывать её.\n"
                        L"Сделай резервную копию и установи прокси вручную либо выбери папку без существующей DLL.",
                        L"Trace — proxy DLL", MB_ICONWARNING);
                    return false;
                }
                if (!CopyFileW(proxySource.c_str(), proxyDestination.c_str(), TRUE)) {
                    const DWORD error = GetLastError();
                    MessageBoxW(window, (L"Не удалось положить proxy DLL рядом с игрой. Код ошибки: " +
                        std::to_wstring(error)).c_str(), L"Trace — proxy DLL", MB_ICONERROR);
                    return false;
                }
            }
            wchar_t traceExePath[MAX_PATH * 4]{};
            GetModuleFileNameW(nullptr, traceExePath, static_cast<DWORD>(std::size(traceExePath)));
            std::wstring traceDirectory(traceExePath);
            const size_t traceSlash = traceDirectory.find_last_of(L"\\/");
            traceDirectory = traceSlash == std::wstring::npos ? L"." : traceDirectory.substr(0, traceSlash);
            const std::wstring configSource = traceDirectory + L"\\trace-proxy.ini";
            const std::wstring configDestination = workingDirectory + L"\\trace-proxy.ini";
            if (GetFileAttributesW(configSource.c_str()) != INVALID_FILE_ATTRIBUTES &&
                GetFileAttributesW(configDestination.c_str()) == INVALID_FILE_ATTRIBUTES) {
                proxyConfigCopied = CopyFileW(configSource.c_str(), configDestination.c_str(), TRUE) != FALSE;
            }
        }

        writer = std::make_unique<TraceWriter>();
        if (!writer->Open(output)) {
            writer.reset();
            MessageBoxW(window, L"Не удалось создать файл трейса. Проверь путь и права доступа.",
                L"Trace", MB_ICONERROR);
            return false;
        }

        std::wstring commandLine = L"\"" + exe + L"\"";
        if (!args.empty()) commandLine += L" " + args;
        std::vector<wchar_t> mutableCommand(commandLine.begin(), commandLine.end());
        mutableCommand.push_back(L'\0');

        STARTUPINFOW startup{};
        startup.cb = sizeof(startup);
        PROCESS_INFORMATION pi{};
        const bool wineEnvironment = IsWineEnvironment();
        BOOL created = FALSE;
        DWORD debugCreateError = ERROR_SUCCESS;
        debugBackendActive = false;

        // Wine/Winlator may accept DEBUG_ONLY_THIS_PROCESS at CreateProcess time
        // but fail later when WaitForDebugEvent is called. Skip that backend
        // there and keep the independent in-process proxy instrumentation.
        if (!wineEnvironment) {
            created = CreateProcessW(
                exe.c_str(), mutableCommand.data(), nullptr, nullptr, FALSE,
                DEBUG_ONLY_THIS_PROCESS | CREATE_UNICODE_ENVIRONMENT,
                nullptr, workingDirectory.empty() ? nullptr : workingDirectory.c_str(),
                &startup, &pi);
            debugCreateError = created ? ERROR_SUCCESS : GetLastError();
            debugBackendActive = created != FALSE;
        } else {
            debugCreateError = ERROR_NOT_SUPPORTED;
        }

        if (!created) {
            created = CreateProcessW(
                exe.c_str(), mutableCommand.data(), nullptr, nullptr, FALSE,
                CREATE_UNICODE_ENVIRONMENT,
                nullptr, workingDirectory.empty() ? nullptr : workingDirectory.c_str(),
                &startup, &pi);
        }
        if (!created) {
            const DWORD fallbackError = GetLastError();
            writer->Close();
            writer.reset();
            const std::wstring debugLabel = wineEnvironment
                ? L"Debug API пропущен для Wine/Winlator"
                : L"ошибка Debug API: " + std::to_wstring(debugCreateError);
            MessageBoxW(window, (L"Не удалось запустить игру. " + debugLabel +
                L"; ошибка обычного запуска: " +
                std::to_wstring(fallbackError)).c_str(), L"Trace", MB_ICONERROR);
            return false;
        }

        process = pi;
        targetPid = pi.dwProcessId;
        stopRequested = false;
        recording = true;

        writer->Emit("trace_recording_started",
            "{\"source\":\"trace_controls\",\"format\":\"ramen-jsonl-compatible-envelope\"}");
        writer->Emit("trace_metadata",
            "{\"tool\":\"Trace\",\"version\":\"0.1.0\",\"backend\":" +
            JsonQuote(debugBackendActive ? "Win32 Debug API + WinEvent" : "Process sampling + WinEvent") +
            ",\"targetPath\":" + JsonQuote(ToUtf8(exe)) +
            ",\"arguments\":" + JsonQuote(ToUtf8(args)) +
            ",\"processId\":" + U64(targetPid) +
            ",\"note\":\"OS-level observation; not an internal System-NNN command trace\"}");
        if (!debugBackendActive) {
            const std::string reason = wineEnvironment
                ? "Wine runtime detected; Debug API intentionally skipped"
                : "DEBUG_ONLY_THIS_PROCESS launch was rejected; using process/window sampling only";
            writer->Emit("native_debug_api_unavailable",
                "{\"reason\":" + JsonQuote(reason) +
                ",\"error\":" + U64(debugCreateError) +
                ",\"environment\":" + JsonQuote(wineEnvironment ? "wine" : "unknown") + "}");
            Log(wineEnvironment
                ? L"Обнаружена среда Wine/Winlator; использую совместимый режим без Debug API."
                : L"Debug API недоступен; использую ограниченный режим: окно, время CPU и память процесса.");
        }

        if (proxyConfigCopied) {
            writer->Emit("native_proxy_config_deployed",
                "{\"destinationPath\":" + JsonQuote(ToUtf8(workingDirectory + L"\\trace-proxy.ini")) +
                ",\"note\":\"Trace uses a dedicated config filename to avoid colliding with a game's own trace.ini.\"}");
        }
        if (!proxySource.empty()) {
            writer->Emit("native_proxy_deployment_requested",
                "{\"sourcePath\":" + JsonQuote(ToUtf8(proxySource)) +
                ",\"destinationPath\":" + JsonQuote(ToUtf8(workingDirectory + L"\\winmm.dll")) +
                ",\"note\":\"The proxy file is copied next to the game only when that path was previously absent.\"}");
        }

        writer->Emit("native_process_created",
            "{\"processId\":" + U64(targetPid) +
            ",\"threadId\":" + U64(pi.dwThreadId) +
            ",\"imagePath\":" + JsonQuote(ToUtf8(exe)) +
            ",\"workingDirectory\":" + JsonQuote(ToUtf8(workingDirectory)) +
            ",\"arguments\":" + JsonQuote(ToUtf8(args)) +
            ",\"captureBackend\":" + JsonQuote(debugBackendActive ? "debug-api" : "process-sampling") + "}");

        const DWORD flags = WINEVENT_OUTOFCONTEXT | WINEVENT_SKIPOWNPROCESS;
        hooks[0] = SetWinEventHook(EVENT_SYSTEM_FOREGROUND, EVENT_SYSTEM_FOREGROUND,
            nullptr, WinEventCallback, targetPid, 0, flags);
        hooks[1] = SetWinEventHook(EVENT_OBJECT_CREATE, EVENT_OBJECT_LOCATIONCHANGE,
            nullptr, WinEventCallback, targetPid, 0, flags);
        hooks[2] = SetWinEventHook(EVENT_SYSTEM_MINIMIZESTART, EVENT_SYSTEM_MINIMIZEEND,
            nullptr, WinEventCallback, targetPid, 0, flags);
        hooks[3] = SetWinEventHook(EVENT_SYSTEM_DIALOGSTART, EVENT_SYSTEM_DIALOGEND,
            nullptr, WinEventCallback, targetPid, 0, flags);

        if (!hooks[0] && !hooks[1] && !hooks[2] && !hooks[3]) {
            writer->Emit("native_window_observer_unavailable",
                "{\"reason\":\"SetWinEventHook returned no active hooks\",\"lastError\":" +
                U64(GetLastError()) + "}");
            Log(L"Предупреждение: WinEvent hooks недоступны; будут записываться отладочные события процесса.");
        }

        debugThread = std::thread([this] { DebugLoop(); });
        EnableWindow(GetDlgItem(window, ID_START), FALSE);
        EnableWindow(GetDlgItem(window, ID_STOP), TRUE);
        SetStatus(L"Идёт запись…");
        Log(L"Игра запущена. Записываю события процесса и окна.");
        return true;
    }

    void StopCapture() {
        if (!recording) return;
        SetStatus(L"Останавливаю запись…");
        Log(L"Останавливаю сбор событий; игра останется запущенной, если Debug API позволит отсоединиться.");
        stopRequested = true;
    }

    void MonitorWithoutDebugApi() {
        bool processExited = false;
        DWORD lastSample = GetTickCount();
        while (!stopRequested.load()) {
            const DWORD wait = WaitForSingleObject(process.hProcess, 250);
            if (wait == WAIT_OBJECT_0) {
                DWORD exitCode = 0;
                GetExitCodeProcess(process.hProcess, &exitCode);
                writer->Emit("native_process_exited",
                    "{\"processId\":" + U64(targetPid) +
                    ",\"exitCode\":" + U64(exitCode) +
                    ",\"captureBackend\":\"process-sampling\"}");
                processExited = true;
                break;
            }
            if (wait == WAIT_FAILED) {
                writer->Emit("native_process_wait_error",
                    "{\"processId\":" + U64(targetPid) +
                    ",\"error\":" + U64(GetLastError()) + "}");
                break;
            }
            if (GetTickCount() - lastSample >= 1000) {
                PROCESS_MEMORY_COUNTERS_EX memory{};
                memory.cb = sizeof(memory);
                FILETIME creation{}, exit{}, kernel{}, user{};
                const bool haveMemory = GetProcessMemoryInfo(
                    process.hProcess, reinterpret_cast<PROCESS_MEMORY_COUNTERS*>(&memory), sizeof(memory)) != FALSE;
                const bool haveTimes = GetProcessTimes(process.hProcess, &creation, &exit, &kernel, &user) != FALSE;
                writer->Emit("native_process_sample",
                    "{\"processId\":" + U64(targetPid) +
                    ",\"workingSetBytes\":" + U64(haveMemory ? memory.WorkingSetSize : 0) +
                    ",\"privateUsageBytes\":" + U64(haveMemory ? memory.PrivateUsage : 0) +
                    ",\"kernelTime100ns\":" + U64(haveTimes ?
                        (static_cast<unsigned long long>(kernel.dwHighDateTime) << 32 | kernel.dwLowDateTime) : 0) +
                    ",\"userTime100ns\":" + U64(haveTimes ?
                        (static_cast<unsigned long long>(user.dwHighDateTime) << 32 | user.dwLowDateTime) : 0) + "}");
                lastSample = GetTickCount();
            }
        }
        writer->Emit("trace_recording_stopped",
            "{\"source\":\"trace_controls\",\"processExited\":" +
            std::string(processExited ? "true" : "false") +
            ",\"captureBackend\":\"process-sampling\"}");
        recording = false;
        PostMessageW(window, WM_CAPTURE_FINISHED, processExited ? 1 : 0, 0);
    }

    void DebugLoop() {
        if (!debugBackendActive) {
            MonitorWithoutDebugApi();
            return;
        }
        bool processExited = false;
        bool initialBreakpointConsumed = false;
        DWORD lastSample = GetTickCount();

        while (!stopRequested.load()) {
            DEBUG_EVENT event{};
            if (WaitForDebugEvent(&event, 100)) {
                DWORD continueStatus = DBG_CONTINUE;
                switch (event.dwDebugEventCode) {
                case CREATE_PROCESS_DEBUG_EVENT: {
                    const auto& info = event.u.CreateProcessInfo;
                    const std::wstring image = GetHandlePath(info.hFile);
                    writer->Emit("native_debug_process_event",
                        "{\"event\":\"create_process\",\"processId\":" + U64(event.dwProcessId) +
                        ",\"threadId\":" + U64(event.dwThreadId) +
                        ",\"imagePath\":" + JsonQuote(ToUtf8(image)) +
                        ",\"imageBase\":" + JsonQuote(HexPtr(info.lpBaseOfImage)) +
                        ",\"startAddress\":" + JsonQuote(HexPtr(info.lpStartAddress)) + "}");
                    if (info.hFile) CloseHandle(info.hFile);
                    if (info.hThread) CloseHandle(info.hThread);
                    if (info.hProcess) CloseHandle(info.hProcess);
                    break;
                }
                case CREATE_THREAD_DEBUG_EVENT:
                    writer->Emit("native_thread_created",
                        "{\"processId\":" + U64(event.dwProcessId) +
                        ",\"threadId\":" + U64(event.dwThreadId) +
                        ",\"startAddress\":" + JsonQuote(HexPtr(event.u.CreateThread.lpStartAddress)) + "}");
                    if (event.u.CreateThread.hThread) CloseHandle(event.u.CreateThread.hThread);
                    break;
                case EXIT_THREAD_DEBUG_EVENT:
                    writer->Emit("native_thread_exited",
                        "{\"processId\":" + U64(event.dwProcessId) +
                        ",\"threadId\":" + U64(event.dwThreadId) +
                        ",\"exitCode\":" + U64(event.u.ExitThread.dwExitCode) + "}");
                    break;
                case LOAD_DLL_DEBUG_EVENT: {
                    const auto& info = event.u.LoadDll;
                    const std::wstring path = GetHandlePath(info.hFile);
                    writer->Emit("native_module_loaded",
                        "{\"processId\":" + U64(event.dwProcessId) +
                        ",\"threadId\":" + U64(event.dwThreadId) +
                        ",\"modulePath\":" + JsonQuote(ToUtf8(path)) +
                        ",\"imageBase\":" + JsonQuote(HexPtr(info.lpBaseOfDll)) +
                        ",\"debugInfoOffset\":" + U64(info.dwDebugInfoFileOffset) + "}");
                    if (info.hFile) CloseHandle(info.hFile);
                    break;
                }
                case UNLOAD_DLL_DEBUG_EVENT:
                    writer->Emit("native_module_unloaded",
                        "{\"processId\":" + U64(event.dwProcessId) +
                        ",\"threadId\":" + U64(event.dwThreadId) +
                        ",\"imageBase\":" + JsonQuote(HexPtr(event.u.UnloadDll.lpBaseOfDll)) + "}");
                    break;
                case OUTPUT_DEBUG_STRING_EVENT: {
                    const auto& info = event.u.DebugString;
                    const size_t length = std::min<size_t>(info.nDebugStringLength, MAX_DEBUG_STRING_CHARS);
                    std::string message;
                    if (length > 0) {
                        if (info.fUnicode) {
                            std::vector<wchar_t> buffer(length + 1, L'\0');
                            SIZE_T read = 0;
                            if (ReadProcessMemory(process.hProcess, info.lpDebugStringData,
                                buffer.data(), length * sizeof(wchar_t), &read)) {
                                message = ToUtf8(std::wstring(buffer.data(), read / sizeof(wchar_t)));
                            }
                        } else {
                            std::vector<char> buffer(length + 1, '\0');
                            SIZE_T read = 0;
                            if (ReadProcessMemory(process.hProcess, info.lpDebugStringData,
                                buffer.data(), length, &read)) {
                                const int wideSize = MultiByteToWideChar(CP_ACP, 0, buffer.data(),
                                    static_cast<int>(read), nullptr, 0);
                                std::wstring wide(static_cast<size_t>(std::max(0, wideSize)), L'\0');
                                if (wideSize > 0) MultiByteToWideChar(CP_ACP, 0, buffer.data(),
                                    static_cast<int>(read), wide.data(), wideSize);
                                message = ToUtf8(wide);
                            }
                        }
                    }
                    writer->Emit("native_debug_string",
                        "{\"processId\":" + U64(event.dwProcessId) +
                        ",\"threadId\":" + U64(event.dwThreadId) +
                        ",\"unicode\":" + std::string(info.fUnicode ? "true" : "false") +
                        ",\"message\":" + JsonQuote(message) + "}");
                    break;
                }
                case EXCEPTION_DEBUG_EVENT: {
                    const auto& info = event.u.Exception;
                    const DWORD code = info.ExceptionRecord.ExceptionCode;
                    writer->Emit("native_exception",
                        "{\"processId\":" + U64(event.dwProcessId) +
                        ",\"threadId\":" + U64(event.dwThreadId) +
                        ",\"code\":" + U64(code) +
                        ",\"name\":" + JsonQuote(ExceptionName(code)) +
                        ",\"address\":" + JsonQuote(HexPtr(info.ExceptionRecord.ExceptionAddress)) +
                        ",\"firstChance\":" + std::string(info.dwFirstChance ? "true" : "false") + "}");
                    // Consume only the first loader breakpoint; pass later breakpoints/exceptions to the process.
                    if (code == EXCEPTION_BREAKPOINT && info.dwFirstChance && !initialBreakpointConsumed) {
                        initialBreakpointConsumed = true;
                        continueStatus = DBG_CONTINUE;
                    } else {
                        continueStatus = DBG_EXCEPTION_NOT_HANDLED;
                    }
                    break;
                }
                case EXIT_PROCESS_DEBUG_EVENT:
                    writer->Emit("native_process_exited",
                        "{\"processId\":" + U64(event.dwProcessId) +
                        ",\"threadId\":" + U64(event.dwThreadId) +
                        ",\"exitCode\":" + U64(event.u.ExitProcess.dwExitCode) + "}");
                    processExited = true;
                    break;
                case RIP_EVENT:
                    writer->Emit("native_debug_rip",
                        "{\"processId\":" + U64(event.dwProcessId) +
                        ",\"threadId\":" + U64(event.dwThreadId) +
                        ",\"error\":" + U64(event.u.RipInfo.dwError) +
                        ",\"type\":" + U64(event.u.RipInfo.dwType) + "}");
                    break;
                default:
                    writer->Emit("native_debug_event",
                        "{\"processId\":" + U64(event.dwProcessId) +
                        ",\"threadId\":" + U64(event.dwThreadId) +
                        ",\"debugEventCode\":" + U64(event.dwDebugEventCode) + "}");
                    break;
                }

                ContinueDebugEvent(event.dwProcessId, event.dwThreadId, continueStatus);
                if (processExited) break;
            } else {
                const DWORD error = GetLastError();
                if (error != ERROR_SEM_TIMEOUT) {
                    writer->Emit("native_debug_wait_error",
                        "{\"error\":" + U64(error) + "}");

                    // Some Wine/Winlator builds accept the debug launch flag
                    // but have no usable debug-event handle. If the wait fails
                    // with ERROR_INVALID_HANDLE, downgrade to process sampling
                    // instead of stopping the entire recording immediately.
                    if (error == ERROR_INVALID_HANDLE) {
                        const BOOL detached = DebugActiveProcessStop(targetPid);
                        const DWORD detachError = detached ? ERROR_SUCCESS : GetLastError();
                        writer->Emit(detached ? "native_debugger_detached" : "native_debugger_detach_failed",
                            "{\"processId\":" + U64(targetPid) +
                            ",\"error\":" + U64(detachError) + "}");

                        if (detached || detachError == ERROR_INVALID_HANDLE) {
                            writer->Emit("native_debug_api_runtime_fallback",
                                "{\"reason\":\"WaitForDebugEvent returned ERROR_INVALID_HANDLE; continuing with process/window sampling\","
                                "\"debugWaitError\":" + U64(error) +
                                ",\"detachError\":" + U64(detachError) + "}");
                            debugBackendActive = false;
                            MonitorWithoutDebugApi();
                            return;
                        }
                    }
                    break;
                }
            }

            if (GetTickCount() - lastSample >= 1000) {
                PROCESS_MEMORY_COUNTERS_EX memory{};
                memory.cb = sizeof(memory);
                FILETIME creation{}, exit{}, kernel{}, user{};
                const bool haveMemory = GetProcessMemoryInfo(
                    process.hProcess, reinterpret_cast<PROCESS_MEMORY_COUNTERS*>(&memory), sizeof(memory)) != FALSE;
                const bool haveTimes = GetProcessTimes(process.hProcess, &creation, &exit, &kernel, &user) != FALSE;
                if (haveMemory || haveTimes) {
                    writer->Emit("native_process_sample",
                        "{\"processId\":" + U64(targetPid) +
                        ",\"workingSetBytes\":" + U64(haveMemory ? memory.WorkingSetSize : 0) +
                        ",\"privateUsageBytes\":" + U64(haveMemory ? memory.PrivateUsage : 0) +
                        ",\"kernelTime100ns\":" + U64(haveTimes ?
                            (static_cast<unsigned long long>(kernel.dwHighDateTime) << 32 |
                            kernel.dwLowDateTime) : 0) +
                        ",\"userTime100ns\":" + U64(haveTimes ?
                            (static_cast<unsigned long long>(user.dwHighDateTime) << 32 |
                            user.dwLowDateTime) : 0) + "}");
                }
                lastSample = GetTickCount();
            }
        }

        if (!processExited && targetPid != 0) {
            const BOOL detached = DebugActiveProcessStop(targetPid);
            writer->Emit(detached ? "native_debugger_detached" : "native_debugger_detach_failed",
                "{\"processId\":" + U64(targetPid) +
                ",\"error\":" + U64(detached ? 0 : GetLastError()) + "}");
        }
        writer->Emit("trace_recording_stopped",
            "{\"source\":\"trace_controls\",\"processExited\":" +
            std::string(processExited ? "true" : "false") + "}");
        recording = false;
        PostMessageW(window, WM_CAPTURE_FINISHED, processExited ? 1 : 0, 0);
    }
};

App* g_app = nullptr;

void CALLBACK WinEventCallback(HWINEVENTHOOK, DWORD event, HWND hwnd,
    LONG objectId, LONG childId, DWORD eventThread, DWORD eventTime) {
    App* app = g_app;
    if (!app || !app->recording || !app->writer || !hwnd) return;

    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    if (pid != app->targetPid) return;

    std::string eventName;
    switch (event) {
    case EVENT_SYSTEM_FOREGROUND: eventName = "native_window_foreground"; break;
    case EVENT_OBJECT_CREATE: eventName = "native_window_object_created"; break;
    case EVENT_OBJECT_DESTROY: eventName = "native_window_object_destroyed"; break;
    case EVENT_OBJECT_SHOW: eventName = "native_window_shown"; break;
    case EVENT_OBJECT_HIDE: eventName = "native_window_hidden"; break;
    case EVENT_OBJECT_NAMECHANGE: eventName = "native_window_name_changed"; break;
    case EVENT_OBJECT_LOCATIONCHANGE: eventName = "native_window_location_changed"; break;
    case EVENT_SYSTEM_MINIMIZESTART: eventName = "native_window_minimize_started"; break;
    case EVENT_SYSTEM_MINIMIZEEND: eventName = "native_window_minimize_ended"; break;
    case EVENT_SYSTEM_DIALOGSTART: eventName = "native_dialog_started"; break;
    case EVENT_SYSTEM_DIALOGEND: eventName = "native_dialog_ended"; break;
    default: return;
    }

    wchar_t title[512]{};
    wchar_t className[256]{};
    GetWindowTextW(hwnd, title, static_cast<int>(std::size(title)));
    GetClassNameW(hwnd, className, static_cast<int>(std::size(className)));
    RECT rect{};
    const bool hasRect = GetWindowRect(hwnd, &rect) != FALSE;
    app->writer->Emit(eventName,
        "{\"processId\":" + U64(pid) +
        ",\"eventThreadId\":" + U64(eventThread) +
        ",\"eventTimeMs\":" + U64(eventTime) +
        ",\"window\":" + JsonQuote(HexPtr(hwnd)) +
        ",\"objectId\":" + std::to_string(objectId) +
        ",\"childId\":" + std::to_string(childId) +
        ",\"title\":" + JsonQuote(ToUtf8(title)) +
        ",\"className\":" + JsonQuote(ToUtf8(className)) +
        ",\"rect\":" + (hasRect ?
            ("{\"left\":" + std::to_string(rect.left) + ",\"top\":" + std::to_string(rect.top) +
             ",\"right\":" + std::to_string(rect.right) + ",\"bottom\":" + std::to_string(rect.bottom) + "}") :
            "null") + "}");
}

void CreateUi(App* app) {
    const DWORD labelStyle = WS_CHILD | WS_VISIBLE;
    const DWORD editStyle = WS_CHILD | WS_VISIBLE | WS_TABSTOP | WS_BORDER | ES_AUTOHSCROLL;
    CreateWindowW(L"STATIC", L"EXE игры", labelStyle, 18, 20, 105, 22, app->window, nullptr, nullptr, nullptr);
    app->exeEdit = CreateWindowW(L"EDIT", L"", editStyle, 130, 17, 430, 25, app->window,
        reinterpret_cast<HMENU>(ID_EXE), nullptr, nullptr);
    CreateWindowW(L"BUTTON", L"Выбрать…", WS_CHILD | WS_VISIBLE | WS_TABSTOP,
        570, 17, 112, 25, app->window, reinterpret_cast<HMENU>(ID_BROWSE_EXE), nullptr, nullptr);

    CreateWindowW(L"STATIC", L"Аргументы", labelStyle, 18, 55, 105, 22, app->window, nullptr, nullptr, nullptr);
    app->argsEdit = CreateWindowW(L"EDIT", L"", editStyle, 130, 52, 552, 25, app->window,
        reinterpret_cast<HMENU>(ID_ARGS), nullptr, nullptr);

    CreateWindowW(L"STATIC", L"Файл JSONL", labelStyle, 18, 90, 105, 22, app->window, nullptr, nullptr, nullptr);
    app->outEdit = CreateWindowW(L"EDIT", L"", editStyle, 130, 87, 430, 25, app->window,
        reinterpret_cast<HMENU>(ID_OUT), nullptr, nullptr);
    CreateWindowW(L"BUTTON", L"Куда сохранить…", WS_CHILD | WS_VISIBLE | WS_TABSTOP,
        570, 87, 112, 25, app->window, reinterpret_cast<HMENU>(ID_BROWSE_OUT), nullptr, nullptr);

    CreateWindowW(L"STATIC", L"Proxy winmm.dll", labelStyle, 18, 122, 105, 22, app->window, nullptr, nullptr, nullptr);
    app->proxyEdit = CreateWindowW(L"EDIT", L"", editStyle, 130, 119, 430, 25, app->window,
        reinterpret_cast<HMENU>(ID_PROXY), nullptr, nullptr);
    CreateWindowW(L"BUTTON", L"Выбрать DLL…", WS_CHILD | WS_VISIBLE | WS_TABSTOP,
        570, 119, 112, 25, app->window, reinterpret_cast<HMENU>(ID_BROWSE_PROXY), nullptr, nullptr);

    CreateWindowW(L"BUTTON", L"Запустить игру + запись", WS_CHILD | WS_VISIBLE | WS_TABSTOP,
        18, 160, 210, 34, app->window, reinterpret_cast<HMENU>(ID_START), nullptr, nullptr);
    CreateWindowW(L"BUTTON", L"Остановить запись", WS_CHILD | WS_VISIBLE | WS_TABSTOP | WS_DISABLED,
        238, 160, 180, 34, app->window, reinterpret_cast<HMENU>(ID_STOP), nullptr, nullptr);
    CreateWindowW(L"BUTTON", L"Сравнить с Ramen", WS_CHILD | WS_VISIBLE | WS_TABSTOP,
        428, 160, 254, 34, app->window, reinterpret_cast<HMENU>(ID_COMPARE), nullptr, nullptr);

    app->status = CreateWindowW(L"STATIC", L"F9/F10 в игре управляют сегментом записи прокси.",
        labelStyle, 18, 204, 664, 25, app->window, reinterpret_cast<HMENU>(ID_STATUS), nullptr, nullptr);
    app->log = CreateWindowExW(WS_EX_CLIENTEDGE, L"EDIT", L"",
        WS_CHILD | WS_VISIBLE | WS_VSCROLL | ES_MULTILINE | ES_AUTOVSCROLL | ES_READONLY,
        18, 233, 664, 290, app->window, reinterpret_cast<HMENU>(ID_LOG), nullptr, nullptr);
}

LRESULT CALLBACK WindowProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam) {
    App* app = reinterpret_cast<App*>(GetWindowLongPtrW(hwnd, GWLP_USERDATA));
    if (message == WM_NCCREATE) {
        auto* create = reinterpret_cast<CREATESTRUCTW*>(lParam);
        app = static_cast<App*>(create->lpCreateParams);
        SetWindowLongPtrW(hwnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(app));
        app->window = hwnd;
    }
    if (!app) return DefWindowProcW(hwnd, message, wParam, lParam);

    switch (message) {
    case WM_CREATE:
        CreateUi(app);
        return 0;
    case WM_COMMAND:
        switch (LOWORD(wParam)) {
        case ID_BROWSE_EXE: {
            const std::wstring path = PickOpenFile(hwnd,
                L"Windows-программы (*.exe)\0*.exe\0Все файлы (*.*)\0*.*\0\0",
                L"Выбери исполняемый файл игры");
            if (!path.empty()) {
                SetWindowTextW(app->exeEdit, path.c_str());
                const size_t slash = path.find_last_of(L"\\/");
                const std::wstring stem = path.substr(slash == std::wstring::npos ? 0 : slash + 1);
                const size_t dot = stem.find_last_of(L'.');
                const std::wstring output = (dot == std::wstring::npos ? stem : stem.substr(0, dot)) + L"-windows.jsonl";
                SetWindowTextW(app->outEdit, output.c_str());
            }
            return 0;
        }
        case ID_BROWSE_PROXY: {
            const std::wstring path = PickOpenFile(hwnd,
                L"Win32 proxy DLL (*.dll)\0*.dll\0Все файлы (*.*)\0*.*\0\0",
                L"Выбери winmm proxy DLL");
            if (!path.empty()) SetWindowTextW(app->proxyEdit, path.c_str());
            return 0;
        }
        case ID_BROWSE_OUT: {
            const std::wstring path = PickSaveFile(hwnd,
                L"JSON Lines (*.jsonl)\0*.jsonl\0Все файлы (*.*)\0*.*\0\0",
                L"Сохранить Windows-трейс", L"jsonl");
            if (!path.empty()) SetWindowTextW(app->outEdit, path.c_str());
            return 0;
        }
        case ID_START:
            app->StartCapture();
            return 0;
        case ID_STOP:
            app->StopCapture();
            return 0;
        case ID_COMPARE: {
            const std::wstring ramen = PickOpenFile(hwnd,
                L"JSON Lines (*.jsonl)\0*.jsonl\0Все файлы (*.*)\0*.*\0\0",
                L"Выбери трейс из Ramen");
            if (ramen.empty()) return 0;
            const std::wstring windows = PickOpenFile(hwnd,
                L"JSON Lines (*.jsonl)\0*.jsonl\0Все файлы (*.*)\0*.*\0\0",
                L"Выбери Windows-трейс");
            if (windows.empty()) return 0;
            const std::wstring report = PickSaveFile(hwnd,
                L"HTML-отчёт (*.html)\0*.html\0Все файлы (*.*)\0*.*\0\0",
                L"Сохранить отчёт сравнения", L"html");
            if (report.empty()) return 0;
            std::string error;
            if (CreateComparisonReport(hwnd, ramen, windows, report, error)) {
                app->Log(L"Отчёт сравнения открыт в браузере.");
            } else {
                MessageBoxW(hwnd, FromUtf8(error).c_str(), L"Trace — ошибка сравнения", MB_ICONERROR);
            }
            return 0;
        }
        }
        break;
    case WM_CAPTURE_FINISHED:
        app->FinishOnUi();
        if (wParam) app->Log(L"Процесс игры завершился.");
        return 0;
    case WM_CLOSE:
        if (app->recording) app->StopCapture();
        if (app->debugThread.joinable() || app->writer) app->FinishOnUi();
        DestroyWindow(hwnd);
        return 0;
    case WM_DESTROY:
        app->UnhookWindowsEvents();
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcW(hwnd, message, wParam, lParam);
}
} // namespace

int APIENTRY wWinMain(HINSTANCE instance, HINSTANCE, wchar_t*, int showCommand) {
    App app;
    g_app = &app;

    WNDCLASSEXW wc{};
    wc.cbSize = sizeof(wc);
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = instance;
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    wc.hIcon = LoadIconW(nullptr, IDI_APPLICATION);
    wc.hbrBackground = reinterpret_cast<HBRUSH>(COLOR_WINDOW + 1);
    wc.lpszClassName = L"TraceWin32RecorderWindow";
    if (!RegisterClassExW(&wc)) {
        MessageBoxW(nullptr, L"Не удалось зарегистрировать окно Trace.", L"Trace", MB_ICONERROR);
        return 1;
    }

    HWND window = CreateWindowExW(0, wc.lpszClassName, L"Trace — System-NNN Windows Recorder",
        WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX,
        CW_USEDEFAULT, CW_USEDEFAULT, 720, 580,
        nullptr, nullptr, instance, &app);
    if (!window) {
        MessageBoxW(nullptr, L"Не удалось создать окно Trace.", L"Trace", MB_ICONERROR);
        return 1;
    }
    ShowWindow(window, showCommand);
    UpdateWindow(window);

    MSG message{};
    while (GetMessageW(&message, nullptr, 0, 0) > 0) {
        TranslateMessage(&message);
        DispatchMessageW(&message);
    }
    g_app = nullptr;
    return static_cast<int>(message.wParam);
}
