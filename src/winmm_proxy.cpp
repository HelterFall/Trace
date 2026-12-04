#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#define _WIN32_WINNT 0x0601
#include <windows.h>
#include <mmsystem.h>
#ifndef DIRECTDRAW_VERSION
#define DIRECTDRAW_VERSION 0x0700
#endif
#ifndef DIRECTSOUND_VERSION
#define DIRECTSOUND_VERSION 0x0800
#endif
#include <ddraw.h>
#include <dsound.h>
#include <tlhelp32.h>

#include <algorithm>
#include <atomic>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <cwctype>
#include <iterator>
#include <deque>
#include <fstream>
#include <iomanip>
#include <initializer_list>
#include <map>
#include <mutex>
#include <sstream>
#include <string>
#include <thread>
#include <vector>

namespace traceproxy {
using namespace std;

constexpr unsigned long long kMaxTraceBytes = 256ULL * 1024ULL * 1024ULL;
constexpr UINT_PTR kPatchTimer = 0x544;
constexpr int kHotkeyStart = 0xF901;
constexpr int kHotkeyStop = 0xF100;
constexpr UINT kMsgStartSegment = WM_APP + 0x51;
constexpr UINT kMsgStopSegment = WM_APP + 0x52;

HINSTANCE g_module = nullptr;
atomic<bool> g_recording{false};
atomic<bool> g_workerReady{false};
atomic<bool> g_shutdown{false};
atomic<unsigned long long> g_sequence{0};
atomic<unsigned long long> g_dropped{0};
mutex g_fileMutex;
ofstream g_traceFile;
unsigned long long g_fileBytes = 0;
unsigned long long g_segment = 0;
wstring g_outputBase;
wstring g_configPath;
DWORD g_processId = 0;
bool g_autoStart = false;
bool g_hotkeys = true;
bool g_keyboardHookEnabled = false;
bool g_hooksArmed = false;
bool g_captureGdi = true;
bool g_captureFiles = true;
bool g_captureText = true;
bool g_captureAudio = true;
bool g_captureDirectDraw = true;
HHOOK g_keyboardHook = nullptr;
DWORD g_workerThreadId = 0;

struct FileInfo {
    wstring path;
    long long offset = 0;
    bool isSptScript = false;
};
mutex g_handlesMutex;
map<HANDLE, FileInfo> g_fileHandles;

using BitBltFn = BOOL(WINAPI*)(HDC, int, int, int, int, HDC, int, int, DWORD);
using StretchBltFn = BOOL(WINAPI*)(HDC, int, int, int, int, HDC, int, int, int, int, DWORD);
using StretchDIBitsFn = int(WINAPI*)(HDC, int, int, int, int, int, int, int, int,
    const VOID*, const BITMAPINFO*, UINT, DWORD);
using SetDIBitsToDeviceFn = int(WINAPI*)(HDC, int, int, DWORD, DWORD, int, int,
    UINT, UINT, const VOID*, const BITMAPINFO*, UINT);
using FillRectFn = int(WINAPI*)(HDC, const RECT*, HBRUSH);
using PatBltFn = BOOL(WINAPI*)(HDC, int, int, int, int, DWORD);
using TextOutAFn = BOOL(WINAPI*)(HDC, int, int, LPCSTR, int);
using ExtTextOutAFn = BOOL(WINAPI*)(HDC, int, int, UINT, const RECT*, LPCSTR, UINT, const INT*);
using CreateFileAFn = HANDLE(WINAPI*)(LPCSTR, DWORD, DWORD, LPSECURITY_ATTRIBUTES, DWORD, DWORD, HANDLE);
using CreateFileWFn = HANDLE(WINAPI*)(LPCWSTR, DWORD, DWORD, LPSECURITY_ATTRIBUTES, DWORD, DWORD, HANDLE);
using ReadFileFn = BOOL(WINAPI*)(HANDLE, LPVOID, DWORD, LPDWORD, LPOVERLAPPED);
using SetFilePointerFn = DWORD(WINAPI*)(HANDLE, LONG, PLONG, DWORD);
using SetFilePointerExFn = BOOL(WINAPI*)(HANDLE, LARGE_INTEGER, PLARGE_INTEGER, DWORD);
using CloseHandleFn = BOOL(WINAPI*)(HANDLE);
using GetProcAddressFn = FARPROC(WINAPI*)(HMODULE, LPCSTR);
using DirectDrawCreateFn = HRESULT(WINAPI*)(GUID*, LPDIRECTDRAW*, IUnknown*);
using DirectDrawCreateExFn = HRESULT(WINAPI*)(GUID*, LPVOID*, REFIID, IUnknown*);
using DirectSoundCreate8Fn = HRESULT(WINAPI*)(LPCGUID, LPDIRECTSOUND8*, LPUNKNOWN);
using MixerOpenFn = MMRESULT(WINAPI*)(LPHMIXER, UINT, DWORD_PTR, DWORD_PTR, DWORD);
using MixerCloseFn = MMRESULT(WINAPI*)(HMIXER);
using MixerGetNumDevsFn = UINT(WINAPI*)();
using MixerGetDevCapsAFn = MMRESULT(WINAPI*)(UINT_PTR, LPMIXERCAPSA, UINT);
using MixerGetLineInfoAFn = MMRESULT(WINAPI*)(HMIXEROBJ, LPMIXERLINEA, DWORD);
using MixerGetLineControlsAFn = MMRESULT(WINAPI*)(HMIXEROBJ, LPMIXERLINECONTROLSA, DWORD);
using MixerGetControlDetailsAFn = MMRESULT(WINAPI*)(HMIXEROBJ, LPMIXERCONTROLDETAILS, DWORD);
using MixerSetControlDetailsFn = MMRESULT(WINAPI*)(HMIXEROBJ, LPMIXERCONTROLDETAILS, DWORD);

BitBltFn g_realBitBlt = nullptr;
StretchBltFn g_realStretchBlt = nullptr;
StretchDIBitsFn g_realStretchDIBits = nullptr;
SetDIBitsToDeviceFn g_realSetDIBitsToDevice = nullptr;
FillRectFn g_realFillRect = nullptr;
PatBltFn g_realPatBlt = nullptr;
TextOutAFn g_realTextOutA = nullptr;
ExtTextOutAFn g_realExtTextOutA = nullptr;
CreateFileAFn g_realCreateFileA = nullptr;
CreateFileWFn g_realCreateFileW = nullptr;
ReadFileFn g_realReadFile = nullptr;
SetFilePointerFn g_realSetFilePointer = nullptr;
SetFilePointerExFn g_realSetFilePointerEx = nullptr;
CloseHandleFn g_realCloseHandle = nullptr;
GetProcAddressFn g_realGetProcAddress = nullptr;
DirectDrawCreateFn g_realDirectDrawCreate = nullptr;
DirectDrawCreateExFn g_realDirectDrawCreateEx = nullptr;
DirectSoundCreate8Fn g_realDirectSoundCreate8 = nullptr;
MixerOpenFn g_realMixerOpen = nullptr;
MixerCloseFn g_realMixerClose = nullptr;
MixerGetNumDevsFn g_realMixerGetNumDevs = nullptr;
MixerGetDevCapsAFn g_realMixerGetDevCapsA = nullptr;
MixerGetLineInfoAFn g_realMixerGetLineInfoA = nullptr;
MixerGetLineControlsAFn g_realMixerGetLineControlsA = nullptr;
MixerGetControlDetailsAFn g_realMixerGetControlDetailsA = nullptr;
MixerSetControlDetailsFn g_realMixerSetControlDetails = nullptr;

string JsonQuote(const string& value) {
    ostringstream out;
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
            if (c < 0x20) out << "\\u" << hex << setw(4) << setfill('0') << (unsigned int)c << dec;
            else out << static_cast<char>(c);
        }
    }
    out << '"';
    return out.str();
}

string WideToUtf8(const wstring& value) {
    if (value.empty()) return {};
    int count = WideCharToMultiByte(CP_UTF8, 0, value.data(), static_cast<int>(value.size()),
        nullptr, 0, nullptr, nullptr);
    if (count <= 0) return {};
    string result(static_cast<size_t>(count), '\0');
    WideCharToMultiByte(CP_UTF8, 0, value.data(), static_cast<int>(value.size()),
        result.data(), count, nullptr, nullptr);
    return result;
}

string AnsiToUtf8(const char* value, int length = -1, UINT codePage = CP_ACP) {
    if (!value || length == 0) return {};
    const int wideCount = MultiByteToWideChar(codePage, 0, value, length, nullptr, 0);
    if (wideCount <= 0) return {};
    wstring wide(static_cast<size_t>(wideCount), L'\0');
    MultiByteToWideChar(codePage, 0, value, length, wide.data(), wideCount);
    return WideToUtf8(wide);
}

string ShiftJisToUtf8(const char* value, int length) {
    if (!value || length <= 0) return {};
    return AnsiToUtf8(value, length, 932);
}

string U64(unsigned long long value) { return to_string(value); }

string Hex(unsigned long long value) {
    ostringstream out;
    out << "0x" << hex << uppercase << value;
    return out.str();
}

string HexColor(COLORREF color) {
    ostringstream out;
    out << "#"
        << uppercase << hex << setw(2) << setfill('0') << (unsigned int)GetRValue(color)
        << setw(2) << setfill('0') << (unsigned int)GetGValue(color)
        << setw(2) << setfill('0') << (unsigned int)GetBValue(color);
    return out.str();
}

string TimestampUtc() {
    SYSTEMTIME time{};
    GetSystemTime(&time);
    char buffer[40]{};
    sprintf_s(buffer, "%04u-%02u-%02uT%02u:%02u:%02u.%03uZ",
        time.wYear, time.wMonth, time.wDay, time.wHour, time.wMinute,
        time.wSecond, time.wMilliseconds);
    return buffer;
}

wstring ExeDirectory() {
    wchar_t path[32768]{};
    DWORD length = GetModuleFileNameW(nullptr, path, static_cast<DWORD>(size(path)));
    if (!length || length >= size(path)) return L".";
    wstring result(path, length);
    size_t slash = result.find_last_of(L"\\/");
    return slash == wstring::npos ? L"." : result.substr(0, slash);
}

wstring ModuleDirectory(HMODULE module) {
    wchar_t path[32768]{};
    DWORD length = GetModuleFileNameW(module, path, static_cast<DWORD>(size(path)));
    if (!length || length >= size(path)) return ExeDirectory();
    wstring result(path, length);
    size_t slash = result.find_last_of(L"\\/");
    return slash == wstring::npos ? ExeDirectory() : result.substr(0, slash);
}

wstring JoinPath(const wstring& directory, const wstring& leaf) {
    if (leaf.size() >= 2 && leaf[1] == L':') return leaf;
    if (leaf.size() >= 2 && leaf[0] == L'\\' && leaf[1] == L'\\') return leaf;
    return directory + L"\\" + leaf;
}

wstring MakeUniquePath(const wstring& base, unsigned long long serial) {
    if (GetFileAttributesW(base.c_str()) == INVALID_FILE_ATTRIBUTES) return base;
    size_t slash = base.find_last_of(L"\\/");
    size_t dot = base.find_last_of(L'.');
    if (dot == wstring::npos || (slash != wstring::npos && dot < slash)) dot = base.size();
    wstring stem = base.substr(0, dot);
    wstring ext = base.substr(dot);
    for (unsigned int n = 1; n < 10000; ++n) {
        wchar_t suffix[24]{};
        swprintf_s(suffix, L"-%04u", n);
        wstring candidate = stem + suffix + ext;
        if (GetFileAttributesW(candidate.c_str()) == INVALID_FILE_ATTRIBUTES) return candidate;
    }
    wchar_t suffix[32]{};
    swprintf_s(suffix, L"-%llu", serial);
    return stem + suffix + ext;
}

void WriteRecordLocked(const string& event, const string& data) {
    if (!g_traceFile.is_open()) return;
    const unsigned long long sequence = ++g_sequence;
    const string line = "{\"timestampUtc\":" + JsonQuote(TimestampUtc()) +
        ",\"sequence\":" + U64(sequence) +
        ",\"thread\":\"TraceWinmmProxy\",\"event\":" + JsonQuote(event) +
        ",\"data\":" + (data.empty() ? "{}" : data) + "}\n";
    if (g_fileBytes + line.size() > kMaxTraceBytes) {
        if (g_fileBytes < kMaxTraceBytes) {
            const string cap = "{\"timestampUtc\":" + JsonQuote(TimestampUtc()) +
                ",\"sequence\":" + U64(++g_sequence) +
                ",\"thread\":\"TraceWinmmProxy\",\"event\":\"trace_size_limit_reached\","
                "\"data\":{\"maxBytes\":" + U64(kMaxTraceBytes) + "}}\n";
            g_traceFile << cap;
            g_fileBytes += cap.size();
            g_traceFile.flush();
        }
        g_recording.store(false);
        return;
    }
    g_traceFile << line;
    g_fileBytes += line.size();
    if ((sequence & 0x7fULL) == 0) g_traceFile.flush();
}

void Emit(const string& event, const string& data = "{}") {
    if (!g_recording.load()) return;
    lock_guard<mutex> guard(g_fileMutex);
    if (g_recording.load()) WriteRecordLocked(event, data);
}

void StartSegment(const char* reason) {
    lock_guard<mutex> guard(g_fileMutex);
    if (g_recording.load()) return;
    ++g_segment;
    wstring path = MakeUniquePath(g_outputBase, g_segment);
    g_traceFile.open(path, ios::binary | ios::out | ios::trunc);
    if (!g_traceFile.is_open()) return;
    g_fileBytes = 0;
    g_sequence = 0;
    g_dropped = 0;
    g_recording.store(true);
    WriteRecordLocked("trace_recording_started",
        "{\"source\":" + JsonQuote(reason ? reason : "proxy") +
        ",\"format\":\"ramen-jsonl-compatible-envelope\"}");
    WriteRecordLocked("trace_metadata",
        "{\"tool\":\"Trace\",\"component\":\"winmm_proxy\",\"version\":\"0.2.0\","
        "\"processId\":" + U64(g_processId) +
        ",\"architecture\":" + JsonQuote(sizeof(void*) == 4 ? "x86" : "x64") +
        ",\"capture\":{\"gdi\":" + string(g_captureGdi ? "true" : "false") +
        ",\"files\":" + (g_captureFiles ? "true" : "false") +
        ",\"text\":" + (g_captureText ? "true" : "false") +
        ",\"audio\":" + (g_captureAudio ? "true" : "false") +
        ",\"directDraw\":" + (g_captureDirectDraw ? "true" : "false") + "},"
        "\"outputPath\":" + JsonQuote(WideToUtf8(path)) + "}");
}

void StopSegment(const char* reason) {
    lock_guard<mutex> guard(g_fileMutex);
    if (!g_recording.load()) return;
    WriteRecordLocked("trace_recording_stopped",
        "{\"source\":" + JsonQuote(reason ? reason : "proxy") +
        ",\"droppedRecords\":" + U64(g_dropped.load()) + "}");
    g_recording.store(false);
    g_traceFile.flush();
    g_traceFile.close();
}

void ReadConfig() {
    g_processId = GetCurrentProcessId();
    g_configPath = JoinPath(ExeDirectory(), L"trace-proxy.ini");
    wchar_t out[2048] = L"trace-native.jsonl";
    GetPrivateProfileStringW(L"Trace", L"OutputFile", L"trace-native.jsonl",
        out, static_cast<DWORD>(size(out)), g_configPath.c_str());
    g_outputBase = JoinPath(ExeDirectory(), out);
    g_autoStart = GetPrivateProfileIntW(L"Trace", L"AutoStart", 0, g_configPath.c_str()) != 0;
    g_hotkeys = GetPrivateProfileIntW(L"Trace", L"Hotkeys", 1, g_configPath.c_str()) != 0;
    g_keyboardHookEnabled = GetPrivateProfileIntW(L"Trace", L"KeyboardHook", 0, g_configPath.c_str()) != 0;
    g_captureGdi = GetPrivateProfileIntW(L"Trace", L"CaptureGdi", 1, g_configPath.c_str()) != 0;
    g_captureFiles = GetPrivateProfileIntW(L"Trace", L"CaptureFiles", 1, g_configPath.c_str()) != 0;
    g_captureText = GetPrivateProfileIntW(L"Trace", L"CaptureText", 1, g_configPath.c_str()) != 0;
    g_captureAudio = GetPrivateProfileIntW(L"Trace", L"CaptureAudio", 1, g_configPath.c_str()) != 0;
    g_captureDirectDraw = GetPrivateProfileIntW(L"Trace", L"CaptureDirectDraw", 1, g_configPath.c_str()) != 0;
}

bool IsSptScript(const wstring& path) {
    wstring lower = path;
    transform(lower.begin(), lower.end(), lower.begin(), towlower);
    const size_t slash = lower.find_last_of(L"\\/");
    const wstring base = slash == wstring::npos ? lower : lower.substr(slash + 1);
    const size_t dot = base.find_last_of(L'.');
    return dot != wstring::npos && base.substr(dot) == L".spt";
}

bool IsRelevantFile(const wstring& path) {
    wstring lower = path;
    transform(lower.begin(), lower.end(), lower.begin(), towlower);
    size_t slash = lower.find_last_of(L"\\/");
    wstring base = slash == wstring::npos ? lower : lower.substr(slash + 1);
    size_t dot = base.find_last_of(L'.');
    wstring ext = dot == wstring::npos ? L"" : base.substr(dot);
    if (ext == L".spt" || ext == L".gpk" || ext == L".gtb" ||
        ext == L".vpk" || ext == L".vtb") return true;
    return base.rfind(L"bg", 0) == 0 || base.rfind(L"ta", 0) == 0 ||
        base.rfind(L"ev", 0) == 0;
}

string BrushColor(HBRUSH brush) {
    LOGBRUSH info{};
    if (brush && GetObjectW(brush, sizeof(info), &info) == sizeof(info) && info.lbStyle == BS_SOLID)
        return JsonQuote(HexColor(info.lbColor));
    return "null";
}

string CurrentBrushColor(HDC dc) {
    return BrushColor(reinterpret_cast<HBRUSH>(GetCurrentObject(dc, OBJ_BRUSH)));
}

string RectJson(const RECT* rect) {
    if (!rect) return "null";
    return "{\"left\":" + to_string(rect->left) +
        ",\"top\":" + to_string(rect->top) +
        ",\"right\":" + to_string(rect->right) +
        ",\"bottom\":" + to_string(rect->bottom) + "}";
}

string DcJson(HDC dc) {
    HWND window = WindowFromDC(dc);
    if (!window) return "{\"dcType\":" + U64(GetObjectType(dc)) + ",\"window\":null}";
    wchar_t title[512]{}, cls[256]{};
    GetWindowTextW(window, title, static_cast<int>(size(title)));
    GetClassNameW(window, cls, static_cast<int>(size(cls)));
    RECT rect{};
    const bool hasRect = GetWindowRect(window, &rect) != FALSE;
    return "{\"dcType\":" + U64(GetObjectType(dc)) +
        ",\"window\":" + JsonQuote(Hex(reinterpret_cast<uintptr_t>(window))) +
        ",\"title\":" + JsonQuote(WideToUtf8(title)) +
        ",\"className\":" + JsonQuote(WideToUtf8(cls)) +
        ",\"windowRect\":" + (hasRect ? RectJson(&rect) : "null") + "}";
}

template <typename T>
T ResolveProc(const wchar_t* moduleName, const char* procName) {
    HMODULE module = GetModuleHandleW(moduleName);
    if (!module) module = LoadLibraryW(moduleName);
    return module ? reinterpret_cast<T>(GetProcAddress(module, procName)) : nullptr;
}

HMODULE LoadSystemDll(const wchar_t* fileName) {
    wchar_t directory[MAX_PATH]{};
    UINT length = GetSystemDirectoryW(directory, static_cast<UINT>(size(directory)));
    if (!length || length >= size(directory)) return nullptr;
    wstring path(directory, length);
    path += L"\\";
    path += fileName;
    return LoadLibraryW(path.c_str());
}

HMODULE g_realWinmm = nullptr;
HMODULE g_realDdraw = nullptr;
HMODULE g_realDsound = nullptr;

HMODULE GetSystemWinmmModule() {
    static HMODULE systemModule = LoadSystemDll(L"winmm.dll");
    g_realWinmm = systemModule;
    return systemModule;
}

template <typename T>
T RealWinmm(const char* name) {
    HMODULE module = GetSystemWinmmModule();
    return module ? reinterpret_cast<T>(GetProcAddress(module, name)) : nullptr;
}

#if !defined(_WIN64)
#include "winmm_forwarders.inc"
#endif

template <typename T>
T RealDdraw(const char* name) {
    if (!g_realDdraw) g_realDdraw = LoadSystemDll(L"ddraw.dll");
    return g_realDdraw ? reinterpret_cast<T>(GetProcAddress(g_realDdraw, name)) : nullptr;
}

HMODULE GetSystemDsoundModule() {
    if (!g_realDsound) g_realDsound = LoadSystemDll(L"dsound.dll");
    return g_realDsound;
}

template <typename T>
T RealDsoundOrdinal(WORD ordinal) {
    HMODULE module = GetSystemDsoundModule();
    return module ? reinterpret_cast<T>(GetProcAddress(module, MAKEINTRESOURCEA(ordinal))) : nullptr;
}

using PlaySoundAFn = BOOL(WINAPI*)(LPCSTR, HMODULE, DWORD);
using PlaySoundWFn = BOOL(WINAPI*)(LPCWSTR, HMODULE, DWORD);
using SndPlaySoundAFn = BOOL(WINAPI*)(LPCSTR, UINT);
using MciSendStringAFn = MCIERROR(WINAPI*)(LPCSTR, LPSTR, UINT, HWND);
using MciSendStringWFn = MCIERROR(WINAPI*)(LPCWSTR, LPWSTR, UINT, HWND);
using WaveOutOpenFn = MMRESULT(WINAPI*)(LPHWAVEOUT, UINT, LPCWAVEFORMATEX, DWORD_PTR, DWORD_PTR, DWORD);
using WaveOutCloseFn = MMRESULT(WINAPI*)(HWAVEOUT);
using WaveOutPrepareFn = MMRESULT(WINAPI*)(HWAVEOUT, LPWAVEHDR, UINT);
using WaveOutWriteFn = MMRESULT(WINAPI*)(HWAVEOUT, LPWAVEHDR, UINT);
using WaveOutSimpleFn = MMRESULT(WINAPI*)(HWAVEOUT);
using WaveOutGetPositionFn = MMRESULT(WINAPI*)(HWAVEOUT, LPMMTIME, UINT);
using WaveOutGetDevCapsAFn = MMRESULT(WINAPI*)(UINT_PTR, LPWAVEOUTCAPSA, UINT);
using WaveOutGetDevCapsWFn = MMRESULT(WINAPI*)(UINT_PTR, LPWAVEOUTCAPSW, UINT);
using WaveOutGetErrorTextAFn = MMRESULT(WINAPI*)(MMRESULT, LPSTR, UINT);
using WaveOutGetErrorTextWFn = MMRESULT(WINAPI*)(MMRESULT, LPWSTR, UINT);
using WaveOutGetDWORDFn = MMRESULT(WINAPI*)(HWAVEOUT, LPDWORD);
using WaveOutSetDWORDFn = MMRESULT(WINAPI*)(HWAVEOUT, DWORD);

BOOL WINAPI HookPlaySoundA(LPCSTR name, HMODULE module, DWORD flags);
MCIERROR WINAPI HookMciSendStringA(LPCSTR command, LPSTR result, UINT resultLength, HWND callback);
MMRESULT WINAPI HookWaveOutOpen(LPHWAVEOUT out, UINT device, LPCWAVEFORMATEX format,
    DWORD_PTR callback, DWORD_PTR instance, DWORD flags);
MMRESULT WINAPI HookWaveOutClose(HWAVEOUT out);
MMRESULT WINAPI HookWaveOutPrepareHeader(HWAVEOUT out, LPWAVEHDR header, UINT size);
MMRESULT WINAPI HookWaveOutUnprepareHeader(HWAVEOUT out, LPWAVEHDR header, UINT size);
MMRESULT WINAPI HookWaveOutWrite(HWAVEOUT out, LPWAVEHDR header, UINT size);
MMRESULT WINAPI HookWaveOutPause(HWAVEOUT out);
MMRESULT WINAPI HookWaveOutRestart(HWAVEOUT out);
MMRESULT WINAPI HookWaveOutReset(HWAVEOUT out);
MMRESULT WINAPI HookWaveOutBreakLoop(HWAVEOUT out);
MMRESULT WINAPI HookWaveOutGetPosition(HWAVEOUT out, LPMMTIME time, UINT size);
MMRESULT WINAPI HookWaveOutGetDevCapsA(UINT_PTR device, LPWAVEOUTCAPSA caps, UINT size);
MMRESULT WINAPI HookWaveOutGetDevCapsW(UINT_PTR device, LPWAVEOUTCAPSW caps, UINT size);
MMRESULT WINAPI HookWaveOutGetErrorTextA(MMRESULT error, LPSTR text, UINT size);
MMRESULT WINAPI HookWaveOutGetErrorTextW(MMRESULT error, LPWSTR text, UINT size);
MMRESULT WINAPI HookWaveOutGetPitch(HWAVEOUT out, LPDWORD pitch);
MMRESULT WINAPI HookWaveOutSetPitch(HWAVEOUT out, DWORD pitch);
MMRESULT WINAPI HookWaveOutGetPlaybackRate(HWAVEOUT out, LPDWORD rate);
MMRESULT WINAPI HookWaveOutSetPlaybackRate(HWAVEOUT out, DWORD rate);
BOOL WINAPI HookBitBlt(HDC,int,int,int,int,HDC,int,int,DWORD);
BOOL WINAPI HookStretchBlt(HDC,int,int,int,int,HDC,int,int,int,int,DWORD);
int WINAPI HookStretchDIBits(HDC,int,int,int,int,int,int,int,int,const VOID*,const BITMAPINFO*,UINT,DWORD);
int WINAPI HookSetDIBitsToDevice(HDC,int,int,DWORD,DWORD,int,int,UINT,UINT,const VOID*,const BITMAPINFO*,UINT);
int WINAPI HookFillRect(HDC,const RECT*,HBRUSH);
BOOL WINAPI HookPatBlt(HDC,int,int,int,int,DWORD);
BOOL WINAPI HookTextOutA(HDC,int,int,LPCSTR,int);
BOOL WINAPI HookExtTextOutA(HDC,int,int,UINT,const RECT*,LPCSTR,UINT,const INT*);
HANDLE WINAPI HookCreateFileA(LPCSTR,DWORD,DWORD,LPSECURITY_ATTRIBUTES,DWORD,DWORD,HANDLE);
HANDLE WINAPI HookCreateFileW(LPCWSTR,DWORD,DWORD,LPSECURITY_ATTRIBUTES,DWORD,DWORD,HANDLE);
BOOL WINAPI HookReadFile(HANDLE,LPVOID,DWORD,LPDWORD,LPOVERLAPPED);
DWORD WINAPI HookSetFilePointer(HANDLE,LONG,PLONG,DWORD);
BOOL WINAPI HookSetFilePointerEx(HANDLE,LARGE_INTEGER,PLARGE_INTEGER,DWORD);
BOOL WINAPI HookCloseHandle(HANDLE);
FARPROC WINAPI HookGetProcAddress(HMODULE,LPCSTR);
HRESULT WINAPI HookDirectDrawCreate(GUID*,LPDIRECTDRAW*,IUnknown*);
HRESULT WINAPI HookDirectDrawCreateEx(GUID*,LPVOID*,REFIID,IUnknown*);
HRESULT WINAPI HookDirectSoundCreate8(LPCGUID,LPDIRECTSOUND8*,LPUNKNOWN);
MMRESULT WINAPI HookMixerOpen(LPHMIXER,UINT,DWORD_PTR,DWORD_PTR,DWORD);
MMRESULT WINAPI HookMixerClose(HMIXER);
UINT WINAPI HookMixerGetNumDevs();
MMRESULT WINAPI HookMixerGetDevCapsA(UINT_PTR,LPMIXERCAPSA,UINT);
MMRESULT WINAPI HookMixerGetLineInfoA(HMIXEROBJ,LPMIXERLINEA,DWORD);
MMRESULT WINAPI HookMixerGetLineControlsA(HMIXEROBJ,LPMIXERLINECONTROLSA,DWORD);
MMRESULT WINAPI HookMixerGetControlDetailsA(HMIXEROBJ,LPMIXERCONTROLDETAILS,DWORD);
MMRESULT WINAPI HookMixerSetControlDetails(HMIXEROBJ,LPMIXERCONTROLDETAILS,DWORD);

void* HookByName(const char* name) {
    if (!name) return nullptr;
    if (strcmp(name, "BitBlt") == 0) return reinterpret_cast<void*>(HookBitBlt);
    if (strcmp(name, "StretchBlt") == 0) return reinterpret_cast<void*>(HookStretchBlt);
    if (strcmp(name, "StretchDIBits") == 0) return reinterpret_cast<void*>(HookStretchDIBits);
    if (strcmp(name, "SetDIBitsToDevice") == 0) return reinterpret_cast<void*>(HookSetDIBitsToDevice);
    if (strcmp(name, "FillRect") == 0) return reinterpret_cast<void*>(HookFillRect);
    if (strcmp(name, "PatBlt") == 0) return reinterpret_cast<void*>(HookPatBlt);
    if (strcmp(name, "TextOutA") == 0) return reinterpret_cast<void*>(HookTextOutA);
    if (strcmp(name, "ExtTextOutA") == 0) return reinterpret_cast<void*>(HookExtTextOutA);
    if (strcmp(name, "CreateFileA") == 0) return reinterpret_cast<void*>(HookCreateFileA);
    if (strcmp(name, "CreateFileW") == 0) return reinterpret_cast<void*>(HookCreateFileW);
    if (strcmp(name, "ReadFile") == 0) return reinterpret_cast<void*>(HookReadFile);
    if (strcmp(name, "SetFilePointer") == 0) return reinterpret_cast<void*>(HookSetFilePointer);
    if (strcmp(name, "SetFilePointerEx") == 0) return reinterpret_cast<void*>(HookSetFilePointerEx);
    if (strcmp(name, "CloseHandle") == 0) return reinterpret_cast<void*>(HookCloseHandle);
    if (strcmp(name, "GetProcAddress") == 0) return reinterpret_cast<void*>(HookGetProcAddress);
    if (strcmp(name, "DirectDrawCreate") == 0) return reinterpret_cast<void*>(HookDirectDrawCreate);
    if (strcmp(name, "DirectDrawCreateEx") == 0) return reinterpret_cast<void*>(HookDirectDrawCreateEx);
    if (strcmp(name, "DirectSoundCreate8") == 0) return reinterpret_cast<void*>(HookDirectSoundCreate8);
    if (strcmp(name, "mixerOpen") == 0) return reinterpret_cast<void*>(HookMixerOpen);
    if (strcmp(name, "mixerClose") == 0) return reinterpret_cast<void*>(HookMixerClose);
    if (strcmp(name, "mixerGetNumDevs") == 0) return reinterpret_cast<void*>(HookMixerGetNumDevs);
    if (strcmp(name, "mixerGetDevCapsA") == 0) return reinterpret_cast<void*>(HookMixerGetDevCapsA);
    if (strcmp(name, "mixerGetLineInfoA") == 0) return reinterpret_cast<void*>(HookMixerGetLineInfoA);
    if (strcmp(name, "mixerGetLineControlsA") == 0) return reinterpret_cast<void*>(HookMixerGetLineControlsA);
    if (strcmp(name, "mixerGetControlDetailsA") == 0) return reinterpret_cast<void*>(HookMixerGetControlDetailsA);
    if (strcmp(name, "mixerSetControlDetails") == 0) return reinterpret_cast<void*>(HookMixerSetControlDetails);
    if (strcmp(name, "PlaySoundA") == 0) return reinterpret_cast<void*>(HookPlaySoundA);
    if (strcmp(name, "mciSendStringA") == 0) return reinterpret_cast<void*>(HookMciSendStringA);
    if (strcmp(name, "waveOutOpen") == 0) return reinterpret_cast<void*>(HookWaveOutOpen);
    if (strcmp(name, "waveOutClose") == 0) return reinterpret_cast<void*>(HookWaveOutClose);
    if (strcmp(name, "waveOutPrepareHeader") == 0) return reinterpret_cast<void*>(HookWaveOutPrepareHeader);
    if (strcmp(name, "waveOutUnprepareHeader") == 0) return reinterpret_cast<void*>(HookWaveOutUnprepareHeader);
    if (strcmp(name, "waveOutWrite") == 0) return reinterpret_cast<void*>(HookWaveOutWrite);
    if (strcmp(name, "waveOutPause") == 0) return reinterpret_cast<void*>(HookWaveOutPause);
    if (strcmp(name, "waveOutRestart") == 0) return reinterpret_cast<void*>(HookWaveOutRestart);
    if (strcmp(name, "waveOutReset") == 0) return reinterpret_cast<void*>(HookWaveOutReset);
    if (strcmp(name, "waveOutBreakLoop") == 0) return reinterpret_cast<void*>(HookWaveOutBreakLoop);
    if (strcmp(name, "waveOutGetPosition") == 0) return reinterpret_cast<void*>(HookWaveOutGetPosition);
    if (strcmp(name, "waveOutGetDevCapsA") == 0) return reinterpret_cast<void*>(HookWaveOutGetDevCapsA);
    if (strcmp(name, "waveOutGetDevCapsW") == 0) return reinterpret_cast<void*>(HookWaveOutGetDevCapsW);
    if (strcmp(name, "waveOutGetErrorTextA") == 0) return reinterpret_cast<void*>(HookWaveOutGetErrorTextA);
    if (strcmp(name, "waveOutGetErrorTextW") == 0) return reinterpret_cast<void*>(HookWaveOutGetErrorTextW);
    if (strcmp(name, "waveOutGetPitch") == 0) return reinterpret_cast<void*>(HookWaveOutGetPitch);
    if (strcmp(name, "waveOutSetPitch") == 0) return reinterpret_cast<void*>(HookWaveOutSetPitch);
    if (strcmp(name, "waveOutGetPlaybackRate") == 0) return reinterpret_cast<void*>(HookWaveOutGetPlaybackRate);
    if (strcmp(name, "waveOutSetPlaybackRate") == 0) return reinterpret_cast<void*>(HookWaveOutSetPlaybackRate);
    return nullptr;
}

void** OriginalSlotByName(const char* name) {
    if (!name) return nullptr;
    if (strcmp(name, "BitBlt") == 0) return reinterpret_cast<void**>(&g_realBitBlt);
    if (strcmp(name, "StretchBlt") == 0) return reinterpret_cast<void**>(&g_realStretchBlt);
    if (strcmp(name, "StretchDIBits") == 0) return reinterpret_cast<void**>(&g_realStretchDIBits);
    if (strcmp(name, "SetDIBitsToDevice") == 0) return reinterpret_cast<void**>(&g_realSetDIBitsToDevice);
    if (strcmp(name, "FillRect") == 0) return reinterpret_cast<void**>(&g_realFillRect);
    if (strcmp(name, "PatBlt") == 0) return reinterpret_cast<void**>(&g_realPatBlt);
    if (strcmp(name, "TextOutA") == 0) return reinterpret_cast<void**>(&g_realTextOutA);
    if (strcmp(name, "ExtTextOutA") == 0) return reinterpret_cast<void**>(&g_realExtTextOutA);
    if (strcmp(name, "CreateFileA") == 0) return reinterpret_cast<void**>(&g_realCreateFileA);
    if (strcmp(name, "CreateFileW") == 0) return reinterpret_cast<void**>(&g_realCreateFileW);
    if (strcmp(name, "ReadFile") == 0) return reinterpret_cast<void**>(&g_realReadFile);
    if (strcmp(name, "SetFilePointer") == 0) return reinterpret_cast<void**>(&g_realSetFilePointer);
    if (strcmp(name, "SetFilePointerEx") == 0) return reinterpret_cast<void**>(&g_realSetFilePointerEx);
    if (strcmp(name, "CloseHandle") == 0) return reinterpret_cast<void**>(&g_realCloseHandle);
    if (strcmp(name, "GetProcAddress") == 0) return reinterpret_cast<void**>(&g_realGetProcAddress);
    if (strcmp(name, "DirectDrawCreate") == 0) return reinterpret_cast<void**>(&g_realDirectDrawCreate);
    if (strcmp(name, "DirectDrawCreateEx") == 0) return reinterpret_cast<void**>(&g_realDirectDrawCreateEx);
    if (strcmp(name, "DirectSoundCreate8") == 0) return reinterpret_cast<void**>(&g_realDirectSoundCreate8);
    if (strcmp(name, "mixerOpen") == 0) return reinterpret_cast<void**>(&g_realMixerOpen);
    if (strcmp(name, "mixerClose") == 0) return reinterpret_cast<void**>(&g_realMixerClose);
    if (strcmp(name, "mixerGetNumDevs") == 0) return reinterpret_cast<void**>(&g_realMixerGetNumDevs);
    if (strcmp(name, "mixerGetDevCapsA") == 0) return reinterpret_cast<void**>(&g_realMixerGetDevCapsA);
    if (strcmp(name, "mixerGetLineInfoA") == 0) return reinterpret_cast<void**>(&g_realMixerGetLineInfoA);
    if (strcmp(name, "mixerGetLineControlsA") == 0) return reinterpret_cast<void**>(&g_realMixerGetLineControlsA);
    if (strcmp(name, "mixerGetControlDetailsA") == 0) return reinterpret_cast<void**>(&g_realMixerGetControlDetailsA);
    if (strcmp(name, "mixerSetControlDetails") == 0) return reinterpret_cast<void**>(&g_realMixerSetControlDetails);
    return nullptr;
}

void* HookByOrdinal(const char* moduleName, DWORD ordinal) {
    if (moduleName && _stricmp(moduleName, "dsound.dll") == 0 && ordinal == 11)
        return reinterpret_cast<void*>(HookDirectSoundCreate8);
    return nullptr;
}

void** OriginalSlotByOrdinal(const char* moduleName, DWORD ordinal) {
    if (moduleName && _stricmp(moduleName, "dsound.dll") == 0 && ordinal == 11)
        return reinterpret_cast<void**>(&g_realDirectSoundCreate8);
    return nullptr;
}

void PatchThunkWithReplacement(IMAGE_THUNK_DATA* thunk, void* replacement,
    void** original, bool enabled) {
    if (!thunk || !replacement || !enabled) return;
    void* current = reinterpret_cast<void*>(static_cast<uintptr_t>(thunk->u1.Function));
    if (current == replacement) return;
    if (original && *original == nullptr) {
        InterlockedCompareExchangePointer(reinterpret_cast<PVOID volatile*>(original), current, nullptr);
    }
    DWORD oldProtect = 0;
    if (!VirtualProtect(&thunk->u1.Function, sizeof(thunk->u1.Function),
        PAGE_EXECUTE_READWRITE, &oldProtect)) return;
    InterlockedExchangePointer(reinterpret_cast<PVOID volatile*>(&thunk->u1.Function), replacement);
    DWORD ignored = 0;
    VirtualProtect(&thunk->u1.Function, sizeof(thunk->u1.Function), oldProtect, &ignored);
}

void PatchThunk(IMAGE_THUNK_DATA* thunk, const char* functionName) {
    void* replacement = HookByName(functionName);
    if (!replacement) return;
    const bool enabled =
        (g_captureGdi || !(strcmp(functionName,"BitBlt")==0 || strcmp(functionName,"StretchBlt")==0 ||
            strcmp(functionName,"StretchDIBits")==0 || strcmp(functionName,"SetDIBitsToDevice")==0 ||
            strcmp(functionName,"FillRect")==0 || strcmp(functionName,"PatBlt")==0)) &&
        (g_captureText || !(strcmp(functionName,"TextOutA")==0 || strcmp(functionName,"ExtTextOutA")==0)) &&
        (g_captureFiles || !(strcmp(functionName,"CreateFileA")==0 || strcmp(functionName,"ReadFile")==0 ||
            strcmp(functionName,"SetFilePointer")==0 || strcmp(functionName,"CreateFileW")==0 ||
            strcmp(functionName,"SetFilePointerEx")==0)) &&
        (g_captureAudio || !(strncmp(functionName,"waveOut",7)==0 || strncmp(functionName,"mixer",5)==0 ||
            strcmp(functionName,"PlaySoundA")==0 || strcmp(functionName,"mciSendStringA")==0 ||
            strcmp(functionName,"DirectSoundCreate8")==0)) &&
        (g_captureDirectDraw || !(strcmp(functionName,"DirectDrawCreate")==0 ||
            strcmp(functionName,"DirectDrawCreateEx")==0));
    PatchThunkWithReplacement(thunk, replacement, OriginalSlotByName(functionName), enabled);
}

void PatchOrdinalThunk(IMAGE_THUNK_DATA* thunk, const char* moduleName, DWORD ordinal) {
    void* replacement = HookByOrdinal(moduleName, ordinal);
    PatchThunkWithReplacement(thunk, replacement, OriginalSlotByOrdinal(moduleName, ordinal), g_captureAudio);
}

void PatchModule(HMODULE module) {
    if (!module || module == g_module) return;
    auto* base = reinterpret_cast<unsigned char*>(module);
    auto* dos = reinterpret_cast<IMAGE_DOS_HEADER*>(base);
    if (dos->e_magic != IMAGE_DOS_SIGNATURE) return;
    auto* nt = reinterpret_cast<IMAGE_NT_HEADERS*>(base + dos->e_lfanew);
    if (nt->Signature != IMAGE_NT_SIGNATURE) return;
    const auto& directory = nt->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_IMPORT];
    if (!directory.VirtualAddress || !directory.Size) return;
    auto* descriptor = reinterpret_cast<IMAGE_IMPORT_DESCRIPTOR*>(base + directory.VirtualAddress);
    for (; descriptor->Name; ++descriptor) {
        if (!descriptor->OriginalFirstThunk || !descriptor->FirstThunk) continue;
        const char* importedModule = reinterpret_cast<const char*>(base + descriptor->Name);
        auto* names = reinterpret_cast<IMAGE_THUNK_DATA*>(base + descriptor->OriginalFirstThunk);
        auto* iat = reinterpret_cast<IMAGE_THUNK_DATA*>(base + descriptor->FirstThunk);
        for (; names->u1.AddressOfData; ++names, ++iat) {
            if (IMAGE_SNAP_BY_ORDINAL(names->u1.Ordinal)) {
                PatchOrdinalThunk(iat, importedModule, IMAGE_ORDINAL(names->u1.Ordinal));
                continue;
            }
            auto* import = reinterpret_cast<IMAGE_IMPORT_BY_NAME*>(base + names->u1.AddressOfData);
            PatchThunk(iat, reinterpret_cast<const char*>(import->Name));
        }
    }
}

void PatchAllModules() {
    HANDLE snapshot = CreateToolhelp32Snapshot(TH32CS_SNAPMODULE | TH32CS_SNAPMODULE32, GetCurrentProcessId());
    if (snapshot == INVALID_HANDLE_VALUE) return;
    MODULEENTRY32W entry{};
    entry.dwSize = sizeof(entry);
    if (Module32FirstW(snapshot, &entry)) {
        do { PatchModule(entry.hModule); } while (Module32NextW(snapshot, &entry));
    }
    CloseHandle(snapshot);
}

void ArmHooks() {
    if (g_hooksArmed) return;

    // Do not rewrite the game's import tables during its loader/startup phase.
    // For manual capture, this is called on the first F9 after the user has
    // confirmed that the application has reached its normal UI.
    PatchAllModules();
    g_hooksArmed = true;
    if (!SetTimer(nullptr, kPatchTimer, 500, nullptr)) {
        Emit("proxy_patch_timer_unavailable",
            "{\"error\":" + U64(GetLastError()) + "}");
    }
}

#include "legacy_api_hooks.inc"

BOOL WINAPI HookBitBlt(HDC dst, int x, int y, int width, int height,
    HDC src, int sx, int sy, DWORD rop) {
    auto fn = g_realBitBlt ? g_realBitBlt : ResolveProc<BitBltFn>(L"gdi32.dll", "BitBlt");
    BOOL result = fn ? fn(dst,x,y,width,height,src,sx,sy,rop) : FALSE;
    if (g_captureGdi) Emit("gdi_bitblt",
        "{\"destination\":" + DcJson(dst) + ",\"x\":" + to_string(x) + ",\"y\":" + to_string(y) +
        ",\"width\":" + to_string(width) + ",\"height\":" + to_string(height) +
        ",\"sourceX\":" + to_string(sx) + ",\"sourceY\":" + to_string(sy) +
        ",\"rop\":" + JsonQuote(Hex(rop)) + ",\"success\":" + (result?"true":"false") + "}");
    return result;
}

BOOL WINAPI HookStretchBlt(HDC dst,int x,int y,int width,int height,HDC src,
    int sx,int sy,int sw,int sh,DWORD rop) {
    auto fn = g_realStretchBlt ? g_realStretchBlt : ResolveProc<StretchBltFn>(L"gdi32.dll","StretchBlt");
    BOOL result = fn ? fn(dst,x,y,width,height,src,sx,sy,sw,sh,rop) : FALSE;
    if (g_captureGdi) Emit("gdi_stretchblt",
        "{\"destination\":" + DcJson(dst) + ",\"x\":" + to_string(x) + ",\"y\":" + to_string(y) +
        ",\"width\":" + to_string(width) + ",\"height\":" + to_string(height) +
        ",\"sourceX\":" + to_string(sx) + ",\"sourceY\":" + to_string(sy) +
        ",\"sourceWidth\":" + to_string(sw) + ",\"sourceHeight\":" + to_string(sh) +
        ",\"rop\":" + JsonQuote(Hex(rop)) + ",\"success\":" + (result?"true":"false") + "}");
    return result;
}

int WINAPI HookStretchDIBits(HDC dc,int x,int y,int width,int height,int sx,int sy,int sw,int sh,
    const VOID* bits,const BITMAPINFO* info,UINT usage,DWORD rop) {
    auto fn = g_realStretchDIBits ? g_realStretchDIBits : ResolveProc<StretchDIBitsFn>(L"gdi32.dll","StretchDIBits");
    int result = fn ? fn(dc,x,y,width,height,sx,sy,sw,sh,bits,info,usage,rop) : GDI_ERROR;
    if (g_captureGdi) Emit("gdi_stretchdibits",
        "{\"destination\":" + DcJson(dc) + ",\"x\":" + to_string(x) + ",\"y\":" + to_string(y) +
        ",\"width\":" + to_string(width) + ",\"height\":" + to_string(height) +
        ",\"sourceX\":" + to_string(sx) + ",\"sourceY\":" + to_string(sy) +
        ",\"sourceWidth\":" + to_string(sw) + ",\"sourceHeight\":" + to_string(sh) +
        ",\"bitCount\":" + U64(info ? info->bmiHeader.biBitCount : 0) +
        ",\"compression\":" + U64(info ? info->bmiHeader.biCompression : 0) +
        ",\"rop\":" + JsonQuote(Hex(rop)) + ",\"success\":" + (result == GDI_ERROR ? "false":"true") + "}");
    return result;
}

int WINAPI HookSetDIBitsToDevice(HDC dc,int x,int y,DWORD width,DWORD height,int sx,int sy,
    UINT first,UINT lines,const VOID* bits,const BITMAPINFO* info,UINT usage) {
    auto fn = g_realSetDIBitsToDevice ? g_realSetDIBitsToDevice :
        ResolveProc<SetDIBitsToDeviceFn>(L"gdi32.dll","SetDIBitsToDevice");
    int result = fn ? fn(dc,x,y,width,height,sx,sy,first,lines,bits,info,usage) : GDI_ERROR;
    if (g_captureGdi) Emit("gdi_setdibitstodevice",
        "{\"destination\":" + DcJson(dc) + ",\"x\":" + to_string(x) + ",\"y\":" + to_string(y) +
        ",\"width\":" + U64(width) + ",\"height\":" + U64(height) +
        ",\"sourceX\":" + to_string(sx) + ",\"sourceY\":" + to_string(sy) +
        ",\"firstScan\":" + U64(first) + ",\"scanLines\":" + U64(lines) +
        ",\"bitCount\":" + U64(info ? info->bmiHeader.biBitCount : 0) +
        ",\"compression\":" + U64(info ? info->bmiHeader.biCompression : 0) +
        ",\"success\":" + (result == GDI_ERROR ? "false":"true") + "}");
    return result;
}

int WINAPI HookFillRect(HDC dc,const RECT* rect,HBRUSH brush) {
    auto fn = g_realFillRect ? g_realFillRect : ResolveProc<FillRectFn>(L"user32.dll","FillRect");
    const string color = BrushColor(brush);
    int result = fn ? fn(dc,rect,brush) : 0;
    if (g_captureGdi) Emit("gdi_fillrect",
        "{\"destination\":" + DcJson(dc) + ",\"rect\":" + RectJson(rect) +
        ",\"fillColor\":" + color + ",\"success\":" + (result ? "true":"false") + "}");
    return result;
}

BOOL WINAPI HookPatBlt(HDC dc,int x,int y,int width,int height,DWORD rop) {
    auto fn = g_realPatBlt ? g_realPatBlt : ResolveProc<PatBltFn>(L"gdi32.dll","PatBlt");
    const string color = CurrentBrushColor(dc);
    BOOL result = fn ? fn(dc,x,y,width,height,rop) : FALSE;
    if (g_captureGdi) Emit("gdi_patblt",
        "{\"destination\":" + DcJson(dc) + ",\"x\":" + to_string(x) + ",\"y\":" + to_string(y) +
        ",\"width\":" + to_string(width) + ",\"height\":" + to_string(height) +
        ",\"rop\":" + JsonQuote(Hex(rop)) + ",\"fillColor\":" + color +
        ",\"success\":" + (result?"true":"false") + "}");
    return result;
}

BOOL WINAPI HookTextOutA(HDC dc,int x,int y,LPCSTR text,int count) {
    auto fn = g_realTextOutA ? g_realTextOutA : ResolveProc<TextOutAFn>(L"gdi32.dll","TextOutA");
    string decoded = ShiftJisToUtf8(text, count);
    BOOL result = fn ? fn(dc,x,y,text,count) : FALSE;
    if (g_captureText) Emit("text_textout",
        "{\"destination\":" + DcJson(dc) + ",\"x\":" + to_string(x) + ",\"y\":" + to_string(y) +
        ",\"charCount\":" + to_string(count) + ",\"encoding\":\"CP932/Shift-JIS\",\"text\":" +
        JsonQuote(decoded) + ",\"success\":" + (result?"true":"false") + "}");
    return result;
}

BOOL WINAPI HookExtTextOutA(HDC dc,int x,int y,UINT options,const RECT* rect,
    LPCSTR text,UINT count,const INT* spacing) {
    auto fn = g_realExtTextOutA ? g_realExtTextOutA : ResolveProc<ExtTextOutAFn>(L"gdi32.dll","ExtTextOutA");
    string decoded = ShiftJisToUtf8(text, static_cast<int>(count));
    BOOL result = fn ? fn(dc,x,y,options,rect,text,count,spacing) : FALSE;
    if (g_captureText) Emit("text_exttextout",
        "{\"destination\":" + DcJson(dc) + ",\"x\":" + to_string(x) + ",\"y\":" + to_string(y) +
        ",\"options\":" + JsonQuote(Hex(options)) + ",\"rect\":" + RectJson(rect) +
        ",\"charCount\":" + U64(count) + ",\"encoding\":\"CP932/Shift-JIS\",\"text\":" +
        JsonQuote(decoded) + ",\"success\":" + (result?"true":"false") + "}");
    return result;
}

HANDLE WINAPI HookCreateFileA(LPCSTR name,DWORD access,DWORD share,
    LPSECURITY_ATTRIBUTES security,DWORD creation,DWORD flags,HANDLE templateFile) {
    auto fn = g_realCreateFileA ? g_realCreateFileA :
        ResolveProc<CreateFileAFn>(L"kernel32.dll","CreateFileA");
    HANDLE handle = fn ? fn(name,access,share,security,creation,flags,templateFile) : INVALID_HANDLE_VALUE;
    const DWORD callError = GetLastError();
    if (g_captureFiles && handle != INVALID_HANDLE_VALUE && handle != nullptr) {
        wstring path;
        if (name) {
            int count = MultiByteToWideChar(CP_ACP,0,name,-1,nullptr,0);
            if (count > 0) { path.resize(static_cast<size_t>(count)); MultiByteToWideChar(CP_ACP,0,name,-1,path.data(),count); if(!path.empty()&&path.back()==L'\0')path.pop_back(); }
        }
        if (IsRelevantFile(path)) {
            const bool isSpt = IsSptScript(path);
            { lock_guard<mutex> guard(g_handlesMutex); g_fileHandles[handle] = {path,0,isSpt}; }
            Emit("file_open",
                "{\"path\":" + JsonQuote(WideToUtf8(path)) +
                ",\"handle\":" + JsonQuote(Hex(reinterpret_cast<uintptr_t>(handle))) +
                ",\"desiredAccess\":" + JsonQuote(Hex(access)) +
                ",\"shareMode\":" + U64(share) +
                ",\"creationDisposition\":" + U64(creation) +
                ",\"flags\":" + JsonQuote(Hex(flags)) +
                ",\"success\":true}");
            if (isSpt) Emit("spt_module_opened",
                "{\"path\":" + JsonQuote(WideToUtf8(path)) +
                ",\"fileHandle\":" + JsonQuote(Hex(reinterpret_cast<uintptr_t>(handle))) +
                ",\"desiredAccess\":" + JsonQuote(Hex(access)) +
                ",\"creationDisposition\":" + U64(creation) + "}");
        }
    }
    SetLastError(callError);
    return handle;
}

HANDLE WINAPI HookCreateFileW(LPCWSTR name,DWORD access,DWORD share,
    LPSECURITY_ATTRIBUTES security,DWORD creation,DWORD flags,HANDLE templateFile) {
    auto fn = g_realCreateFileW ? g_realCreateFileW :
        ResolveProc<CreateFileWFn>(L"kernel32.dll","CreateFileW");
    HANDLE handle = fn ? fn(name,access,share,security,creation,flags,templateFile) : INVALID_HANDLE_VALUE;
    const DWORD callError = GetLastError();
    if (g_captureFiles && handle != INVALID_HANDLE_VALUE && handle != nullptr && name) {
        const wstring path(name);
        if (IsRelevantFile(path)) {
            const bool isSpt = IsSptScript(path);
            { lock_guard<mutex> guard(g_handlesMutex); g_fileHandles[handle] = {path,0,isSpt}; }
            Emit("file_open",
                "{\"path\":" + JsonQuote(WideToUtf8(path)) +
                ",\"handle\":" + JsonQuote(Hex(reinterpret_cast<uintptr_t>(handle))) +
                ",\"desiredAccess\":" + JsonQuote(Hex(access)) +
                ",\"shareMode\":" + U64(share) +
                ",\"creationDisposition\":" + U64(creation) +
                ",\"flags\":" + JsonQuote(Hex(flags)) +
                ",\"success\":true}");
            if (isSpt) Emit("spt_module_opened",
                "{\"path\":" + JsonQuote(WideToUtf8(path)) +
                ",\"fileHandle\":" + JsonQuote(Hex(reinterpret_cast<uintptr_t>(handle))) +
                ",\"desiredAccess\":" + JsonQuote(Hex(access)) +
                ",\"creationDisposition\":" + U64(creation) + "}");
        }
    }
    SetLastError(callError);
    return handle;
}

BOOL WINAPI HookReadFile(HANDLE handle,LPVOID buffer,DWORD requested,LPDWORD read,LPOVERLAPPED overlapped) {
    long long offset = -1;
    wstring path;
    bool isSpt = false;
    {
        lock_guard<mutex> guard(g_handlesMutex);
        auto found = g_fileHandles.find(handle);
        if (found != g_fileHandles.end()) {
            path = found->second.path;
            isSpt = found->second.isSptScript;
            offset = found->second.offset;
            if (overlapped) {
                offset = (static_cast<unsigned long long>(overlapped->OffsetHigh) << 32) | overlapped->Offset;
            }
        }
    }
    auto fn = g_realReadFile ? g_realReadFile : ResolveProc<ReadFileFn>(L"kernel32.dll","ReadFile");
    DWORD localRead = 0;
    BOOL result = fn ? fn(handle,buffer,requested,read ? read : &localRead,overlapped) : FALSE;
    const DWORD callError = result ? ERROR_SUCCESS : GetLastError();
    DWORD actual = result ? (read ? *read : localRead) : 0;
    if (!path.empty()) {
        if (!overlapped && result) {
            lock_guard<mutex> guard(g_handlesMutex);
            auto found = g_fileHandles.find(handle);
            if (found != g_fileHandles.end()) found->second.offset += actual;
        }
        Emit("file_read",
            "{\"path\":" + JsonQuote(WideToUtf8(path)) +
            ",\"handle\":" + JsonQuote(Hex(reinterpret_cast<uintptr_t>(handle))) +
            ",\"offset\":" + (offset >= 0 ? to_string(offset) : "null") +
            ",\"bytesRequested\":" + U64(requested) +
            ",\"bytesRead\":" + U64(result ? actual : 0) +
            ",\"overlapped\":" + (overlapped ? "true":"false") +
            ",\"success\":" + (result?"true":"false") + "}");
        if (isSpt) Emit("spt_module_read",
            "{\"path\":" + JsonQuote(WideToUtf8(path)) +
            ",\"fileOffset\":" + (offset >= 0 ? to_string(offset) : "null") +
            ",\"bytesRequested\":" + U64(requested) +
            ",\"bytesRead\":" + U64(actual) +
            ",\"overlapped\":" + (overlapped ? "true":"false") +
            ",\"pending\":" + ((!result && callError == ERROR_IO_PENDING) ? "true":"false") +
            ",\"success\":" + (result?"true":"false") +
            ",\"error\":" + U64(callError) + "}");
    }
    SetLastError(callError);
    return result;
}

DWORD WINAPI HookSetFilePointer(HANDLE handle,LONG low,PLONG high,DWORD method) {
    auto fn = g_realSetFilePointer ? g_realSetFilePointer :
        ResolveProc<SetFilePointerFn>(L"kernel32.dll","SetFilePointer");
    const LONG highInput = high ? *high : 0;
    SetLastError(NO_ERROR);
    DWORD result = fn ? fn(handle,low,high,method) : INVALID_SET_FILE_POINTER;
    const DWORD callError = GetLastError();
    wstring path;
    long long newOffset = -1;
    if (result != INVALID_SET_FILE_POINTER || callError == NO_ERROR) {
        lock_guard<mutex> guard(g_handlesMutex);
        auto found = g_fileHandles.find(handle);
        if (found != g_fileHandles.end()) {
            path = found->second.path;
            unsigned long long value = static_cast<unsigned long long>(result);
            if (high) value |= static_cast<unsigned long long>(static_cast<DWORD>(*high)) << 32;
            found->second.offset = static_cast<long long>(value);
            newOffset = found->second.offset;
        }
    }
    if (!path.empty()) {
        const string data = "{\"path\":" + JsonQuote(WideToUtf8(path)) +
            ",\"handle\":" + JsonQuote(Hex(reinterpret_cast<uintptr_t>(handle))) +
            ",\"distanceLow\":" + to_string(low) +
            ",\"distanceHigh\":" + (high ? to_string(highInput) : "null") +
            ",\"moveMethod\":" + U64(method) +
            ",\"newOffset\":" + (newOffset >= 0 ? to_string(newOffset) : "null") +
            ",\"success\":" + ((result != INVALID_SET_FILE_POINTER || callError == NO_ERROR) ? "true" : "false") + "}";
        Emit("file_seek", data);
        bool isSpt = false;
        { lock_guard<mutex> guard(g_handlesMutex); auto found = g_fileHandles.find(handle);
          isSpt = found != g_fileHandles.end() && found->second.isSptScript; }
        if (isSpt) Emit("spt_module_seek", data);
    }
    SetLastError(callError);
    return result;
}
BOOL WINAPI HookSetFilePointerEx(HANDLE handle,LARGE_INTEGER distance,PLARGE_INTEGER newPosition,DWORD method) {
    auto fn = g_realSetFilePointerEx ? g_realSetFilePointerEx :
        ResolveProc<SetFilePointerExFn>(L"kernel32.dll","SetFilePointerEx");
    LARGE_INTEGER actualPosition{};
    PLARGE_INTEGER outputPosition = newPosition ? newPosition : &actualPosition;
    BOOL result = fn ? fn(handle,distance,outputPosition,method) : FALSE;
    const DWORD callError = result ? ERROR_SUCCESS : GetLastError();
    wstring path;
    bool isSpt = false;
    if (result) {
        lock_guard<mutex> guard(g_handlesMutex);
        auto found = g_fileHandles.find(handle);
        if (found != g_fileHandles.end()) {
            path = found->second.path;
            isSpt = found->second.isSptScript;
            found->second.offset = outputPosition->QuadPart;
        }
    }
    if (!path.empty()) {
        const string data = "{\"path\":" + JsonQuote(WideToUtf8(path)) +
            ",\"distance\":" + to_string(distance.QuadPart) +
            ",\"moveMethod\":" + U64(method) +
            ",\"newOffset\":" + to_string(outputPosition->QuadPart) +
            ",\"success\":" + (result ? "true":"false") +
            ",\"error\":" + U64(callError) + "}";
        Emit("file_seek", data);
        if (isSpt) Emit("spt_module_seek", data);
    }
    SetLastError(callError);
    return result;
}

BOOL WINAPI HookCloseHandle(HANDLE handle) {
    auto fn = g_realCloseHandle ? g_realCloseHandle : ResolveProc<CloseHandleFn>(L"kernel32.dll","CloseHandle");
    BOOL result = fn ? fn(handle) : FALSE;
    const DWORD callError = result ? ERROR_SUCCESS : GetLastError();
    FileInfo info;
    bool tracked = false;
    if (result) {
        lock_guard<mutex> guard(g_handlesMutex);
        auto found = g_fileHandles.find(handle);
        if (found != g_fileHandles.end()) {
            info = found->second;
            tracked = true;
            g_fileHandles.erase(found);
        }
    }
    if (tracked && info.isSptScript) Emit("spt_module_closed",
        "{\"path\":" + JsonQuote(WideToUtf8(info.path)) +
        ",\"fileHandle\":" + JsonQuote(Hex(reinterpret_cast<uintptr_t>(handle))) + "}");
    SetLastError(callError);
    return result;
}

FARPROC WINAPI HookGetProcAddress(HMODULE module,LPCSTR name) {
    if (name) {
        const uintptr_t value = reinterpret_cast<uintptr_t>(name);
        if (value > 0xffff) {
            if (void* replacement = HookByName(name)) return reinterpret_cast<FARPROC>(replacement);
        } else if (value == 11 && IsDsoundModule(module)) {
            return reinterpret_cast<FARPROC>(HookDirectSoundCreate8);
        }
    }
    auto fn = g_realGetProcAddress ? g_realGetProcAddress : ResolveProc<GetProcAddressFn>(L"kernel32.dll","GetProcAddress");
    return fn ? fn(module,name) : nullptr;
}

HRESULT WINAPI HookDirectDrawCreate(GUID* guid,LPDIRECTDRAW* out,IUnknown* outer) {
    auto fn = g_realDirectDrawCreate ? g_realDirectDrawCreate : RealDdraw<DirectDrawCreateFn>("DirectDrawCreate");
    HRESULT result = fn ? fn(guid,out,outer) : DDERR_GENERIC;
    if (g_captureDirectDraw) Emit("graphics_directdraw_create",
        "{\"guid\":" + (guid ? JsonQuote(Hex(guid->Data1) + "-" + Hex(guid->Data2) + "-" + Hex(guid->Data3)) : "null") +
        ",\"result\":" + JsonQuote(Hex(static_cast<unsigned long>(result))) +
        ",\"interface\":" + (out && *out ? JsonQuote(Hex(reinterpret_cast<uintptr_t>(*out))) : "null") +
        ",\"success\":" + (SUCCEEDED(result) ? "true":"false") + "}");
    return result;
}

BOOL WINAPI HookPlaySoundA(LPCSTR name,HMODULE module,DWORD flags) {
    const bool integerResource = name && (flags & SND_RESOURCE) &&
        reinterpret_cast<uintptr_t>(name) <= 0xffff;
    string sound = (name && !integerResource) ? AnsiToUtf8(name) : string();
    auto fn = RealWinmm<PlaySoundAFn>("PlaySoundA");
    BOOL result = fn ? fn(name,module,flags) : FALSE;
    if (g_captureAudio) Emit("audio_playsound",
        "{\"resource\":" + (integerResource ? "null" : (name ? JsonQuote(sound) : "null")) +
        ",\"resourceId\":" + (integerResource ? U64(reinterpret_cast<uintptr_t>(name)) : "null") +
        ",\"flags\":" + JsonQuote(Hex(flags)) + ",\"success\":" + (result?"true":"false") + "}");
    return result;
}

MCIERROR WINAPI HookMciSendStringA(LPCSTR command,LPSTR result,UINT resultLength,HWND callback) {
    string decoded = AnsiToUtf8(command);
    auto fn = RealWinmm<MciSendStringAFn>("mciSendStringA");
    MCIERROR error = fn ? fn(command,result,resultLength,callback) : MCIERR_DRIVER_INTERNAL;
    if (g_captureAudio) Emit("audio_mci_command",
        "{\"command\":" + JsonQuote(decoded) + ",\"resultCode\":" + U64(error) +
        ",\"callbackWindow\":" + JsonQuote(Hex(reinterpret_cast<uintptr_t>(callback))) + "}");
    return error;
}

MMRESULT WINAPI HookWaveOutOpen(LPHWAVEOUT out,UINT device,LPCWAVEFORMATEX format,
    DWORD_PTR callback,DWORD_PTR instance,DWORD flags) {
    auto fn = RealWinmm<WaveOutOpenFn>("waveOutOpen");
    MMRESULT result = fn ? fn(out,device,format,callback,instance,flags) : MMSYSERR_ERROR;
    if (g_captureAudio) Emit("audio_waveout_open",
        "{\"device\":" + U64(device) +
        ",\"channels\":" + U64(format ? format->nChannels : 0) +
        ",\"samplesPerSecond\":" + U64(format ? format->nSamplesPerSec : 0) +
        ",\"averageBytesPerSecond\":" + U64(format ? format->nAvgBytesPerSec : 0) +
        ",\"blockAlign\":" + U64(format ? format->nBlockAlign : 0) +
        ",\"bitsPerSample\":" + U64(format ? format->wBitsPerSample : 0) +
        ",\"formatTag\":" + U64(format ? format->wFormatTag : 0) +
        ",\"flags\":" + JsonQuote(Hex(flags)) +
        ",\"waveHandle\":" + (result == MMSYSERR_NOERROR && out && *out ? JsonQuote(Hex(reinterpret_cast<uintptr_t>(*out))) : "null") +
        ",\"resultCode\":" + U64(result) + "}");
    return result;
}

MMRESULT WINAPI HookWaveOutClose(HWAVEOUT out) {
    auto fn = RealWinmm<WaveOutCloseFn>("waveOutClose");
    MMRESULT result = fn ? fn(out) : MMSYSERR_ERROR;
    if (g_captureAudio) Emit("audio_waveout_close",
        "{\"waveHandle\":" + JsonQuote(Hex(reinterpret_cast<uintptr_t>(out))) + ",\"resultCode\":" + U64(result) + "}");
    return result;
}

MMRESULT WINAPI HookWaveOutPrepareHeader(HWAVEOUT out,LPWAVEHDR header,UINT size) {
    auto fn = RealWinmm<WaveOutPrepareFn>("waveOutPrepareHeader");
    MMRESULT result = fn ? fn(out,header,size) : MMSYSERR_ERROR;
    if (g_captureAudio) Emit("audio_waveout_prepare",
        "{\"waveHandle\":" + JsonQuote(Hex(reinterpret_cast<uintptr_t>(out))) +
        ",\"header\":" + JsonQuote(Hex(reinterpret_cast<uintptr_t>(header))) +
        ",\"bufferLength\":" + U64(header ? header->dwBufferLength : 0) +
        ",\"flags\":" + JsonQuote(Hex(header ? header->dwFlags : 0)) +
        ",\"resultCode\":" + U64(result) + "}");
    return result;
}

MMRESULT WINAPI HookWaveOutUnprepareHeader(HWAVEOUT out,LPWAVEHDR header,UINT size) {
    auto fn = RealWinmm<WaveOutPrepareFn>("waveOutUnprepareHeader");
    MMRESULT result = fn ? fn(out,header,size) : MMSYSERR_ERROR;
    if (g_captureAudio) Emit("audio_waveout_unprepare",
        "{\"waveHandle\":" + JsonQuote(Hex(reinterpret_cast<uintptr_t>(out))) +
        ",\"header\":" + JsonQuote(Hex(reinterpret_cast<uintptr_t>(header))) +
        ",\"bufferLength\":" + U64(header ? header->dwBufferLength : 0) +
        ",\"resultCode\":" + U64(result) + "}");
    return result;
}

MMRESULT WINAPI HookWaveOutWrite(HWAVEOUT out,LPWAVEHDR header,UINT size) {
    auto fn = RealWinmm<WaveOutWriteFn>("waveOutWrite");
    MMRESULT result = fn ? fn(out,header,size) : MMSYSERR_ERROR;
    if (g_captureAudio) Emit("audio_waveout_write",
        "{\"waveHandle\":" + JsonQuote(Hex(reinterpret_cast<uintptr_t>(out))) +
        ",\"header\":" + JsonQuote(Hex(reinterpret_cast<uintptr_t>(header))) +
        ",\"bufferLength\":" + U64(header ? header->dwBufferLength : 0) +
        ",\"flags\":" + JsonQuote(Hex(header ? header->dwFlags : 0)) +
        ",\"resultCode\":" + U64(result) + "}");
    return result;
}

MMRESULT WINAPI HookWaveOutPause(HWAVEOUT out) {
    auto fn = RealWinmm<WaveOutSimpleFn>("waveOutPause");
    MMRESULT result = fn ? fn(out) : MMSYSERR_ERROR;
    if (g_captureAudio) Emit("audio_waveout_pause","{\"waveHandle\":" + JsonQuote(Hex(reinterpret_cast<uintptr_t>(out))) + ",\"resultCode\":" + U64(result) + "}");
    return result;
}
MMRESULT WINAPI HookWaveOutRestart(HWAVEOUT out) {
    auto fn = RealWinmm<WaveOutSimpleFn>("waveOutRestart");
    MMRESULT result = fn ? fn(out) : MMSYSERR_ERROR;
    if (g_captureAudio) Emit("audio_waveout_restart","{\"waveHandle\":" + JsonQuote(Hex(reinterpret_cast<uintptr_t>(out))) + ",\"resultCode\":" + U64(result) + "}");
    return result;
}
MMRESULT WINAPI HookWaveOutReset(HWAVEOUT out) {
    auto fn = RealWinmm<WaveOutSimpleFn>("waveOutReset");
    MMRESULT result = fn ? fn(out) : MMSYSERR_ERROR;
    if (g_captureAudio) Emit("audio_waveout_reset","{\"waveHandle\":" + JsonQuote(Hex(reinterpret_cast<uintptr_t>(out))) + ",\"resultCode\":" + U64(result) + "}");
    return result;
}
MMRESULT WINAPI HookWaveOutBreakLoop(HWAVEOUT out) {
    auto fn = RealWinmm<WaveOutSimpleFn>("waveOutBreakLoop");
    MMRESULT result = fn ? fn(out) : MMSYSERR_ERROR;
    if (g_captureAudio) Emit("audio_waveout_break_loop","{\"waveHandle\":" + JsonQuote(Hex(reinterpret_cast<uintptr_t>(out))) + ",\"resultCode\":" + U64(result) + "}");
    return result;
}
MMRESULT WINAPI HookWaveOutGetPosition(HWAVEOUT out,LPMMTIME time,UINT size) {
    auto fn = RealWinmm<WaveOutGetPositionFn>("waveOutGetPosition");
    MMRESULT result = fn ? fn(out,time,size) : MMSYSERR_ERROR;
    if (g_captureAudio) Emit("audio_waveout_position",
        "{\"waveHandle\":" + JsonQuote(Hex(reinterpret_cast<uintptr_t>(out))) +
        ",\"timeType\":" + U64(result == MMSYSERR_NOERROR && time ? time->wType : 0) +
        ",\"resultCode\":" + U64(result) + "}");
    return result;
}


MMRESULT WINAPI HookWaveOutGetDevCapsA(UINT_PTR device,LPWAVEOUTCAPSA caps,UINT size) {
    auto fn = RealWinmm<WaveOutGetDevCapsAFn>("waveOutGetDevCapsA");
    MMRESULT result = fn ? fn(device,caps,size) : MMSYSERR_ERROR;
    if (g_captureAudio) Emit("audio_waveout_device_caps",
        "{\"device\":" + U64(device) + ",\"manufacturerId\":" + U64(caps ? caps->wMid : 0) +
        ",\"productId\":" + U64(caps ? caps->wPid : 0) + ",\"channels\":" + U64(caps ? caps->wChannels : 0) +
        ",\"resultCode\":" + U64(result) + "}");
    return result;
}
MMRESULT WINAPI HookWaveOutGetDevCapsW(UINT_PTR device,LPWAVEOUTCAPSW caps,UINT size) {
    auto fn = RealWinmm<WaveOutGetDevCapsWFn>("waveOutGetDevCapsW");
    MMRESULT result = fn ? fn(device,caps,size) : MMSYSERR_ERROR;
    if (g_captureAudio) Emit("audio_waveout_device_caps",
        "{\"device\":" + U64(device) + ",\"manufacturerId\":" + U64(caps ? caps->wMid : 0) +
        ",\"productId\":" + U64(caps ? caps->wPid : 0) + ",\"channels\":" + U64(caps ? caps->wChannels : 0) +
        ",\"resultCode\":" + U64(result) + "}");
    return result;
}
MMRESULT WINAPI HookWaveOutGetErrorTextA(MMRESULT error,LPSTR text,UINT size) {
    auto fn = RealWinmm<WaveOutGetErrorTextAFn>("waveOutGetErrorTextA");
    MMRESULT result = fn ? fn(error,text,size) : MMSYSERR_ERROR;
    if (g_captureAudio) Emit("audio_waveout_error_text",
        "{\"errorCode\":" + U64(error) + ",\"text\":" + (result == MMSYSERR_NOERROR && text ? JsonQuote(AnsiToUtf8(text)) : "null") +
        ",\"resultCode\":" + U64(result) + "}");
    return result;
}
MMRESULT WINAPI HookWaveOutGetErrorTextW(MMRESULT error,LPWSTR text,UINT size) {
    auto fn = RealWinmm<WaveOutGetErrorTextWFn>("waveOutGetErrorTextW");
    MMRESULT result = fn ? fn(error,text,size) : MMSYSERR_ERROR;
    if (g_captureAudio) Emit("audio_waveout_error_text",
        "{\"errorCode\":" + U64(error) + ",\"text\":" + (result == MMSYSERR_NOERROR && text ? JsonQuote(WideToUtf8(text)) : "null") +
        ",\"resultCode\":" + U64(result) + "}");
    return result;
}
MMRESULT WINAPI HookWaveOutGetPitch(HWAVEOUT out,LPDWORD pitch) {
    auto fn = RealWinmm<WaveOutGetDWORDFn>("waveOutGetPitch");
    MMRESULT result = fn ? fn(out,pitch) : MMSYSERR_ERROR;
    if (g_captureAudio) Emit("audio_waveout_get_pitch",
        "{\"waveHandle\":" + JsonQuote(Hex(reinterpret_cast<uintptr_t>(out))) +
        ",\"pitch\":" + U64(result == MMSYSERR_NOERROR && pitch ? *pitch : 0) +
        ",\"resultCode\":" + U64(result) + "}");
    return result;
}
MMRESULT WINAPI HookWaveOutSetPitch(HWAVEOUT out,DWORD pitch) {
    auto fn = RealWinmm<WaveOutSetDWORDFn>("waveOutSetPitch");
    MMRESULT result = fn ? fn(out,pitch) : MMSYSERR_ERROR;
    if (g_captureAudio) Emit("audio_waveout_set_pitch",
        "{\"waveHandle\":" + JsonQuote(Hex(reinterpret_cast<uintptr_t>(out))) +
        ",\"pitch\":" + U64(pitch) + ",\"resultCode\":" + U64(result) + "}");
    return result;
}
MMRESULT WINAPI HookWaveOutGetPlaybackRate(HWAVEOUT out,LPDWORD rate) {
    auto fn = RealWinmm<WaveOutGetDWORDFn>("waveOutGetPlaybackRate");
    MMRESULT result = fn ? fn(out,rate) : MMSYSERR_ERROR;
    if (g_captureAudio) Emit("audio_waveout_get_playback_rate",
        "{\"waveHandle\":" + JsonQuote(Hex(reinterpret_cast<uintptr_t>(out))) +
        ",\"rate\":" + U64(result == MMSYSERR_NOERROR && rate ? *rate : 0) +
        ",\"resultCode\":" + U64(result) + "}");
    return result;
}
MMRESULT WINAPI HookWaveOutSetPlaybackRate(HWAVEOUT out,DWORD rate) {
    auto fn = RealWinmm<WaveOutSetDWORDFn>("waveOutSetPlaybackRate");
    MMRESULT result = fn ? fn(out,rate) : MMSYSERR_ERROR;
    if (g_captureAudio) Emit("audio_waveout_set_playback_rate",
        "{\"waveHandle\":" + JsonQuote(Hex(reinterpret_cast<uintptr_t>(out))) +
        ",\"rate\":" + U64(rate) + ",\"resultCode\":" + U64(result) + "}");
    return result;
}

// Exported proxy entry points. The original WinMM is loaded by absolute system path.
extern "C" BOOL WINAPI Trace_PlaySoundA(LPCSTR s, HMODULE m, DWORD f) { return HookPlaySoundA(s,m,f); }
extern "C" BOOL WINAPI Trace_PlaySoundW(LPCWSTR s, HMODULE m, DWORD f) {
    auto fn = RealWinmm<PlaySoundWFn>("PlaySoundW"); return fn ? fn(s,m,f) : FALSE;
}
extern "C" MCIERROR WINAPI Trace_mciSendStringA(LPCSTR c, LPSTR r, UINT n, HWND h) { return HookMciSendStringA(c,r,n,h); }
extern "C" MCIERROR WINAPI Trace_mciSendStringW(LPCWSTR c, LPWSTR r, UINT n, HWND h) {
    auto fn = RealWinmm<MciSendStringWFn>("mciSendStringW"); return fn ? fn(c,r,n,h) : MCIERR_DRIVER_INTERNAL;
}
extern "C" MMRESULT WINAPI Trace_waveOutOpen(LPHWAVEOUT o,UINT d,LPCWAVEFORMATEX f,DWORD_PTR c,DWORD_PTR i,DWORD fl) { return HookWaveOutOpen(o,d,f,c,i,fl); }
extern "C" MMRESULT WINAPI Trace_waveOutClose(HWAVEOUT o) { return HookWaveOutClose(o); }
extern "C" MMRESULT WINAPI Trace_waveOutPrepareHeader(HWAVEOUT o,LPWAVEHDR h,UINT s) { return HookWaveOutPrepareHeader(o,h,s); }
extern "C" MMRESULT WINAPI Trace_waveOutUnprepareHeader(HWAVEOUT o,LPWAVEHDR h,UINT s) { return HookWaveOutUnprepareHeader(o,h,s); }
extern "C" MMRESULT WINAPI Trace_waveOutWrite(HWAVEOUT o,LPWAVEHDR h,UINT s) { return HookWaveOutWrite(o,h,s); }
extern "C" MMRESULT WINAPI Trace_waveOutPause(HWAVEOUT o) { return HookWaveOutPause(o); }
extern "C" MMRESULT WINAPI Trace_waveOutRestart(HWAVEOUT o) { return HookWaveOutRestart(o); }
extern "C" MMRESULT WINAPI Trace_waveOutReset(HWAVEOUT o) { return HookWaveOutReset(o); }
extern "C" MMRESULT WINAPI Trace_waveOutBreakLoop(HWAVEOUT o) { return HookWaveOutBreakLoop(o); }
extern "C" MMRESULT WINAPI Trace_waveOutGetPosition(HWAVEOUT o,LPMMTIME t,UINT s) { return HookWaveOutGetPosition(o,t,s); }
extern "C" UINT WINAPI Trace_waveOutGetNumDevs() {
    using Fn=UINT(WINAPI*)(); auto fn=RealWinmm<Fn>("waveOutGetNumDevs"); UINT count=fn?fn():0;
    if(g_captureAudio) Emit("audio_waveout_device_count","{\"count\":"+U64(count)+"}");
    return count;
}
extern "C" MMRESULT WINAPI Trace_waveOutGetVolume(HWAVEOUT o, LPDWORD v) {
    using Fn=MMRESULT(WINAPI*)(HWAVEOUT,LPDWORD); auto fn=RealWinmm<Fn>("waveOutGetVolume");
    MMRESULT r=fn?fn(o,v):MMSYSERR_ERROR;
    if(g_captureAudio) Emit("audio_waveout_get_volume","{\"waveHandle\":"+JsonQuote(Hex(reinterpret_cast<uintptr_t>(o)))+
        ",\"volume\":"+(r==MMSYSERR_NOERROR&&v?JsonQuote(Hex(*v)):"null")+",\"resultCode\":"+U64(r)+"}");
    return r;
}
extern "C" MMRESULT WINAPI Trace_waveOutSetVolume(HWAVEOUT o, DWORD v) {
    using Fn=MMRESULT(WINAPI*)(HWAVEOUT,DWORD); auto fn=RealWinmm<Fn>("waveOutSetVolume"); MMRESULT r=fn?fn(o,v):MMSYSERR_ERROR;
    if(g_captureAudio) Emit("audio_waveout_set_volume","{\"waveHandle\":"+JsonQuote(Hex(reinterpret_cast<uintptr_t>(o)))+
        ",\"volume\":"+JsonQuote(Hex(v))+",\"resultCode\":"+U64(r)+"}");
    return r;
}
extern "C" MMRESULT WINAPI Trace_waveOutGetID(HWAVEOUT o, LPUINT id) {
    using Fn=MMRESULT(WINAPI*)(HWAVEOUT,LPUINT); auto fn=RealWinmm<Fn>("waveOutGetID"); MMRESULT r=fn?fn(o,id):MMSYSERR_ERROR;
    if(g_captureAudio) Emit("audio_waveout_get_id","{\"waveHandle\":"+JsonQuote(Hex(reinterpret_cast<uintptr_t>(o)))+
        ",\"deviceId\":"+(r==MMSYSERR_NOERROR&&id?U64(*id):"null")+",\"resultCode\":"+U64(r)+"}");
    return r;
}
extern "C" MMRESULT WINAPI Trace_waveOutMessage(HWAVEOUT o, UINT msg, DWORD_PTR a1, DWORD_PTR a2) {
    using Fn=MMRESULT(WINAPI*)(HWAVEOUT,UINT,DWORD_PTR,DWORD_PTR); auto fn=RealWinmm<Fn>("waveOutMessage"); MMRESULT r=fn?fn(o,msg,a1,a2):MMSYSERR_ERROR;
    if(g_captureAudio) Emit("audio_waveout_message","{\"waveHandle\":"+JsonQuote(Hex(reinterpret_cast<uintptr_t>(o)))+
        ",\"message\":"+U64(msg)+",\"parameter1\":"+JsonQuote(Hex(a1))+",\"parameter2\":"+JsonQuote(Hex(a2))+
        ",\"resultCode\":"+U64(r)+"}");
    return r;
}
extern "C" MMRESULT WINAPI Trace_waveOutGetDevCapsA(UINT_PTR d,LPWAVEOUTCAPSA c,UINT s) { return HookWaveOutGetDevCapsA(d,c,s); }
extern "C" MMRESULT WINAPI Trace_waveOutGetDevCapsW(UINT_PTR d,LPWAVEOUTCAPSW c,UINT s) { return HookWaveOutGetDevCapsW(d,c,s); }
extern "C" MMRESULT WINAPI Trace_waveOutGetErrorTextA(MMRESULT e,LPSTR t,UINT s) { return HookWaveOutGetErrorTextA(e,t,s); }
extern "C" MMRESULT WINAPI Trace_waveOutGetErrorTextW(MMRESULT e,LPWSTR t,UINT s) { return HookWaveOutGetErrorTextW(e,t,s); }
extern "C" MMRESULT WINAPI Trace_waveOutGetPitch(HWAVEOUT o,LPDWORD p) { return HookWaveOutGetPitch(o,p); }
extern "C" MMRESULT WINAPI Trace_waveOutSetPitch(HWAVEOUT o,DWORD p) { return HookWaveOutSetPitch(o,p); }
extern "C" MMRESULT WINAPI Trace_waveOutGetPlaybackRate(HWAVEOUT o,LPDWORD r) { return HookWaveOutGetPlaybackRate(o,r); }
extern "C" MMRESULT WINAPI Trace_waveOutSetPlaybackRate(HWAVEOUT o,DWORD r) { return HookWaveOutSetPlaybackRate(o,r); }

extern "C" DWORD WINAPI Trace_timeGetTime() {
    using Fn=DWORD(WINAPI*)(); auto fn=RealWinmm<Fn>("timeGetTime"); return fn?fn():GetTickCount();
}
extern "C" MMRESULT WINAPI Trace_timeBeginPeriod(UINT p) {
    using Fn=MMRESULT(WINAPI*)(UINT); auto fn=RealWinmm<Fn>("timeBeginPeriod"); return fn?fn(p):TIMERR_NOCANDO;
}
extern "C" MMRESULT WINAPI Trace_timeEndPeriod(UINT p) {
    using Fn=MMRESULT(WINAPI*)(UINT); auto fn=RealWinmm<Fn>("timeEndPeriod"); return fn?fn(p):TIMERR_NOCANDO;
}
extern "C" MMRESULT WINAPI Trace_timeGetDevCaps(LPTIMECAPS c, UINT s) {
    using Fn=MMRESULT(WINAPI*)(LPTIMECAPS,UINT); auto fn=RealWinmm<Fn>("timeGetDevCaps"); return fn?fn(c,s):TIMERR_NOCANDO;
}
extern "C" MMRESULT WINAPI Trace_timeSetEvent(UINT d,UINT r,LPTIMECALLBACK cb,DWORD_PTR u,UINT e) {
    using Fn=MMRESULT(WINAPI*)(UINT,UINT,LPTIMECALLBACK,DWORD_PTR,UINT);
    auto fn=RealWinmm<Fn>("timeSetEvent"); return fn?fn(d,r,cb,u,e):TIMERR_NOCANDO;
}
extern "C" MMRESULT WINAPI Trace_timeKillEvent(UINT id) {
    using Fn=MMRESULT(WINAPI*)(UINT); auto fn=RealWinmm<Fn>("timeKillEvent"); return fn?fn(id):TIMERR_NOCANDO;
}
extern "C" BOOL WINAPI Trace_sndPlaySoundA(LPCSTR s, UINT f) {
    using Fn=BOOL(WINAPI*)(LPCSTR,UINT); auto fn=RealWinmm<Fn>("sndPlaySoundA");
    BOOL r=fn?fn(s,f):FALSE;
    const bool integerResource = s && (f & SND_RESOURCE) && reinterpret_cast<uintptr_t>(s) <= 0xffff;
    if(g_captureAudio) Emit("audio_sndplaysound", "{\"resource\":"+
        (integerResource?"null":(s?JsonQuote(AnsiToUtf8(s)):"null"))+
        ",\"resourceId\":"+(integerResource?U64(reinterpret_cast<uintptr_t>(s)):"null")+
        ",\"flags\":"+JsonQuote(Hex(f))+",\"success\":"+(r?"true":"false")+"}");
    return r;
}
extern "C" MCIERROR WINAPI Trace_mciSendCommandA(MCIDEVICEID id, UINT command, DWORD_PTR p1, DWORD_PTR p2) {
    using Fn=MCIERROR(WINAPI*)(MCIDEVICEID,UINT,DWORD_PTR,DWORD_PTR); auto fn=RealWinmm<Fn>("mciSendCommandA");
    MCIERROR r=fn?fn(id,command,p1,p2):MCIERR_DRIVER_INTERNAL;
    if(g_captureAudio) Emit("audio_mci_send_command","{\"deviceId\":"+U64(id)+",\"command\":"+U64(command)+",\"resultCode\":"+U64(r)+"}");
    return r;
}

#if defined(_M_X64)
#pragma comment(linker, "/EXPORT:PlaySoundA=Trace_PlaySoundA")
#pragma comment(linker, "/EXPORT:PlaySoundW=Trace_PlaySoundW")
#pragma comment(linker, "/EXPORT:mciSendStringA=Trace_mciSendStringA")
#pragma comment(linker, "/EXPORT:mciSendStringW=Trace_mciSendStringW")
#pragma comment(linker, "/EXPORT:waveOutOpen=Trace_waveOutOpen")
#pragma comment(linker, "/EXPORT:waveOutClose=Trace_waveOutClose")
#pragma comment(linker, "/EXPORT:waveOutPrepareHeader=Trace_waveOutPrepareHeader")
#pragma comment(linker, "/EXPORT:waveOutUnprepareHeader=Trace_waveOutUnprepareHeader")
#pragma comment(linker, "/EXPORT:waveOutWrite=Trace_waveOutWrite")
#pragma comment(linker, "/EXPORT:waveOutPause=Trace_waveOutPause")
#pragma comment(linker, "/EXPORT:waveOutRestart=Trace_waveOutRestart")
#pragma comment(linker, "/EXPORT:waveOutReset=Trace_waveOutReset")
#pragma comment(linker, "/EXPORT:waveOutBreakLoop=Trace_waveOutBreakLoop")
#pragma comment(linker, "/EXPORT:waveOutGetPosition=Trace_waveOutGetPosition")
#pragma comment(linker, "/EXPORT:waveOutGetNumDevs=Trace_waveOutGetNumDevs")
#pragma comment(linker, "/EXPORT:waveOutGetVolume=Trace_waveOutGetVolume")
#pragma comment(linker, "/EXPORT:waveOutSetVolume=Trace_waveOutSetVolume")
#pragma comment(linker, "/EXPORT:waveOutGetID=Trace_waveOutGetID")
#pragma comment(linker, "/EXPORT:waveOutMessage=Trace_waveOutMessage")
#pragma comment(linker, "/EXPORT:waveOutGetDevCapsA=Trace_waveOutGetDevCapsA")
#pragma comment(linker, "/EXPORT:waveOutGetDevCapsW=Trace_waveOutGetDevCapsW")
#pragma comment(linker, "/EXPORT:waveOutGetErrorTextA=Trace_waveOutGetErrorTextA")
#pragma comment(linker, "/EXPORT:waveOutGetErrorTextW=Trace_waveOutGetErrorTextW")
#pragma comment(linker, "/EXPORT:waveOutGetPitch=Trace_waveOutGetPitch")
#pragma comment(linker, "/EXPORT:waveOutSetPitch=Trace_waveOutSetPitch")
#pragma comment(linker, "/EXPORT:waveOutGetPlaybackRate=Trace_waveOutGetPlaybackRate")
#pragma comment(linker, "/EXPORT:waveOutSetPlaybackRate=Trace_waveOutSetPlaybackRate")

#pragma comment(linker, "/EXPORT:timeGetTime=Trace_timeGetTime")
#pragma comment(linker, "/EXPORT:timeBeginPeriod=Trace_timeBeginPeriod")
#pragma comment(linker, "/EXPORT:timeEndPeriod=Trace_timeEndPeriod")
#pragma comment(linker, "/EXPORT:timeGetDevCaps=Trace_timeGetDevCaps")
#pragma comment(linker, "/EXPORT:timeSetEvent=Trace_timeSetEvent")
#pragma comment(linker, "/EXPORT:timeKillEvent=Trace_timeKillEvent")
#pragma comment(linker, "/EXPORT:sndPlaySoundA=Trace_sndPlaySoundA")
#pragma comment(linker, "/EXPORT:mciSendCommandA=Trace_mciSendCommandA")
#endif

LRESULT CALLBACK KeyboardProc(int code, WPARAM key, LPARAM data) {
    if (code == HC_ACTION && (key == WM_KEYDOWN || key == WM_SYSKEYDOWN)) {
        const auto* info = reinterpret_cast<KBDLLHOOKSTRUCT*>(data);
        if (info && info->vkCode == VK_F9)
            PostThreadMessageW(g_workerThreadId, kMsgStartSegment, 0, 0);
        if (info && info->vkCode == VK_F10)
            PostThreadMessageW(g_workerThreadId, kMsgStopSegment, 0, 0);
    }
    return CallNextHookEx(g_keyboardHook, code, key, data);
}

DWORD WINAPI WorkerThread(void*) {
    g_workerThreadId = GetCurrentThreadId();
    ReadConfig();
    g_workerReady = true;

    // Register only the requested hotkey handlers at load time. Import-table
    // patching is deferred until AutoStart or the first F9, avoiding broad
    // in-process changes while an older game is still initializing.
    if (g_hotkeys) {
        if (g_keyboardHookEnabled)
            g_keyboardHook = SetWindowsHookExW(WH_KEYBOARD_LL, KeyboardProc, g_module, 0);
        RegisterHotKey(nullptr, kHotkeyStart, MOD_NOREPEAT, VK_F9);
        RegisterHotKey(nullptr, kHotkeyStop, MOD_NOREPEAT, VK_F10);
    }
    if (g_autoStart) {
        StartSegment("config_autostart");
        if (g_recording.load()) ArmHooks();
    }

    MSG message{};
    while (!g_shutdown.load() && GetMessageW(&message, nullptr, 0, 0) > 0) {
        if (message.message == WM_HOTKEY && message.wParam == kHotkeyStart) {
            StartSegment("hotkey_f9");
            if (g_recording.load()) ArmHooks();
        } else if (message.message == WM_HOTKEY && message.wParam == kHotkeyStop) {
            StopSegment("hotkey_f10");
        } else if (message.message == kMsgStartSegment) {
            StartSegment("keyboard_hook_f9");
            if (g_recording.load()) ArmHooks();
        } else if (message.message == kMsgStopSegment) {
            StopSegment("keyboard_hook_f10");
        } else if (message.message == WM_TIMER && message.wParam == kPatchTimer) {
            if (g_hooksArmed) PatchAllModules();
        }
        TranslateMessage(&message);
        DispatchMessageW(&message);
    }
    if (g_hooksArmed) KillTimer(nullptr, kPatchTimer);
    UnregisterHotKey(nullptr, kHotkeyStart);
    UnregisterHotKey(nullptr, kHotkeyStop);
    if (g_keyboardHook) UnhookWindowsHookEx(g_keyboardHook);
    StopSegment("proxy_shutdown");
    return 0;
}

} // namespace traceproxy

#if !defined(_WIN64)
#include "winmm_forwarder_stubs_x86.inc"
#endif

BOOL WINAPI DllMain(HINSTANCE instance, DWORD reason, LPVOID) {
    if (reason == DLL_PROCESS_ATTACH) {
        traceproxy::g_module = instance;
        DisableThreadLibraryCalls(instance);
        HANDLE thread = CreateThread(nullptr, 0, traceproxy::WorkerThread, nullptr, 0, nullptr);
        if (thread) CloseHandle(thread);
    } else if (reason == DLL_PROCESS_DETACH) {
        traceproxy::g_shutdown = true;
        if (traceproxy::g_workerThreadId) PostThreadMessageW(traceproxy::g_workerThreadId, WM_QUIT, 0, 0);
    }
    return TRUE;
}
