// Targeted legacy multimedia hooks used by older DirectDraw/DirectSound titles.
// This file is included from winmm_proxy.cpp after the common tracing helpers.

struct ComVtableHook {
    std::vector<void*> original;
    std::vector<void*> replacement;
};

std::mutex g_comVtableMutex;
std::map<void*, ComVtableHook> g_comVtableHooks;

bool InstallComVtableHook(void* object, size_t count,
    std::initializer_list<std::pair<size_t, void*>> replacements) {
    if (!object || count == 0) return false;
    std::lock_guard<std::mutex> guard(g_comVtableMutex);
    if (g_comVtableHooks.find(object) != g_comVtableHooks.end()) return true;

    void*** vtableSlot = reinterpret_cast<void***>(object);
    void** original = *vtableSlot;
    if (!original) return false;

    ComVtableHook hook;
    hook.original.assign(original, original + count);
    hook.replacement = hook.original;
    for (const auto& item : replacements) {
        if (item.first < hook.replacement.size()) hook.replacement[item.first] = item.second;
    }

    auto inserted = g_comVtableHooks.emplace(object, std::move(hook));
    if (!inserted.second) return true;
    InterlockedExchangePointer(reinterpret_cast<PVOID volatile*>(vtableSlot),
        inserted.first->second.replacement.data());
    return true;
}

template <typename T>
T OriginalComMethod(void* object, size_t index) {
    std::lock_guard<std::mutex> guard(g_comVtableMutex);
    const auto found = g_comVtableHooks.find(object);
    if (found == g_comVtableHooks.end() || index >= found->second.original.size()) return nullptr;
    return reinterpret_cast<T>(found->second.original[index]);
}

void RemoveComVtableHook(void* object) {
    std::lock_guard<std::mutex> guard(g_comVtableMutex);
    g_comVtableHooks.erase(object);
}

bool IsDsoundModule(HMODULE module) {
    if (!module) return false;
    if (module == GetSystemDsoundModule()) return true;

    wchar_t path[MAX_PATH]{};
    const DWORD length = GetModuleFileNameW(module, path, static_cast<DWORD>(std::size(path)));
    if (!length || length >= std::size(path)) return false;
    std::wstring fullPath(path, length);
    const size_t slash = fullPath.find_last_of(L"\\/");
    std::wstring baseName = slash == std::wstring::npos ? fullPath : fullPath.substr(slash + 1);
    std::transform(baseName.begin(), baseName.end(), baseName.begin(), towlower);
    return baseName == L"dsound.dll";
}

// DirectSound 8 object and its legacy IDirectSoundBuffer interface.
void PatchDirectSoundBuffer(LPDIRECTSOUNDBUFFER buffer);

ULONG STDMETHODCALLTYPE HookDirectSound8Release(LPDIRECTSOUND8 self) {
    using Fn = ULONG(STDMETHODCALLTYPE*)(LPDIRECTSOUND8);
    Fn fn = OriginalComMethod<Fn>(self, 2);
    const ULONG references = fn ? fn(self) : 0;
    if (references == 0) RemoveComVtableHook(self);
    return references;
}

HRESULT STDMETHODCALLTYPE HookDirectSound8CreateSoundBuffer(LPDIRECTSOUND8 self,
    LPCDSBUFFERDESC description, LPDIRECTSOUNDBUFFER* output, LPUNKNOWN outer) {
    using Fn = HRESULT(STDMETHODCALLTYPE*)(LPDIRECTSOUND8, LPCDSBUFFERDESC,
        LPDIRECTSOUNDBUFFER*, LPUNKNOWN);
    Fn fn = OriginalComMethod<Fn>(self, 3);
    const HRESULT result = fn ? fn(self, description, output, outer) : E_FAIL;
    if (SUCCEEDED(result) && output && *output) PatchDirectSoundBuffer(*output);

    if (g_captureAudio) {
        const WAVEFORMATEX* format = description ? description->lpwfxFormat : nullptr;
        Emit("audio_directsound_create_buffer",
            "{\"flags\":" + U64(description ? description->dwFlags : 0) +
            ",\"bufferBytes\":" + U64(description ? description->dwBufferBytes : 0) +
            ",\"sampleRate\":" + U64(format ? format->nSamplesPerSec : 0) +
            ",\"channels\":" + U64(format ? format->nChannels : 0) +
            ",\"bitsPerSample\":" + U64(format ? format->wBitsPerSample : 0) +
            ",\"buffer\":" + (output && *output ? JsonQuote(Hex(reinterpret_cast<uintptr_t>(*output))) : "null") +
            ",\"result\":" + JsonQuote(Hex(static_cast<unsigned long>(result))) + "}");
    }
    return result;
}

void PatchDirectSound8(LPDIRECTSOUND8 sound) {
    InstallComVtableHook(sound, 12, {
        {2, reinterpret_cast<void*>(HookDirectSound8Release)},
        {3, reinterpret_cast<void*>(HookDirectSound8CreateSoundBuffer)}
    });
}

ULONG STDMETHODCALLTYPE HookDirectSoundBufferRelease(LPDIRECTSOUNDBUFFER self) {
    using Fn = ULONG(STDMETHODCALLTYPE*)(LPDIRECTSOUNDBUFFER);
    Fn fn = OriginalComMethod<Fn>(self, 2);
    const ULONG references = fn ? fn(self) : 0;
    if (references == 0) RemoveComVtableHook(self);
    return references;
}

HRESULT STDMETHODCALLTYPE HookDirectSoundBufferGetCurrentPosition(LPDIRECTSOUNDBUFFER self,
    LPDWORD playCursor, LPDWORD writeCursor) {
    using Fn = HRESULT(STDMETHODCALLTYPE*)(LPDIRECTSOUNDBUFFER, LPDWORD, LPDWORD);
    Fn fn = OriginalComMethod<Fn>(self, 4);
    const HRESULT result = fn ? fn(self, playCursor, writeCursor) : E_FAIL;
    if (g_captureAudio) Emit("audio_directsound_buffer_position",
        "{\"playCursor\":" + (SUCCEEDED(result) && playCursor ? U64(*playCursor) : "null") +
        ",\"writeCursor\":" + (SUCCEEDED(result) && writeCursor ? U64(*writeCursor) : "null") +
        ",\"result\":" + JsonQuote(Hex(static_cast<unsigned long>(result))) + "}");
    return result;
}

HRESULT STDMETHODCALLTYPE HookDirectSoundBufferLock(LPDIRECTSOUNDBUFFER self,
    DWORD offset, DWORD bytes, LPVOID* audio1, LPDWORD audioBytes1,
    LPVOID* audio2, LPDWORD audioBytes2, DWORD flags) {
    using Fn = HRESULT(STDMETHODCALLTYPE*)(LPDIRECTSOUNDBUFFER, DWORD, DWORD,
        LPVOID*, LPDWORD, LPVOID*, LPDWORD, DWORD);
    Fn fn = OriginalComMethod<Fn>(self, 11);
    const HRESULT result = fn ? fn(self, offset, bytes, audio1, audioBytes1,
        audio2, audioBytes2, flags) : E_FAIL;
    if (g_captureAudio) Emit("audio_directsound_buffer_lock",
        "{\"offset\":" + U64(offset) + ",\"bytesRequested\":" + U64(bytes) +
        ",\"bytesRegion1\":" + (SUCCEEDED(result) && audioBytes1 ? U64(*audioBytes1) : "null") +
        ",\"bytesRegion2\":" + (SUCCEEDED(result) && audioBytes2 ? U64(*audioBytes2) : "null") +
        ",\"flags\":" + JsonQuote(Hex(flags)) +
        ",\"result\":" + JsonQuote(Hex(static_cast<unsigned long>(result))) + "}");
    return result;
}

HRESULT STDMETHODCALLTYPE HookDirectSoundBufferPlay(LPDIRECTSOUNDBUFFER self,
    DWORD reserved1, DWORD reserved2, DWORD flags) {
    using Fn = HRESULT(STDMETHODCALLTYPE*)(LPDIRECTSOUNDBUFFER, DWORD, DWORD, DWORD);
    Fn fn = OriginalComMethod<Fn>(self, 12);
    const HRESULT result = fn ? fn(self, reserved1, reserved2, flags) : E_FAIL;
    if (g_captureAudio) Emit("audio_directsound_buffer_play",
        "{\"flags\":" + JsonQuote(Hex(flags)) +
        ",\"result\":" + JsonQuote(Hex(static_cast<unsigned long>(result))) + "}");
    return result;
}

HRESULT STDMETHODCALLTYPE HookDirectSoundBufferSetCurrentPosition(LPDIRECTSOUNDBUFFER self,
    DWORD position) {
    using Fn = HRESULT(STDMETHODCALLTYPE*)(LPDIRECTSOUNDBUFFER, DWORD);
    Fn fn = OriginalComMethod<Fn>(self, 13);
    const HRESULT result = fn ? fn(self, position) : E_FAIL;
    if (g_captureAudio) Emit("audio_directsound_buffer_seek",
        "{\"position\":" + U64(position) +
        ",\"result\":" + JsonQuote(Hex(static_cast<unsigned long>(result))) + "}");
    return result;
}

HRESULT STDMETHODCALLTYPE HookDirectSoundBufferSetFormat(LPDIRECTSOUNDBUFFER self,
    LPCWAVEFORMATEX format) {
    using Fn = HRESULT(STDMETHODCALLTYPE*)(LPDIRECTSOUNDBUFFER, LPCWAVEFORMATEX);
    Fn fn = OriginalComMethod<Fn>(self, 14);
    const HRESULT result = fn ? fn(self, format) : E_FAIL;
    if (g_captureAudio) Emit("audio_directsound_buffer_format",
        "{\"sampleRate\":" + U64(format ? format->nSamplesPerSec : 0) +
        ",\"channels\":" + U64(format ? format->nChannels : 0) +
        ",\"bitsPerSample\":" + U64(format ? format->wBitsPerSample : 0) +
        ",\"result\":" + JsonQuote(Hex(static_cast<unsigned long>(result))) + "}");
    return result;
}

HRESULT STDMETHODCALLTYPE HookDirectSoundBufferSetVolume(LPDIRECTSOUNDBUFFER self, LONG volume) {
    using Fn = HRESULT(STDMETHODCALLTYPE*)(LPDIRECTSOUNDBUFFER, LONG);
    Fn fn = OriginalComMethod<Fn>(self, 15);
    const HRESULT result = fn ? fn(self, volume) : E_FAIL;
    if (g_captureAudio) Emit("audio_directsound_buffer_volume",
        "{\"volume\":" + to_string(volume) +
        ",\"result\":" + JsonQuote(Hex(static_cast<unsigned long>(result))) + "}");
    return result;
}

HRESULT STDMETHODCALLTYPE HookDirectSoundBufferSetPan(LPDIRECTSOUNDBUFFER self, LONG pan) {
    using Fn = HRESULT(STDMETHODCALLTYPE*)(LPDIRECTSOUNDBUFFER, LONG);
    Fn fn = OriginalComMethod<Fn>(self, 16);
    const HRESULT result = fn ? fn(self, pan) : E_FAIL;
    if (g_captureAudio) Emit("audio_directsound_buffer_pan",
        "{\"pan\":" + to_string(pan) +
        ",\"result\":" + JsonQuote(Hex(static_cast<unsigned long>(result))) + "}");
    return result;
}

HRESULT STDMETHODCALLTYPE HookDirectSoundBufferSetFrequency(LPDIRECTSOUNDBUFFER self,
    DWORD frequency) {
    using Fn = HRESULT(STDMETHODCALLTYPE*)(LPDIRECTSOUNDBUFFER, DWORD);
    Fn fn = OriginalComMethod<Fn>(self, 17);
    const HRESULT result = fn ? fn(self, frequency) : E_FAIL;
    if (g_captureAudio) Emit("audio_directsound_buffer_frequency",
        "{\"frequency\":" + U64(frequency) +
        ",\"result\":" + JsonQuote(Hex(static_cast<unsigned long>(result))) + "}");
    return result;
}

HRESULT STDMETHODCALLTYPE HookDirectSoundBufferStop(LPDIRECTSOUNDBUFFER self) {
    using Fn = HRESULT(STDMETHODCALLTYPE*)(LPDIRECTSOUNDBUFFER);
    Fn fn = OriginalComMethod<Fn>(self, 18);
    const HRESULT result = fn ? fn(self) : E_FAIL;
    if (g_captureAudio) Emit("audio_directsound_buffer_stop",
        "{\"result\":" + JsonQuote(Hex(static_cast<unsigned long>(result))) + "}");
    return result;
}

HRESULT STDMETHODCALLTYPE HookDirectSoundBufferUnlock(LPDIRECTSOUNDBUFFER self,
    LPVOID audio1, DWORD audioBytes1, LPVOID audio2, DWORD audioBytes2) {
    using Fn = HRESULT(STDMETHODCALLTYPE*)(LPDIRECTSOUNDBUFFER, LPVOID, DWORD, LPVOID, DWORD);
    Fn fn = OriginalComMethod<Fn>(self, 19);
    const HRESULT result = fn ? fn(self, audio1, audioBytes1, audio2, audioBytes2) : E_FAIL;
    if (g_captureAudio) Emit("audio_directsound_buffer_unlock",
        "{\"bytesRegion1\":" + U64(audioBytes1) + ",\"bytesRegion2\":" + U64(audioBytes2) +
        ",\"result\":" + JsonQuote(Hex(static_cast<unsigned long>(result))) + "}");
    return result;
}

HRESULT STDMETHODCALLTYPE HookDirectSoundBufferRestore(LPDIRECTSOUNDBUFFER self) {
    using Fn = HRESULT(STDMETHODCALLTYPE*)(LPDIRECTSOUNDBUFFER);
    Fn fn = OriginalComMethod<Fn>(self, 20);
    const HRESULT result = fn ? fn(self) : E_FAIL;
    if (g_captureAudio) Emit("audio_directsound_buffer_restore",
        "{\"result\":" + JsonQuote(Hex(static_cast<unsigned long>(result))) + "}");
    return result;
}

void PatchDirectSoundBuffer(LPDIRECTSOUNDBUFFER buffer) {
    InstallComVtableHook(buffer, 21, {
        {2, reinterpret_cast<void*>(HookDirectSoundBufferRelease)},
        {4, reinterpret_cast<void*>(HookDirectSoundBufferGetCurrentPosition)},
        {11, reinterpret_cast<void*>(HookDirectSoundBufferLock)},
        {12, reinterpret_cast<void*>(HookDirectSoundBufferPlay)},
        {13, reinterpret_cast<void*>(HookDirectSoundBufferSetCurrentPosition)},
        {14, reinterpret_cast<void*>(HookDirectSoundBufferSetFormat)},
        {15, reinterpret_cast<void*>(HookDirectSoundBufferSetVolume)},
        {16, reinterpret_cast<void*>(HookDirectSoundBufferSetPan)},
        {17, reinterpret_cast<void*>(HookDirectSoundBufferSetFrequency)},
        {18, reinterpret_cast<void*>(HookDirectSoundBufferStop)},
        {19, reinterpret_cast<void*>(HookDirectSoundBufferUnlock)},
        {20, reinterpret_cast<void*>(HookDirectSoundBufferRestore)}
    });
}

HRESULT WINAPI HookDirectSoundCreate8(LPCGUID guid, LPDIRECTSOUND8* output, LPUNKNOWN outer) {
    DirectSoundCreate8Fn fn = g_realDirectSoundCreate8
        ? g_realDirectSoundCreate8 : RealDsoundOrdinal<DirectSoundCreate8Fn>(11);
    const HRESULT result = fn ? fn(guid, output, outer) : E_FAIL;
    if (SUCCEEDED(result) && output && *output) PatchDirectSound8(*output);
    if (g_captureAudio) Emit("audio_directsound_create8",
        "{\"guid\":" + (guid ? JsonQuote(Hex(guid->Data1)) : "null") +
        ",\"interface\":" + (output && *output ? JsonQuote(Hex(reinterpret_cast<uintptr_t>(*output))) : "null") +
        ",\"result\":" + JsonQuote(Hex(static_cast<unsigned long>(result))) + "}");
    return result;
}

// DirectDraw 7: record surface creation and the principal frame/pixel operations.
void PatchDirectDrawSurface7(LPDIRECTDRAWSURFACE7 surface);

ULONG STDMETHODCALLTYPE HookDirectDraw7Release(LPDIRECTDRAW7 self) {
    using Fn = ULONG(STDMETHODCALLTYPE*)(LPDIRECTDRAW7);
    Fn fn = OriginalComMethod<Fn>(self, 2);
    const ULONG references = fn ? fn(self) : 0;
    if (references == 0) RemoveComVtableHook(self);
    return references;
}

HRESULT STDMETHODCALLTYPE HookDirectDraw7CreateSurface(LPDIRECTDRAW7 self,
    LPDDSURFACEDESC2 description, LPDIRECTDRAWSURFACE7* output, IUnknown* outer) {
    using Fn = HRESULT(STDMETHODCALLTYPE*)(LPDIRECTDRAW7, LPDDSURFACEDESC2,
        LPDIRECTDRAWSURFACE7*, IUnknown*);
    Fn fn = OriginalComMethod<Fn>(self, 6);
    const HRESULT result = fn ? fn(self, description, output, outer) : DDERR_GENERIC;
    if (SUCCEEDED(result) && output && *output) PatchDirectDrawSurface7(*output);
    if (g_captureDirectDraw) Emit("graphics_directdraw_create_surface",
        "{\"width\":" + U64(description ? description->dwWidth : 0) +
        ",\"height\":" + U64(description ? description->dwHeight : 0) +
        ",\"flags\":" + JsonQuote(Hex(description ? description->dwFlags : 0)) +
        ",\"surfaceCaps\":" + JsonQuote(Hex(description ? description->ddsCaps.dwCaps : 0)) +
        ",\"bitCount\":" + U64(description ? description->ddpfPixelFormat.dwRGBBitCount : 0) +
        ",\"surface\":" + (output && *output ? JsonQuote(Hex(reinterpret_cast<uintptr_t>(*output))) : "null") +
        ",\"result\":" + JsonQuote(Hex(static_cast<unsigned long>(result))) + "}");
    return result;
}

HRESULT STDMETHODCALLTYPE HookDirectDraw7SetCooperativeLevel(LPDIRECTDRAW7 self,
    HWND window, DWORD flags) {
    using Fn = HRESULT(STDMETHODCALLTYPE*)(LPDIRECTDRAW7, HWND, DWORD);
    Fn fn = OriginalComMethod<Fn>(self, 20);
    const HRESULT result = fn ? fn(self, window, flags) : DDERR_GENERIC;
    if (g_captureDirectDraw) Emit("graphics_directdraw_cooperative_level",
        "{\"window\":" + JsonQuote(Hex(reinterpret_cast<uintptr_t>(window))) +
        ",\"flags\":" + JsonQuote(Hex(flags)) +
        ",\"result\":" + JsonQuote(Hex(static_cast<unsigned long>(result))) + "}");
    return result;
}

HRESULT STDMETHODCALLTYPE HookDirectDraw7SetDisplayMode(LPDIRECTDRAW7 self,
    DWORD width, DWORD height, DWORD bitsPerPixel, DWORD refreshRate, DWORD flags) {
    using Fn = HRESULT(STDMETHODCALLTYPE*)(LPDIRECTDRAW7, DWORD, DWORD, DWORD, DWORD, DWORD);
    Fn fn = OriginalComMethod<Fn>(self, 21);
    const HRESULT result = fn ? fn(self, width, height, bitsPerPixel, refreshRate, flags) : DDERR_GENERIC;
    if (g_captureDirectDraw) Emit("graphics_directdraw_display_mode",
        "{\"width\":" + U64(width) + ",\"height\":" + U64(height) +
        ",\"bitsPerPixel\":" + U64(bitsPerPixel) + ",\"refreshRate\":" + U64(refreshRate) +
        ",\"flags\":" + JsonQuote(Hex(flags)) +
        ",\"result\":" + JsonQuote(Hex(static_cast<unsigned long>(result))) + "}");
    return result;
}

void PatchDirectDraw7(LPDIRECTDRAW7 directDraw) {
    InstallComVtableHook(directDraw, 30, {
        {2, reinterpret_cast<void*>(HookDirectDraw7Release)},
        {6, reinterpret_cast<void*>(HookDirectDraw7CreateSurface)},
        {20, reinterpret_cast<void*>(HookDirectDraw7SetCooperativeLevel)},
        {21, reinterpret_cast<void*>(HookDirectDraw7SetDisplayMode)}
    });
}

ULONG STDMETHODCALLTYPE HookDirectDrawSurface7Release(LPDIRECTDRAWSURFACE7 self) {
    using Fn = ULONG(STDMETHODCALLTYPE*)(LPDIRECTDRAWSURFACE7);
    Fn fn = OriginalComMethod<Fn>(self, 2);
    const ULONG references = fn ? fn(self) : 0;
    if (references == 0) RemoveComVtableHook(self);
    return references;
}

HRESULT STDMETHODCALLTYPE HookDirectDrawSurface7Blt(LPDIRECTDRAWSURFACE7 self,
    LPRECT destination, LPDIRECTDRAWSURFACE7 source, LPRECT sourceRect,
    DWORD flags, LPDDBLTFX effects) {
    using Fn = HRESULT(STDMETHODCALLTYPE*)(LPDIRECTDRAWSURFACE7, LPRECT,
        LPDIRECTDRAWSURFACE7, LPRECT, DWORD, LPDDBLTFX);
    Fn fn = OriginalComMethod<Fn>(self, 5);
    const HRESULT result = fn ? fn(self, destination, source, sourceRect, flags, effects) : DDERR_GENERIC;
    if (g_captureDirectDraw) Emit("graphics_directdraw_blt",
        "{\"destination\":" + RectJson(destination) +
        ",\"sourceRect\":" + RectJson(sourceRect) +
        ",\"sourceSurface\":" + (source ? JsonQuote(Hex(reinterpret_cast<uintptr_t>(source))) : "null") +
        ",\"flags\":" + JsonQuote(Hex(flags)) +
        ",\"result\":" + JsonQuote(Hex(static_cast<unsigned long>(result))) + "}");
    return result;
}

HRESULT STDMETHODCALLTYPE HookDirectDrawSurface7Flip(LPDIRECTDRAWSURFACE7 self,
    LPDIRECTDRAWSURFACE7 target, DWORD flags) {
    using Fn = HRESULT(STDMETHODCALLTYPE*)(LPDIRECTDRAWSURFACE7, LPDIRECTDRAWSURFACE7, DWORD);
    Fn fn = OriginalComMethod<Fn>(self, 11);
    const HRESULT result = fn ? fn(self, target, flags) : DDERR_GENERIC;
    if (g_captureDirectDraw) Emit("graphics_directdraw_flip",
        "{\"target\":" + (target ? JsonQuote(Hex(reinterpret_cast<uintptr_t>(target))) : "null") +
        ",\"flags\":" + JsonQuote(Hex(flags)) +
        ",\"result\":" + JsonQuote(Hex(static_cast<unsigned long>(result))) + "}");
    return result;
}

HRESULT STDMETHODCALLTYPE HookDirectDrawSurface7Lock(LPDIRECTDRAWSURFACE7 self,
    LPRECT rect, LPDDSURFACEDESC2 description, DWORD flags, HANDLE event) {
    using Fn = HRESULT(STDMETHODCALLTYPE*)(LPDIRECTDRAWSURFACE7, LPRECT,
        LPDDSURFACEDESC2, DWORD, HANDLE);
    Fn fn = OriginalComMethod<Fn>(self, 25);
    const HRESULT result = fn ? fn(self, rect, description, flags, event) : DDERR_GENERIC;
    if (g_captureDirectDraw) Emit("graphics_directdraw_lock",
        "{\"rect\":" + RectJson(rect) +
        ",\"width\":" + U64(SUCCEEDED(result) && description ? description->dwWidth : 0) +
        ",\"height\":" + U64(SUCCEEDED(result) && description ? description->dwHeight : 0) +
        ",\"pitch\":" + to_string(SUCCEEDED(result) && description ? description->lPitch : 0) +
        ",\"bitCount\":" + U64(SUCCEEDED(result) && description ? description->ddpfPixelFormat.dwRGBBitCount : 0) +
        ",\"flags\":" + JsonQuote(Hex(flags)) +
        ",\"result\":" + JsonQuote(Hex(static_cast<unsigned long>(result))) + "}");
    return result;
}

HRESULT STDMETHODCALLTYPE HookDirectDrawSurface7Unlock(LPDIRECTDRAWSURFACE7 self, LPRECT rect) {
    using Fn = HRESULT(STDMETHODCALLTYPE*)(LPDIRECTDRAWSURFACE7, LPRECT);
    Fn fn = OriginalComMethod<Fn>(self, 32);
    const HRESULT result = fn ? fn(self, rect) : DDERR_GENERIC;
    if (g_captureDirectDraw) Emit("graphics_directdraw_unlock",
        "{\"rect\":" + RectJson(rect) +
        ",\"result\":" + JsonQuote(Hex(static_cast<unsigned long>(result))) + "}");
    return result;
}

HRESULT STDMETHODCALLTYPE HookDirectDrawSurface7GetDC(LPDIRECTDRAWSURFACE7 self, HDC* dc) {
    using Fn = HRESULT(STDMETHODCALLTYPE*)(LPDIRECTDRAWSURFACE7, HDC*);
    Fn fn = OriginalComMethod<Fn>(self, 17);
    const HRESULT result = fn ? fn(self, dc) : DDERR_GENERIC;
    if (g_captureDirectDraw) Emit("graphics_directdraw_get_dc",
        "{\"dc\":" + (SUCCEEDED(result) && dc && *dc ? JsonQuote(Hex(reinterpret_cast<uintptr_t>(*dc))) : "null") +
        ",\"result\":" + JsonQuote(Hex(static_cast<unsigned long>(result))) + "}");
    return result;
}

HRESULT STDMETHODCALLTYPE HookDirectDrawSurface7ReleaseDC(LPDIRECTDRAWSURFACE7 self, HDC dc) {
    using Fn = HRESULT(STDMETHODCALLTYPE*)(LPDIRECTDRAWSURFACE7, HDC);
    Fn fn = OriginalComMethod<Fn>(self, 26);
    const HRESULT result = fn ? fn(self, dc) : DDERR_GENERIC;
    if (g_captureDirectDraw) Emit("graphics_directdraw_release_dc",
        "{\"dc\":" + JsonQuote(Hex(reinterpret_cast<uintptr_t>(dc))) +
        ",\"result\":" + JsonQuote(Hex(static_cast<unsigned long>(result))) + "}");
    return result;
}

HRESULT STDMETHODCALLTYPE HookDirectDrawSurface7IsLost(LPDIRECTDRAWSURFACE7 self) {
    using Fn = HRESULT(STDMETHODCALLTYPE*)(LPDIRECTDRAWSURFACE7);
    Fn fn = OriginalComMethod<Fn>(self, 24);
    const HRESULT result = fn ? fn(self) : DDERR_GENERIC;
    if (g_captureDirectDraw) Emit("graphics_directdraw_is_lost",
        "{\"result\":" + JsonQuote(Hex(static_cast<unsigned long>(result))) + "}");
    return result;
}

HRESULT STDMETHODCALLTYPE HookDirectDrawSurface7Restore(LPDIRECTDRAWSURFACE7 self) {
    using Fn = HRESULT(STDMETHODCALLTYPE*)(LPDIRECTDRAWSURFACE7);
    Fn fn = OriginalComMethod<Fn>(self, 27);
    const HRESULT result = fn ? fn(self) : DDERR_GENERIC;
    if (g_captureDirectDraw) Emit("graphics_directdraw_restore",
        "{\"result\":" + JsonQuote(Hex(static_cast<unsigned long>(result))) + "}");
    return result;
}

void PatchDirectDrawSurface7(LPDIRECTDRAWSURFACE7 surface) {
    InstallComVtableHook(surface, 49, {
        {2, reinterpret_cast<void*>(HookDirectDrawSurface7Release)},
        {5, reinterpret_cast<void*>(HookDirectDrawSurface7Blt)},
        {11, reinterpret_cast<void*>(HookDirectDrawSurface7Flip)},
        {17, reinterpret_cast<void*>(HookDirectDrawSurface7GetDC)},
        {24, reinterpret_cast<void*>(HookDirectDrawSurface7IsLost)},
        {25, reinterpret_cast<void*>(HookDirectDrawSurface7Lock)},
        {26, reinterpret_cast<void*>(HookDirectDrawSurface7ReleaseDC)},
        {27, reinterpret_cast<void*>(HookDirectDrawSurface7Restore)},
        {32, reinterpret_cast<void*>(HookDirectDrawSurface7Unlock)}
    });
}

HRESULT WINAPI HookDirectDrawCreateEx(GUID* guid, LPVOID* output,
    REFIID interfaceId, IUnknown* outer) {
    auto fn = g_realDirectDrawCreateEx
        ? g_realDirectDrawCreateEx : RealDdraw<DirectDrawCreateExFn>("DirectDrawCreateEx");
    const HRESULT result = fn ? fn(guid, output, interfaceId, outer) : DDERR_GENERIC;
    const bool isDirectDraw7 = IsEqualIID(interfaceId, IID_IDirectDraw7) != FALSE;
    if (g_captureDirectDraw && SUCCEEDED(result) && output && *output && isDirectDraw7)
        PatchDirectDraw7(reinterpret_cast<LPDIRECTDRAW7>(*output));
    if (g_captureDirectDraw) Emit("graphics_directdraw_create_ex",
        "{\"guid\":" + (guid ? JsonQuote(Hex(guid->Data1)) : "null") +
        ",\"interfaceIdData1\":" + U64(interfaceId.Data1) +
        ",\"interfaceVersion\":" + JsonQuote(isDirectDraw7 ? "IDirectDraw7" : "other") +
        ",\"interface\":" + (output && *output ? JsonQuote(Hex(reinterpret_cast<uintptr_t>(*output))) : "null") +
        ",\"result\":" + JsonQuote(Hex(static_cast<unsigned long>(result))) + "}");
    return result;
}

// WinMM mixer APIs are separate from DirectSound and are traced independently.
MMRESULT WINAPI HookMixerOpen(LPHMIXER mixer, UINT device, DWORD_PTR callback,
    DWORD_PTR instance, DWORD flags) {
    auto fn = RealWinmm<MixerOpenFn>("mixerOpen");
    const MMRESULT result = fn ? fn(mixer, device, callback, instance, flags) : MMSYSERR_ERROR;
    if (g_captureAudio) Emit("audio_mixer_open",
        "{\"device\":" + U64(device) +
        ",\"mixerHandle\":" + (result == MMSYSERR_NOERROR && mixer
            ? JsonQuote(Hex(reinterpret_cast<uintptr_t>(*mixer))) : "null") +
        ",\"flags\":" + JsonQuote(Hex(flags)) + ",\"resultCode\":" + U64(result) + "}");
    return result;
}

MMRESULT WINAPI HookMixerClose(HMIXER mixer) {
    auto fn = RealWinmm<MixerCloseFn>("mixerClose");
    const MMRESULT result = fn ? fn(mixer) : MMSYSERR_ERROR;
    if (g_captureAudio) Emit("audio_mixer_close",
        "{\"mixerHandle\":" + JsonQuote(Hex(reinterpret_cast<uintptr_t>(mixer))) +
        ",\"resultCode\":" + U64(result) + "}");
    return result;
}

UINT WINAPI HookMixerGetNumDevs() {
    auto fn = RealWinmm<MixerGetNumDevsFn>("mixerGetNumDevs");
    const UINT count = fn ? fn() : 0;
    if (g_captureAudio) Emit("audio_mixer_device_count", "{\"count\":" + U64(count) + "}");
    return count;
}

MMRESULT WINAPI HookMixerGetDevCapsA(UINT_PTR device, LPMIXERCAPSA caps, UINT size) {
    auto fn = RealWinmm<MixerGetDevCapsAFn>("mixerGetDevCapsA");
    const MMRESULT result = fn ? fn(device, caps, size) : MMSYSERR_ERROR;
    if (g_captureAudio) Emit("audio_mixer_device_caps",
        "{\"device\":" + U64(device) +
        ",\"name\":" + (result == MMSYSERR_NOERROR && caps ? JsonQuote(AnsiToUtf8(caps->szPname)) : "null") +
        ",\"destinations\":" + U64(result == MMSYSERR_NOERROR && caps ? caps->cDestinations : 0) +
        ",\"resultCode\":" + U64(result) + "}");
    return result;
}

MMRESULT WINAPI HookMixerGetLineInfoA(HMIXEROBJ object, LPMIXERLINEA line, DWORD flags) {
    auto fn = RealWinmm<MixerGetLineInfoAFn>("mixerGetLineInfoA");
    const MMRESULT result = fn ? fn(object, line, flags) : MMSYSERR_ERROR;
    if (g_captureAudio) Emit("audio_mixer_line_info",
        "{\"flags\":" + JsonQuote(Hex(flags)) +
        ",\"lineId\":" + U64(result == MMSYSERR_NOERROR && line ? line->dwLineID : 0) +
        ",\"componentType\":" + U64(result == MMSYSERR_NOERROR && line ? line->dwComponentType : 0) +
        ",\"channels\":" + U64(result == MMSYSERR_NOERROR && line ? line->cChannels : 0) +
        ",\"name\":" + (result == MMSYSERR_NOERROR && line ? JsonQuote(AnsiToUtf8(line->szName)) : "null") +
        ",\"resultCode\":" + U64(result) + "}");
    return result;
}

MMRESULT WINAPI HookMixerGetLineControlsA(HMIXEROBJ object,
    LPMIXERLINECONTROLSA controls, DWORD flags) {
    auto fn = RealWinmm<MixerGetLineControlsAFn>("mixerGetLineControlsA");
    const MMRESULT result = fn ? fn(object, controls, flags) : MMSYSERR_ERROR;
    if (g_captureAudio) Emit("audio_mixer_line_controls",
        "{\"flags\":" + JsonQuote(Hex(flags)) +
        ",\"lineId\":" + U64(controls ? controls->dwLineID : 0) +
        ",\"controlType\":" + U64(controls ? controls->dwControlType : 0) +
        ",\"controlCount\":" + U64(controls ? controls->cControls : 0) +
        ",\"resultCode\":" + U64(result) + "}");
    return result;
}

MMRESULT WINAPI HookMixerGetControlDetailsA(HMIXEROBJ object,
    LPMIXERCONTROLDETAILS details, DWORD flags) {
    auto fn = RealWinmm<MixerGetControlDetailsAFn>("mixerGetControlDetailsA");
    const MMRESULT result = fn ? fn(object, details, flags) : MMSYSERR_ERROR;
    if (g_captureAudio) Emit("audio_mixer_control_details",
        "{\"flags\":" + JsonQuote(Hex(flags)) +
        ",\"controlId\":" + U64(details ? details->dwControlID : 0) +
        ",\"channels\":" + U64(details ? details->cChannels : 0) +
        ",\"multipleItems\":" + U64(details ? details->cMultipleItems : 0) +
        ",\"detailBytes\":" + U64(details ? details->cbDetails : 0) +
        ",\"resultCode\":" + U64(result) + "}");
    return result;
}

MMRESULT WINAPI HookMixerSetControlDetails(HMIXEROBJ object,
    LPMIXERCONTROLDETAILS details, DWORD flags) {
    auto fn = RealWinmm<MixerSetControlDetailsFn>("mixerSetControlDetails");
    const MMRESULT result = fn ? fn(object, details, flags) : MMSYSERR_ERROR;
    if (g_captureAudio) Emit("audio_mixer_set_control_details",
        "{\"flags\":" + JsonQuote(Hex(flags)) +
        ",\"controlId\":" + U64(details ? details->dwControlID : 0) +
        ",\"channels\":" + U64(details ? details->cChannels : 0) +
        ",\"multipleItems\":" + U64(details ? details->cMultipleItems : 0) +
        ",\"detailBytes\":" + U64(details ? details->cbDetails : 0) +
        ",\"resultCode\":" + U64(result) + "}");
    return result;
}

extern "C" MMRESULT WINAPI Trace_mixerOpen(LPHMIXER h, UINT d, DWORD_PTR c,
    DWORD_PTR i, DWORD f) { return HookMixerOpen(h, d, c, i, f); }
extern "C" MMRESULT WINAPI Trace_mixerClose(HMIXER h) { return HookMixerClose(h); }
extern "C" UINT WINAPI Trace_mixerGetNumDevs() { return HookMixerGetNumDevs(); }
extern "C" MMRESULT WINAPI Trace_mixerGetDevCapsA(UINT_PTR d, LPMIXERCAPSA c, UINT s) {
    return HookMixerGetDevCapsA(d, c, s);
}
extern "C" MMRESULT WINAPI Trace_mixerGetLineInfoA(HMIXEROBJ o, LPMIXERLINEA l, DWORD f) {
    return HookMixerGetLineInfoA(o, l, f);
}
extern "C" MMRESULT WINAPI Trace_mixerGetLineControlsA(HMIXEROBJ o, LPMIXERLINECONTROLSA c, DWORD f) {
    return HookMixerGetLineControlsA(o, c, f);
}
extern "C" MMRESULT WINAPI Trace_mixerGetControlDetailsA(HMIXEROBJ o, LPMIXERCONTROLDETAILS d, DWORD f) {
    return HookMixerGetControlDetailsA(o, d, f);
}
extern "C" MMRESULT WINAPI Trace_mixerSetControlDetails(HMIXEROBJ o, LPMIXERCONTROLDETAILS d, DWORD f) {
    return HookMixerSetControlDetails(o, d, f);
}

#if defined(_M_X64)
#pragma comment(linker, "/EXPORT:mixerOpen=Trace_mixerOpen")
#pragma comment(linker, "/EXPORT:mixerClose=Trace_mixerClose")
#pragma comment(linker, "/EXPORT:mixerGetNumDevs=Trace_mixerGetNumDevs")
#pragma comment(linker, "/EXPORT:mixerGetDevCapsA=Trace_mixerGetDevCapsA")
#pragma comment(linker, "/EXPORT:mixerGetLineInfoA=Trace_mixerGetLineInfoA")
#pragma comment(linker, "/EXPORT:mixerGetLineControlsA=Trace_mixerGetLineControlsA")
#pragma comment(linker, "/EXPORT:mixerGetControlDetailsA=Trace_mixerGetControlDetailsA")
#pragma comment(linker, "/EXPORT:mixerSetControlDetails=Trace_mixerSetControlDetails")
#endif
