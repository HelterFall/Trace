static const char* const kForwardedWinmmNames[] = {
    "mciExecute",
    "CloseDriver",
    "DefDriverProc",
    "DriverCallback",
    "DrvGetModuleHandle",
    "GetDriverModuleHandle",
    "MigrateAllDrivers",
    "MigrateSoundEvents",
    "NotifyCallbackData",
    "OpenDriver",
    "SendDriverMessage",
    "WOW32DriverCallback",
    "WOW32ResolveMultiMediaHandle",
    "WOWAppExit",
    "WinmmLogoff",
    "WinmmLogon",
    "aux32Message",
    "auxGetDevCapsA",
    "auxGetDevCapsW",
    "auxGetNumDevs",
    "auxGetVolume",
    "auxOutMessage",
    "auxSetVolume",
    "gfxAddGfx",
    "gfxBatchChange",
    "gfxCreateGfxFactoriesList",
    "gfxCreateZoneFactoriesList",
    "gfxDestroyDeviceInterfaceList",
    "gfxEnumerateGfxs",
    "gfxLogoff",
    "gfxLogon",
    "gfxModifyGfx",
    "gfxOpenGfx",
    "gfxRemoveGfx",
    "joy32Message",
    "joyConfigChanged",
    "joyGetDevCapsA",
    "joyGetDevCapsW",
    "joyGetNumDevs",
    "joyGetPos",
    "joyGetPosEx",
    "joyGetThreshold",
    "joyReleaseCapture",
    "joySetCapture",
    "joySetThreshold",
    "mci32Message",
    "mciDriverNotify",
    "mciDriverYield",
    "mciFreeCommandResource",
    "mciGetCreatorTask",
    "mciGetDeviceIDA",
    "mciGetDeviceIDFromElementIDA",
    "mciGetDeviceIDFromElementIDW",
    "mciGetDeviceIDW",
    "mciGetDriverData",
    "mciGetErrorStringA",
    "mciGetErrorStringW",
    "mciGetYieldProc",
    "mciLoadCommandResource",
    "mciSendCommandW",
    "mciSetDriverData",
    "mciSetYieldProc",
    "mid32Message",
    "midiConnect",
    "midiDisconnect",
    "midiInAddBuffer",
    "midiInClose",
    "midiInGetDevCapsA",
    "midiInGetDevCapsW",
    "midiInGetErrorTextA",
    "midiInGetErrorTextW",
    "midiInGetID",
    "midiInGetNumDevs",
    "midiInMessage",
    "midiInOpen",
    "midiInPrepareHeader",
    "midiInReset",
    "midiInStart",
    "midiInStop",
    "midiInUnprepareHeader",
    "midiOutCacheDrumPatches",
    "midiOutCachePatches",
    "midiOutClose",
    "midiOutGetDevCapsA",
    "midiOutGetDevCapsW",
    "midiOutGetErrorTextA",
    "midiOutGetErrorTextW",
    "midiOutGetID",
    "midiOutGetNumDevs",
    "midiOutGetVolume",
    "midiOutLongMsg",
    "midiOutMessage",
    "midiOutOpen",
    "midiOutPrepareHeader",
    "midiOutReset",
    "midiOutSetVolume",
    "midiOutShortMsg",
    "midiOutUnprepareHeader",
    "midiStreamClose",
    "midiStreamOpen",
    "midiStreamOut",
    "midiStreamPause",
    "midiStreamPosition",
    "midiStreamProperty",
    "midiStreamRestart",
    "midiStreamStop",
    "mixerClose",
    "mixerGetControlDetailsA",
    "mixerGetControlDetailsW",
    "mixerGetDevCapsA",
    "mixerGetDevCapsW",
    "mixerGetID",
    "mixerGetLineControlsA",
    "mixerGetLineControlsW",
    "mixerGetLineInfoA",
    "mixerGetLineInfoW",
    "mixerGetNumDevs",
    "mixerMessage",
    "mixerOpen",
    "mixerSetControlDetails",
    "mmDrvInstall",
    "mmGetCurrentTask",
    "mmTaskBlock",
    "mmTaskCreate",
    "mmTaskSignal",
    "mmTaskYield",
    "mmioAdvance",
    "mmioAscend",
    "mmioClose",
    "mmioCreateChunk",
    "mmioDescend",
    "mmioFlush",
    "mmioGetInfo",
    "mmioInstallIOProcA",
    "mmioInstallIOProcW",
    "mmioOpenA",
    "mmioOpenW",
    "mmioRead",
    "mmioRenameA",
    "mmioRenameW",
    "mmioSeek",
    "mmioSendMessage",
    "mmioSetBuffer",
    "mmioSetInfo",
    "mmioStringToFOURCCA",
    "mmioStringToFOURCCW",
    "mmioWrite",
    "mmsystemGetVersion",
    "mod32Message",
    "mxd32Message",
    "sndPlaySoundW",
    "tid32Message",
    "timeGetSystemTime",
    "waveInAddBuffer",
    "waveInClose",
    "waveInGetDevCapsA",
    "waveInGetDevCapsW",
    "waveInGetErrorTextA",
    "waveInGetErrorTextW",
    "waveInGetID",
    "waveInGetNumDevs",
    "waveInGetPosition",
    "waveInMessage",
    "waveInOpen",
    "waveInPrepareHeader",
    "waveInReset",
    "waveInStart",
    "waveInStop",
    "waveInUnprepareHeader",
    "winmmDbgOut",
    "winmmSetDebugLevel",
    "wid32Message",
    "wod32Message",
};

static const unsigned short kForwardedWinmmStackBytes[] = {
    4,
    12,
    20,
    28,
    4,
    4,
    0,
    0,
    0,
    12,
    16,
    0,
    0,
    0,
    0,
    0,
    0,
    12,
    12,
    0,
    8,
    16,
    8,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    4,
    12,
    12,
    0,
    8,
    8,
    8,
    4,
    16,
    8,
    0,
    12,
    4,
    4,
    4,
    4,
    8,
    8,
    4,
    4,
    12,
    12,
    8,
    12,
    16,
    8,
    12,
    0,
    12,
    12,
    12,
    4,
    12,
    12,
    12,
    12,
    8,
    0,
    16,
    20,
    12,
    4,
    4,
    4,
    12,
    16,
    16,
    4,
    12,
    12,
    12,
    12,
    8,
    0,
    8,
    12,
    16,
    20,
    12,
    4,
    8,
    8,
    12,
    4,
    24,
    12,
    4,
    12,
    12,
    4,
    4,
    4,
    12,
    12,
    12,
    12,
    12,
    12,
    12,
    12,
    12,
    0,
    16,
    20,
    12,
    0,
    0,
    4,
    12,
    4,
    0,
    12,
    12,
    8,
    12,
    16,
    8,
    12,
    12,
    12,
    12,
    12,
    12,
    16,
    16,
    12,
    16,
    16,
    12,
    8,
    8,
    12,
    0,
    0,
    0,
    8,
    0,
    8,
    12,
    4,
    12,
    12,
    12,
    12,
    8,
    0,
    12,
    16,
    24,
    12,
    4,
    4,
    4,
    12,
    0,
    0,
    0,
    0,
};

extern "C" FARPROC __cdecl TraceResolveForwardedWinmm(unsigned int index) {
    if (index >= (sizeof(kForwardedWinmmNames) / sizeof(kForwardedWinmmNames[0]))) return nullptr;
    static FARPROC cache[sizeof(kForwardedWinmmNames) / sizeof(kForwardedWinmmNames[0])] = {};
    FARPROC proc = cache[index];
    if (proc) return proc;
    HMODULE systemWinmm = GetSystemWinmmModule();
    if (!systemWinmm) return nullptr;
    proc = GetProcAddress(systemWinmm, kForwardedWinmmNames[index]);
    if (proc) InterlockedCompareExchangePointer(reinterpret_cast<PVOID volatile*>(&cache[index]), proc, nullptr);
    return cache[index];
}
extern "C" FARPROC (__cdecl *g_ForwardedWinmmResolver)(unsigned int) = &TraceResolveForwardedWinmm;

#define TRACE_DEFINE_WINMM_FORWARDER(symbol, index, popBytes) \
    extern "C" __declspec(naked) void __cdecl Fwd_##symbol(void) { \
        __asm push index \
        __asm call dword ptr [g_ForwardedWinmmResolver] \
        __asm add esp, 4 \
        __asm test eax, eax \
        __asm jnz Fwd_##symbol##_resolved \
        __asm ret popBytes \
        __asm Fwd_##symbol##_resolved: \
        __asm jmp eax \
    }


TRACE_DEFINE_WINMM_FORWARDER(mciExecute, 0, 4);
TRACE_DEFINE_WINMM_FORWARDER(CloseDriver, 1, 12);
TRACE_DEFINE_WINMM_FORWARDER(DefDriverProc, 2, 20);
TRACE_DEFINE_WINMM_FORWARDER(DriverCallback, 3, 28);
TRACE_DEFINE_WINMM_FORWARDER(DrvGetModuleHandle, 4, 4);
TRACE_DEFINE_WINMM_FORWARDER(GetDriverModuleHandle, 5, 4);
TRACE_DEFINE_WINMM_FORWARDER(MigrateAllDrivers, 6, 0);
TRACE_DEFINE_WINMM_FORWARDER(MigrateSoundEvents, 7, 0);
TRACE_DEFINE_WINMM_FORWARDER(NotifyCallbackData, 8, 0);
TRACE_DEFINE_WINMM_FORWARDER(OpenDriver, 9, 12);
TRACE_DEFINE_WINMM_FORWARDER(SendDriverMessage, 10, 16);
TRACE_DEFINE_WINMM_FORWARDER(WOW32DriverCallback, 11, 0);
TRACE_DEFINE_WINMM_FORWARDER(WOW32ResolveMultiMediaHandle, 12, 0);
TRACE_DEFINE_WINMM_FORWARDER(WOWAppExit, 13, 0);
TRACE_DEFINE_WINMM_FORWARDER(WinmmLogoff, 14, 0);
TRACE_DEFINE_WINMM_FORWARDER(WinmmLogon, 15, 0);
TRACE_DEFINE_WINMM_FORWARDER(aux32Message, 16, 0);
TRACE_DEFINE_WINMM_FORWARDER(auxGetDevCapsA, 17, 12);
TRACE_DEFINE_WINMM_FORWARDER(auxGetDevCapsW, 18, 12);
TRACE_DEFINE_WINMM_FORWARDER(auxGetNumDevs, 19, 0);
TRACE_DEFINE_WINMM_FORWARDER(auxGetVolume, 20, 8);
TRACE_DEFINE_WINMM_FORWARDER(auxOutMessage, 21, 16);
TRACE_DEFINE_WINMM_FORWARDER(auxSetVolume, 22, 8);
TRACE_DEFINE_WINMM_FORWARDER(gfxAddGfx, 23, 0);
TRACE_DEFINE_WINMM_FORWARDER(gfxBatchChange, 24, 0);
TRACE_DEFINE_WINMM_FORWARDER(gfxCreateGfxFactoriesList, 25, 0);
TRACE_DEFINE_WINMM_FORWARDER(gfxCreateZoneFactoriesList, 26, 0);
TRACE_DEFINE_WINMM_FORWARDER(gfxDestroyDeviceInterfaceList, 27, 0);
TRACE_DEFINE_WINMM_FORWARDER(gfxEnumerateGfxs, 28, 0);
TRACE_DEFINE_WINMM_FORWARDER(gfxLogoff, 29, 0);
TRACE_DEFINE_WINMM_FORWARDER(gfxLogon, 30, 0);
TRACE_DEFINE_WINMM_FORWARDER(gfxModifyGfx, 31, 0);
TRACE_DEFINE_WINMM_FORWARDER(gfxOpenGfx, 32, 0);
TRACE_DEFINE_WINMM_FORWARDER(gfxRemoveGfx, 33, 0);
TRACE_DEFINE_WINMM_FORWARDER(joy32Message, 34, 0);
TRACE_DEFINE_WINMM_FORWARDER(joyConfigChanged, 35, 4);
TRACE_DEFINE_WINMM_FORWARDER(joyGetDevCapsA, 36, 12);
TRACE_DEFINE_WINMM_FORWARDER(joyGetDevCapsW, 37, 12);
TRACE_DEFINE_WINMM_FORWARDER(joyGetNumDevs, 38, 0);
TRACE_DEFINE_WINMM_FORWARDER(joyGetPos, 39, 8);
TRACE_DEFINE_WINMM_FORWARDER(joyGetPosEx, 40, 8);
TRACE_DEFINE_WINMM_FORWARDER(joyGetThreshold, 41, 8);
TRACE_DEFINE_WINMM_FORWARDER(joyReleaseCapture, 42, 4);
TRACE_DEFINE_WINMM_FORWARDER(joySetCapture, 43, 16);
TRACE_DEFINE_WINMM_FORWARDER(joySetThreshold, 44, 8);
TRACE_DEFINE_WINMM_FORWARDER(mci32Message, 45, 0);
TRACE_DEFINE_WINMM_FORWARDER(mciDriverNotify, 46, 12);
TRACE_DEFINE_WINMM_FORWARDER(mciDriverYield, 47, 4);
TRACE_DEFINE_WINMM_FORWARDER(mciFreeCommandResource, 48, 4);
TRACE_DEFINE_WINMM_FORWARDER(mciGetCreatorTask, 49, 4);
TRACE_DEFINE_WINMM_FORWARDER(mciGetDeviceIDA, 50, 4);
TRACE_DEFINE_WINMM_FORWARDER(mciGetDeviceIDFromElementIDA, 51, 8);
TRACE_DEFINE_WINMM_FORWARDER(mciGetDeviceIDFromElementIDW, 52, 8);
TRACE_DEFINE_WINMM_FORWARDER(mciGetDeviceIDW, 53, 4);
TRACE_DEFINE_WINMM_FORWARDER(mciGetDriverData, 54, 4);
TRACE_DEFINE_WINMM_FORWARDER(mciGetErrorStringA, 55, 12);
TRACE_DEFINE_WINMM_FORWARDER(mciGetErrorStringW, 56, 12);
TRACE_DEFINE_WINMM_FORWARDER(mciGetYieldProc, 57, 8);
TRACE_DEFINE_WINMM_FORWARDER(mciLoadCommandResource, 58, 12);
TRACE_DEFINE_WINMM_FORWARDER(mciSendCommandW, 59, 16);
TRACE_DEFINE_WINMM_FORWARDER(mciSetDriverData, 60, 8);
TRACE_DEFINE_WINMM_FORWARDER(mciSetYieldProc, 61, 12);
TRACE_DEFINE_WINMM_FORWARDER(mid32Message, 62, 0);
TRACE_DEFINE_WINMM_FORWARDER(midiConnect, 63, 12);
TRACE_DEFINE_WINMM_FORWARDER(midiDisconnect, 64, 12);
TRACE_DEFINE_WINMM_FORWARDER(midiInAddBuffer, 65, 12);
TRACE_DEFINE_WINMM_FORWARDER(midiInClose, 66, 4);
TRACE_DEFINE_WINMM_FORWARDER(midiInGetDevCapsA, 67, 12);
TRACE_DEFINE_WINMM_FORWARDER(midiInGetDevCapsW, 68, 12);
TRACE_DEFINE_WINMM_FORWARDER(midiInGetErrorTextA, 69, 12);
TRACE_DEFINE_WINMM_FORWARDER(midiInGetErrorTextW, 70, 12);
TRACE_DEFINE_WINMM_FORWARDER(midiInGetID, 71, 8);
TRACE_DEFINE_WINMM_FORWARDER(midiInGetNumDevs, 72, 0);
TRACE_DEFINE_WINMM_FORWARDER(midiInMessage, 73, 16);
TRACE_DEFINE_WINMM_FORWARDER(midiInOpen, 74, 20);
TRACE_DEFINE_WINMM_FORWARDER(midiInPrepareHeader, 75, 12);
TRACE_DEFINE_WINMM_FORWARDER(midiInReset, 76, 4);
TRACE_DEFINE_WINMM_FORWARDER(midiInStart, 77, 4);
TRACE_DEFINE_WINMM_FORWARDER(midiInStop, 78, 4);
TRACE_DEFINE_WINMM_FORWARDER(midiInUnprepareHeader, 79, 12);
TRACE_DEFINE_WINMM_FORWARDER(midiOutCacheDrumPatches, 80, 16);
TRACE_DEFINE_WINMM_FORWARDER(midiOutCachePatches, 81, 16);
TRACE_DEFINE_WINMM_FORWARDER(midiOutClose, 82, 4);
TRACE_DEFINE_WINMM_FORWARDER(midiOutGetDevCapsA, 83, 12);
TRACE_DEFINE_WINMM_FORWARDER(midiOutGetDevCapsW, 84, 12);
TRACE_DEFINE_WINMM_FORWARDER(midiOutGetErrorTextA, 85, 12);
TRACE_DEFINE_WINMM_FORWARDER(midiOutGetErrorTextW, 86, 12);
TRACE_DEFINE_WINMM_FORWARDER(midiOutGetID, 87, 8);
TRACE_DEFINE_WINMM_FORWARDER(midiOutGetNumDevs, 88, 0);
TRACE_DEFINE_WINMM_FORWARDER(midiOutGetVolume, 89, 8);
TRACE_DEFINE_WINMM_FORWARDER(midiOutLongMsg, 90, 12);
TRACE_DEFINE_WINMM_FORWARDER(midiOutMessage, 91, 16);
TRACE_DEFINE_WINMM_FORWARDER(midiOutOpen, 92, 20);
TRACE_DEFINE_WINMM_FORWARDER(midiOutPrepareHeader, 93, 12);
TRACE_DEFINE_WINMM_FORWARDER(midiOutReset, 94, 4);
TRACE_DEFINE_WINMM_FORWARDER(midiOutSetVolume, 95, 8);
TRACE_DEFINE_WINMM_FORWARDER(midiOutShortMsg, 96, 8);
TRACE_DEFINE_WINMM_FORWARDER(midiOutUnprepareHeader, 97, 12);
TRACE_DEFINE_WINMM_FORWARDER(midiStreamClose, 98, 4);
TRACE_DEFINE_WINMM_FORWARDER(midiStreamOpen, 99, 24);
TRACE_DEFINE_WINMM_FORWARDER(midiStreamOut, 100, 12);
TRACE_DEFINE_WINMM_FORWARDER(midiStreamPause, 101, 4);
TRACE_DEFINE_WINMM_FORWARDER(midiStreamPosition, 102, 12);
TRACE_DEFINE_WINMM_FORWARDER(midiStreamProperty, 103, 12);
TRACE_DEFINE_WINMM_FORWARDER(midiStreamRestart, 104, 4);
TRACE_DEFINE_WINMM_FORWARDER(midiStreamStop, 105, 4);
TRACE_DEFINE_WINMM_FORWARDER(mixerClose, 106, 4);
TRACE_DEFINE_WINMM_FORWARDER(mixerGetControlDetailsA, 107, 12);
TRACE_DEFINE_WINMM_FORWARDER(mixerGetControlDetailsW, 108, 12);
TRACE_DEFINE_WINMM_FORWARDER(mixerGetDevCapsA, 109, 12);
TRACE_DEFINE_WINMM_FORWARDER(mixerGetDevCapsW, 110, 12);
TRACE_DEFINE_WINMM_FORWARDER(mixerGetID, 111, 12);
TRACE_DEFINE_WINMM_FORWARDER(mixerGetLineControlsA, 112, 12);
TRACE_DEFINE_WINMM_FORWARDER(mixerGetLineControlsW, 113, 12);
TRACE_DEFINE_WINMM_FORWARDER(mixerGetLineInfoA, 114, 12);
TRACE_DEFINE_WINMM_FORWARDER(mixerGetLineInfoW, 115, 12);
TRACE_DEFINE_WINMM_FORWARDER(mixerGetNumDevs, 116, 0);
TRACE_DEFINE_WINMM_FORWARDER(mixerMessage, 117, 16);
TRACE_DEFINE_WINMM_FORWARDER(mixerOpen, 118, 20);
TRACE_DEFINE_WINMM_FORWARDER(mixerSetControlDetails, 119, 12);
TRACE_DEFINE_WINMM_FORWARDER(mmDrvInstall, 120, 0);
TRACE_DEFINE_WINMM_FORWARDER(mmGetCurrentTask, 121, 0);
TRACE_DEFINE_WINMM_FORWARDER(mmTaskBlock, 122, 4);
TRACE_DEFINE_WINMM_FORWARDER(mmTaskCreate, 123, 12);
TRACE_DEFINE_WINMM_FORWARDER(mmTaskSignal, 124, 4);
TRACE_DEFINE_WINMM_FORWARDER(mmTaskYield, 125, 0);
TRACE_DEFINE_WINMM_FORWARDER(mmioAdvance, 126, 12);
TRACE_DEFINE_WINMM_FORWARDER(mmioAscend, 127, 12);
TRACE_DEFINE_WINMM_FORWARDER(mmioClose, 128, 8);
TRACE_DEFINE_WINMM_FORWARDER(mmioCreateChunk, 129, 12);
TRACE_DEFINE_WINMM_FORWARDER(mmioDescend, 130, 16);
TRACE_DEFINE_WINMM_FORWARDER(mmioFlush, 131, 8);
TRACE_DEFINE_WINMM_FORWARDER(mmioGetInfo, 132, 12);
TRACE_DEFINE_WINMM_FORWARDER(mmioInstallIOProcA, 133, 12);
TRACE_DEFINE_WINMM_FORWARDER(mmioInstallIOProcW, 134, 12);
TRACE_DEFINE_WINMM_FORWARDER(mmioOpenA, 135, 12);
TRACE_DEFINE_WINMM_FORWARDER(mmioOpenW, 136, 12);
TRACE_DEFINE_WINMM_FORWARDER(mmioRead, 137, 12);
TRACE_DEFINE_WINMM_FORWARDER(mmioRenameA, 138, 16);
TRACE_DEFINE_WINMM_FORWARDER(mmioRenameW, 139, 16);
TRACE_DEFINE_WINMM_FORWARDER(mmioSeek, 140, 12);
TRACE_DEFINE_WINMM_FORWARDER(mmioSendMessage, 141, 16);
TRACE_DEFINE_WINMM_FORWARDER(mmioSetBuffer, 142, 16);
TRACE_DEFINE_WINMM_FORWARDER(mmioSetInfo, 143, 12);
TRACE_DEFINE_WINMM_FORWARDER(mmioStringToFOURCCA, 144, 8);
TRACE_DEFINE_WINMM_FORWARDER(mmioStringToFOURCCW, 145, 8);
TRACE_DEFINE_WINMM_FORWARDER(mmioWrite, 146, 12);
TRACE_DEFINE_WINMM_FORWARDER(mmsystemGetVersion, 147, 0);
TRACE_DEFINE_WINMM_FORWARDER(mod32Message, 148, 0);
TRACE_DEFINE_WINMM_FORWARDER(mxd32Message, 149, 0);
TRACE_DEFINE_WINMM_FORWARDER(sndPlaySoundW, 150, 8);
TRACE_DEFINE_WINMM_FORWARDER(tid32Message, 151, 0);
TRACE_DEFINE_WINMM_FORWARDER(timeGetSystemTime, 152, 8);
TRACE_DEFINE_WINMM_FORWARDER(waveInAddBuffer, 153, 12);
TRACE_DEFINE_WINMM_FORWARDER(waveInClose, 154, 4);
TRACE_DEFINE_WINMM_FORWARDER(waveInGetDevCapsA, 155, 12);
TRACE_DEFINE_WINMM_FORWARDER(waveInGetDevCapsW, 156, 12);
TRACE_DEFINE_WINMM_FORWARDER(waveInGetErrorTextA, 157, 12);
TRACE_DEFINE_WINMM_FORWARDER(waveInGetErrorTextW, 158, 12);
TRACE_DEFINE_WINMM_FORWARDER(waveInGetID, 159, 8);
TRACE_DEFINE_WINMM_FORWARDER(waveInGetNumDevs, 160, 0);
TRACE_DEFINE_WINMM_FORWARDER(waveInGetPosition, 161, 12);
TRACE_DEFINE_WINMM_FORWARDER(waveInMessage, 162, 16);
TRACE_DEFINE_WINMM_FORWARDER(waveInOpen, 163, 24);
TRACE_DEFINE_WINMM_FORWARDER(waveInPrepareHeader, 164, 12);
TRACE_DEFINE_WINMM_FORWARDER(waveInReset, 165, 4);
TRACE_DEFINE_WINMM_FORWARDER(waveInStart, 166, 4);
TRACE_DEFINE_WINMM_FORWARDER(waveInStop, 167, 4);
TRACE_DEFINE_WINMM_FORWARDER(waveInUnprepareHeader, 168, 12);
TRACE_DEFINE_WINMM_FORWARDER(winmmDbgOut, 169, 0);
TRACE_DEFINE_WINMM_FORWARDER(winmmSetDebugLevel, 170, 0);
TRACE_DEFINE_WINMM_FORWARDER(wid32Message, 171, 0);
TRACE_DEFINE_WINMM_FORWARDER(wod32Message, 172, 0);

#undef TRACE_DEFINE_WINMM_FORWARDER
