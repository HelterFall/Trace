#pragma message("TRACE: compiling x86 WinMM forwarder stubs")
extern "C" FARPROC (__cdecl *g_ForwardedWinmmResolver)(unsigned int) = &traceproxy::TraceResolveForwardedWinmm;

extern "C" __declspec(naked) void __cdecl Fwd_mciExecute(void) {
    __asm {
        push 0
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_mciExecute_resolved
        ret 4
    Fwd_mciExecute_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_CloseDriver(void) {
    __asm {
        push 1
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_CloseDriver_resolved
        ret 12
    Fwd_CloseDriver_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_DefDriverProc(void) {
    __asm {
        push 2
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_DefDriverProc_resolved
        ret 20
    Fwd_DefDriverProc_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_DriverCallback(void) {
    __asm {
        push 3
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_DriverCallback_resolved
        ret 28
    Fwd_DriverCallback_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_DrvGetModuleHandle(void) {
    __asm {
        push 4
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_DrvGetModuleHandle_resolved
        ret 4
    Fwd_DrvGetModuleHandle_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_GetDriverModuleHandle(void) {
    __asm {
        push 5
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_GetDriverModuleHandle_resolved
        ret 4
    Fwd_GetDriverModuleHandle_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_MigrateAllDrivers(void) {
    __asm {
        push 6
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_MigrateAllDrivers_resolved
        ret
    Fwd_MigrateAllDrivers_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_MigrateSoundEvents(void) {
    __asm {
        push 7
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_MigrateSoundEvents_resolved
        ret
    Fwd_MigrateSoundEvents_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_NotifyCallbackData(void) {
    __asm {
        push 8
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_NotifyCallbackData_resolved
        ret
    Fwd_NotifyCallbackData_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_OpenDriver(void) {
    __asm {
        push 9
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_OpenDriver_resolved
        ret 12
    Fwd_OpenDriver_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_SendDriverMessage(void) {
    __asm {
        push 10
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_SendDriverMessage_resolved
        ret 16
    Fwd_SendDriverMessage_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_WOW32DriverCallback(void) {
    __asm {
        push 11
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_WOW32DriverCallback_resolved
        ret
    Fwd_WOW32DriverCallback_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_WOW32ResolveMultiMediaHandle(void) {
    __asm {
        push 12
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_WOW32ResolveMultiMediaHandle_resolved
        ret
    Fwd_WOW32ResolveMultiMediaHandle_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_WOWAppExit(void) {
    __asm {
        push 13
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_WOWAppExit_resolved
        ret
    Fwd_WOWAppExit_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_WinmmLogoff(void) {
    __asm {
        push 14
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_WinmmLogoff_resolved
        ret
    Fwd_WinmmLogoff_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_WinmmLogon(void) {
    __asm {
        push 15
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_WinmmLogon_resolved
        ret
    Fwd_WinmmLogon_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_aux32Message(void) {
    __asm {
        push 16
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_aux32Message_resolved
        ret
    Fwd_aux32Message_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_auxGetDevCapsA(void) {
    __asm {
        push 17
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_auxGetDevCapsA_resolved
        ret 12
    Fwd_auxGetDevCapsA_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_auxGetDevCapsW(void) {
    __asm {
        push 18
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_auxGetDevCapsW_resolved
        ret 12
    Fwd_auxGetDevCapsW_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_auxGetNumDevs(void) {
    __asm {
        push 19
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_auxGetNumDevs_resolved
        ret
    Fwd_auxGetNumDevs_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_auxGetVolume(void) {
    __asm {
        push 20
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_auxGetVolume_resolved
        ret 8
    Fwd_auxGetVolume_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_auxOutMessage(void) {
    __asm {
        push 21
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_auxOutMessage_resolved
        ret 16
    Fwd_auxOutMessage_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_auxSetVolume(void) {
    __asm {
        push 22
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_auxSetVolume_resolved
        ret 8
    Fwd_auxSetVolume_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_gfxAddGfx(void) {
    __asm {
        push 23
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_gfxAddGfx_resolved
        ret
    Fwd_gfxAddGfx_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_gfxBatchChange(void) {
    __asm {
        push 24
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_gfxBatchChange_resolved
        ret
    Fwd_gfxBatchChange_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_gfxCreateGfxFactoriesList(void) {
    __asm {
        push 25
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_gfxCreateGfxFactoriesList_resolved
        ret
    Fwd_gfxCreateGfxFactoriesList_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_gfxCreateZoneFactoriesList(void) {
    __asm {
        push 26
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_gfxCreateZoneFactoriesList_resolved
        ret
    Fwd_gfxCreateZoneFactoriesList_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_gfxDestroyDeviceInterfaceList(void) {
    __asm {
        push 27
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_gfxDestroyDeviceInterfaceList_resolved
        ret
    Fwd_gfxDestroyDeviceInterfaceList_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_gfxEnumerateGfxs(void) {
    __asm {
        push 28
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_gfxEnumerateGfxs_resolved
        ret
    Fwd_gfxEnumerateGfxs_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_gfxLogoff(void) {
    __asm {
        push 29
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_gfxLogoff_resolved
        ret
    Fwd_gfxLogoff_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_gfxLogon(void) {
    __asm {
        push 30
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_gfxLogon_resolved
        ret
    Fwd_gfxLogon_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_gfxModifyGfx(void) {
    __asm {
        push 31
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_gfxModifyGfx_resolved
        ret
    Fwd_gfxModifyGfx_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_gfxOpenGfx(void) {
    __asm {
        push 32
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_gfxOpenGfx_resolved
        ret
    Fwd_gfxOpenGfx_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_gfxRemoveGfx(void) {
    __asm {
        push 33
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_gfxRemoveGfx_resolved
        ret
    Fwd_gfxRemoveGfx_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_joy32Message(void) {
    __asm {
        push 34
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_joy32Message_resolved
        ret
    Fwd_joy32Message_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_joyConfigChanged(void) {
    __asm {
        push 35
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_joyConfigChanged_resolved
        ret 4
    Fwd_joyConfigChanged_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_joyGetDevCapsA(void) {
    __asm {
        push 36
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_joyGetDevCapsA_resolved
        ret 12
    Fwd_joyGetDevCapsA_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_joyGetDevCapsW(void) {
    __asm {
        push 37
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_joyGetDevCapsW_resolved
        ret 12
    Fwd_joyGetDevCapsW_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_joyGetNumDevs(void) {
    __asm {
        push 38
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_joyGetNumDevs_resolved
        ret
    Fwd_joyGetNumDevs_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_joyGetPos(void) {
    __asm {
        push 39
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_joyGetPos_resolved
        ret 8
    Fwd_joyGetPos_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_joyGetPosEx(void) {
    __asm {
        push 40
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_joyGetPosEx_resolved
        ret 8
    Fwd_joyGetPosEx_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_joyGetThreshold(void) {
    __asm {
        push 41
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_joyGetThreshold_resolved
        ret 8
    Fwd_joyGetThreshold_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_joyReleaseCapture(void) {
    __asm {
        push 42
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_joyReleaseCapture_resolved
        ret 4
    Fwd_joyReleaseCapture_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_joySetCapture(void) {
    __asm {
        push 43
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_joySetCapture_resolved
        ret 16
    Fwd_joySetCapture_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_joySetThreshold(void) {
    __asm {
        push 44
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_joySetThreshold_resolved
        ret 8
    Fwd_joySetThreshold_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_mci32Message(void) {
    __asm {
        push 45
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_mci32Message_resolved
        ret
    Fwd_mci32Message_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_mciDriverNotify(void) {
    __asm {
        push 46
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_mciDriverNotify_resolved
        ret 12
    Fwd_mciDriverNotify_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_mciDriverYield(void) {
    __asm {
        push 47
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_mciDriverYield_resolved
        ret 4
    Fwd_mciDriverYield_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_mciFreeCommandResource(void) {
    __asm {
        push 48
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_mciFreeCommandResource_resolved
        ret 4
    Fwd_mciFreeCommandResource_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_mciGetCreatorTask(void) {
    __asm {
        push 49
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_mciGetCreatorTask_resolved
        ret 4
    Fwd_mciGetCreatorTask_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_mciGetDeviceIDA(void) {
    __asm {
        push 50
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_mciGetDeviceIDA_resolved
        ret 4
    Fwd_mciGetDeviceIDA_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_mciGetDeviceIDFromElementIDA(void) {
    __asm {
        push 51
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_mciGetDeviceIDFromElementIDA_resolved
        ret 8
    Fwd_mciGetDeviceIDFromElementIDA_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_mciGetDeviceIDFromElementIDW(void) {
    __asm {
        push 52
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_mciGetDeviceIDFromElementIDW_resolved
        ret 8
    Fwd_mciGetDeviceIDFromElementIDW_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_mciGetDeviceIDW(void) {
    __asm {
        push 53
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_mciGetDeviceIDW_resolved
        ret 4
    Fwd_mciGetDeviceIDW_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_mciGetDriverData(void) {
    __asm {
        push 54
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_mciGetDriverData_resolved
        ret 4
    Fwd_mciGetDriverData_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_mciGetErrorStringA(void) {
    __asm {
        push 55
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_mciGetErrorStringA_resolved
        ret 12
    Fwd_mciGetErrorStringA_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_mciGetErrorStringW(void) {
    __asm {
        push 56
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_mciGetErrorStringW_resolved
        ret 12
    Fwd_mciGetErrorStringW_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_mciGetYieldProc(void) {
    __asm {
        push 57
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_mciGetYieldProc_resolved
        ret 8
    Fwd_mciGetYieldProc_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_mciLoadCommandResource(void) {
    __asm {
        push 58
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_mciLoadCommandResource_resolved
        ret 12
    Fwd_mciLoadCommandResource_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_mciSendCommandW(void) {
    __asm {
        push 59
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_mciSendCommandW_resolved
        ret 16
    Fwd_mciSendCommandW_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_mciSetDriverData(void) {
    __asm {
        push 60
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_mciSetDriverData_resolved
        ret 8
    Fwd_mciSetDriverData_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_mciSetYieldProc(void) {
    __asm {
        push 61
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_mciSetYieldProc_resolved
        ret 12
    Fwd_mciSetYieldProc_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_mid32Message(void) {
    __asm {
        push 62
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_mid32Message_resolved
        ret
    Fwd_mid32Message_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_midiConnect(void) {
    __asm {
        push 63
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_midiConnect_resolved
        ret 12
    Fwd_midiConnect_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_midiDisconnect(void) {
    __asm {
        push 64
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_midiDisconnect_resolved
        ret 12
    Fwd_midiDisconnect_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_midiInAddBuffer(void) {
    __asm {
        push 65
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_midiInAddBuffer_resolved
        ret 12
    Fwd_midiInAddBuffer_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_midiInClose(void) {
    __asm {
        push 66
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_midiInClose_resolved
        ret 4
    Fwd_midiInClose_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_midiInGetDevCapsA(void) {
    __asm {
        push 67
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_midiInGetDevCapsA_resolved
        ret 12
    Fwd_midiInGetDevCapsA_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_midiInGetDevCapsW(void) {
    __asm {
        push 68
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_midiInGetDevCapsW_resolved
        ret 12
    Fwd_midiInGetDevCapsW_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_midiInGetErrorTextA(void) {
    __asm {
        push 69
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_midiInGetErrorTextA_resolved
        ret 12
    Fwd_midiInGetErrorTextA_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_midiInGetErrorTextW(void) {
    __asm {
        push 70
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_midiInGetErrorTextW_resolved
        ret 12
    Fwd_midiInGetErrorTextW_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_midiInGetID(void) {
    __asm {
        push 71
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_midiInGetID_resolved
        ret 8
    Fwd_midiInGetID_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_midiInGetNumDevs(void) {
    __asm {
        push 72
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_midiInGetNumDevs_resolved
        ret
    Fwd_midiInGetNumDevs_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_midiInMessage(void) {
    __asm {
        push 73
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_midiInMessage_resolved
        ret 16
    Fwd_midiInMessage_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_midiInOpen(void) {
    __asm {
        push 74
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_midiInOpen_resolved
        ret 20
    Fwd_midiInOpen_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_midiInPrepareHeader(void) {
    __asm {
        push 75
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_midiInPrepareHeader_resolved
        ret 12
    Fwd_midiInPrepareHeader_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_midiInReset(void) {
    __asm {
        push 76
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_midiInReset_resolved
        ret 4
    Fwd_midiInReset_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_midiInStart(void) {
    __asm {
        push 77
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_midiInStart_resolved
        ret 4
    Fwd_midiInStart_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_midiInStop(void) {
    __asm {
        push 78
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_midiInStop_resolved
        ret 4
    Fwd_midiInStop_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_midiInUnprepareHeader(void) {
    __asm {
        push 79
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_midiInUnprepareHeader_resolved
        ret 12
    Fwd_midiInUnprepareHeader_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_midiOutCacheDrumPatches(void) {
    __asm {
        push 80
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_midiOutCacheDrumPatches_resolved
        ret 16
    Fwd_midiOutCacheDrumPatches_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_midiOutCachePatches(void) {
    __asm {
        push 81
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_midiOutCachePatches_resolved
        ret 16
    Fwd_midiOutCachePatches_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_midiOutClose(void) {
    __asm {
        push 82
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_midiOutClose_resolved
        ret 4
    Fwd_midiOutClose_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_midiOutGetDevCapsA(void) {
    __asm {
        push 83
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_midiOutGetDevCapsA_resolved
        ret 12
    Fwd_midiOutGetDevCapsA_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_midiOutGetDevCapsW(void) {
    __asm {
        push 84
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_midiOutGetDevCapsW_resolved
        ret 12
    Fwd_midiOutGetDevCapsW_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_midiOutGetErrorTextA(void) {
    __asm {
        push 85
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_midiOutGetErrorTextA_resolved
        ret 12
    Fwd_midiOutGetErrorTextA_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_midiOutGetErrorTextW(void) {
    __asm {
        push 86
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_midiOutGetErrorTextW_resolved
        ret 12
    Fwd_midiOutGetErrorTextW_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_midiOutGetID(void) {
    __asm {
        push 87
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_midiOutGetID_resolved
        ret 8
    Fwd_midiOutGetID_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_midiOutGetNumDevs(void) {
    __asm {
        push 88
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_midiOutGetNumDevs_resolved
        ret
    Fwd_midiOutGetNumDevs_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_midiOutGetVolume(void) {
    __asm {
        push 89
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_midiOutGetVolume_resolved
        ret 8
    Fwd_midiOutGetVolume_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_midiOutLongMsg(void) {
    __asm {
        push 90
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_midiOutLongMsg_resolved
        ret 12
    Fwd_midiOutLongMsg_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_midiOutMessage(void) {
    __asm {
        push 91
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_midiOutMessage_resolved
        ret 16
    Fwd_midiOutMessage_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_midiOutOpen(void) {
    __asm {
        push 92
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_midiOutOpen_resolved
        ret 20
    Fwd_midiOutOpen_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_midiOutPrepareHeader(void) {
    __asm {
        push 93
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_midiOutPrepareHeader_resolved
        ret 12
    Fwd_midiOutPrepareHeader_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_midiOutReset(void) {
    __asm {
        push 94
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_midiOutReset_resolved
        ret 4
    Fwd_midiOutReset_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_midiOutSetVolume(void) {
    __asm {
        push 95
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_midiOutSetVolume_resolved
        ret 8
    Fwd_midiOutSetVolume_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_midiOutShortMsg(void) {
    __asm {
        push 96
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_midiOutShortMsg_resolved
        ret 8
    Fwd_midiOutShortMsg_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_midiOutUnprepareHeader(void) {
    __asm {
        push 97
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_midiOutUnprepareHeader_resolved
        ret 12
    Fwd_midiOutUnprepareHeader_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_midiStreamClose(void) {
    __asm {
        push 98
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_midiStreamClose_resolved
        ret 4
    Fwd_midiStreamClose_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_midiStreamOpen(void) {
    __asm {
        push 99
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_midiStreamOpen_resolved
        ret 24
    Fwd_midiStreamOpen_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_midiStreamOut(void) {
    __asm {
        push 100
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_midiStreamOut_resolved
        ret 12
    Fwd_midiStreamOut_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_midiStreamPause(void) {
    __asm {
        push 101
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_midiStreamPause_resolved
        ret 4
    Fwd_midiStreamPause_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_midiStreamPosition(void) {
    __asm {
        push 102
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_midiStreamPosition_resolved
        ret 12
    Fwd_midiStreamPosition_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_midiStreamProperty(void) {
    __asm {
        push 103
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_midiStreamProperty_resolved
        ret 12
    Fwd_midiStreamProperty_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_midiStreamRestart(void) {
    __asm {
        push 104
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_midiStreamRestart_resolved
        ret 4
    Fwd_midiStreamRestart_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_midiStreamStop(void) {
    __asm {
        push 105
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_midiStreamStop_resolved
        ret 4
    Fwd_midiStreamStop_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_mixerClose(void) {
    __asm {
        push 106
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_mixerClose_resolved
        ret 4
    Fwd_mixerClose_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_mixerGetControlDetailsA(void) {
    __asm {
        push 107
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_mixerGetControlDetailsA_resolved
        ret 12
    Fwd_mixerGetControlDetailsA_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_mixerGetControlDetailsW(void) {
    __asm {
        push 108
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_mixerGetControlDetailsW_resolved
        ret 12
    Fwd_mixerGetControlDetailsW_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_mixerGetDevCapsA(void) {
    __asm {
        push 109
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_mixerGetDevCapsA_resolved
        ret 12
    Fwd_mixerGetDevCapsA_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_mixerGetDevCapsW(void) {
    __asm {
        push 110
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_mixerGetDevCapsW_resolved
        ret 12
    Fwd_mixerGetDevCapsW_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_mixerGetID(void) {
    __asm {
        push 111
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_mixerGetID_resolved
        ret 12
    Fwd_mixerGetID_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_mixerGetLineControlsA(void) {
    __asm {
        push 112
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_mixerGetLineControlsA_resolved
        ret 12
    Fwd_mixerGetLineControlsA_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_mixerGetLineControlsW(void) {
    __asm {
        push 113
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_mixerGetLineControlsW_resolved
        ret 12
    Fwd_mixerGetLineControlsW_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_mixerGetLineInfoA(void) {
    __asm {
        push 114
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_mixerGetLineInfoA_resolved
        ret 12
    Fwd_mixerGetLineInfoA_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_mixerGetLineInfoW(void) {
    __asm {
        push 115
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_mixerGetLineInfoW_resolved
        ret 12
    Fwd_mixerGetLineInfoW_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_mixerGetNumDevs(void) {
    __asm {
        push 116
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_mixerGetNumDevs_resolved
        ret
    Fwd_mixerGetNumDevs_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_mixerMessage(void) {
    __asm {
        push 117
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_mixerMessage_resolved
        ret 16
    Fwd_mixerMessage_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_mixerOpen(void) {
    __asm {
        push 118
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_mixerOpen_resolved
        ret 20
    Fwd_mixerOpen_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_mixerSetControlDetails(void) {
    __asm {
        push 119
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_mixerSetControlDetails_resolved
        ret 12
    Fwd_mixerSetControlDetails_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_mmDrvInstall(void) {
    __asm {
        push 120
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_mmDrvInstall_resolved
        ret
    Fwd_mmDrvInstall_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_mmGetCurrentTask(void) {
    __asm {
        push 121
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_mmGetCurrentTask_resolved
        ret
    Fwd_mmGetCurrentTask_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_mmTaskBlock(void) {
    __asm {
        push 122
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_mmTaskBlock_resolved
        ret 4
    Fwd_mmTaskBlock_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_mmTaskCreate(void) {
    __asm {
        push 123
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_mmTaskCreate_resolved
        ret 12
    Fwd_mmTaskCreate_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_mmTaskSignal(void) {
    __asm {
        push 124
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_mmTaskSignal_resolved
        ret 4
    Fwd_mmTaskSignal_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_mmTaskYield(void) {
    __asm {
        push 125
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_mmTaskYield_resolved
        ret
    Fwd_mmTaskYield_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_mmioAdvance(void) {
    __asm {
        push 126
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_mmioAdvance_resolved
        ret 12
    Fwd_mmioAdvance_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_mmioAscend(void) {
    __asm {
        push 127
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_mmioAscend_resolved
        ret 12
    Fwd_mmioAscend_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_mmioClose(void) {
    __asm {
        push 128
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_mmioClose_resolved
        ret 8
    Fwd_mmioClose_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_mmioCreateChunk(void) {
    __asm {
        push 129
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_mmioCreateChunk_resolved
        ret 12
    Fwd_mmioCreateChunk_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_mmioDescend(void) {
    __asm {
        push 130
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_mmioDescend_resolved
        ret 16
    Fwd_mmioDescend_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_mmioFlush(void) {
    __asm {
        push 131
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_mmioFlush_resolved
        ret 8
    Fwd_mmioFlush_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_mmioGetInfo(void) {
    __asm {
        push 132
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_mmioGetInfo_resolved
        ret 12
    Fwd_mmioGetInfo_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_mmioInstallIOProcA(void) {
    __asm {
        push 133
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_mmioInstallIOProcA_resolved
        ret 12
    Fwd_mmioInstallIOProcA_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_mmioInstallIOProcW(void) {
    __asm {
        push 134
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_mmioInstallIOProcW_resolved
        ret 12
    Fwd_mmioInstallIOProcW_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_mmioOpenA(void) {
    __asm {
        push 135
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_mmioOpenA_resolved
        ret 12
    Fwd_mmioOpenA_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_mmioOpenW(void) {
    __asm {
        push 136
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_mmioOpenW_resolved
        ret 12
    Fwd_mmioOpenW_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_mmioRead(void) {
    __asm {
        push 137
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_mmioRead_resolved
        ret 12
    Fwd_mmioRead_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_mmioRenameA(void) {
    __asm {
        push 138
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_mmioRenameA_resolved
        ret 16
    Fwd_mmioRenameA_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_mmioRenameW(void) {
    __asm {
        push 139
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_mmioRenameW_resolved
        ret 16
    Fwd_mmioRenameW_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_mmioSeek(void) {
    __asm {
        push 140
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_mmioSeek_resolved
        ret 12
    Fwd_mmioSeek_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_mmioSendMessage(void) {
    __asm {
        push 141
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_mmioSendMessage_resolved
        ret 16
    Fwd_mmioSendMessage_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_mmioSetBuffer(void) {
    __asm {
        push 142
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_mmioSetBuffer_resolved
        ret 16
    Fwd_mmioSetBuffer_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_mmioSetInfo(void) {
    __asm {
        push 143
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_mmioSetInfo_resolved
        ret 12
    Fwd_mmioSetInfo_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_mmioStringToFOURCCA(void) {
    __asm {
        push 144
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_mmioStringToFOURCCA_resolved
        ret 8
    Fwd_mmioStringToFOURCCA_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_mmioStringToFOURCCW(void) {
    __asm {
        push 145
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_mmioStringToFOURCCW_resolved
        ret 8
    Fwd_mmioStringToFOURCCW_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_mmioWrite(void) {
    __asm {
        push 146
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_mmioWrite_resolved
        ret 12
    Fwd_mmioWrite_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_mmsystemGetVersion(void) {
    __asm {
        push 147
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_mmsystemGetVersion_resolved
        ret
    Fwd_mmsystemGetVersion_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_mod32Message(void) {
    __asm {
        push 148
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_mod32Message_resolved
        ret
    Fwd_mod32Message_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_mxd32Message(void) {
    __asm {
        push 149
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_mxd32Message_resolved
        ret
    Fwd_mxd32Message_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_sndPlaySoundW(void) {
    __asm {
        push 150
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_sndPlaySoundW_resolved
        ret 8
    Fwd_sndPlaySoundW_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_tid32Message(void) {
    __asm {
        push 151
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_tid32Message_resolved
        ret
    Fwd_tid32Message_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_timeGetSystemTime(void) {
    __asm {
        push 152
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_timeGetSystemTime_resolved
        ret 8
    Fwd_timeGetSystemTime_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_waveInAddBuffer(void) {
    __asm {
        push 153
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_waveInAddBuffer_resolved
        ret 12
    Fwd_waveInAddBuffer_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_waveInClose(void) {
    __asm {
        push 154
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_waveInClose_resolved
        ret 4
    Fwd_waveInClose_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_waveInGetDevCapsA(void) {
    __asm {
        push 155
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_waveInGetDevCapsA_resolved
        ret 12
    Fwd_waveInGetDevCapsA_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_waveInGetDevCapsW(void) {
    __asm {
        push 156
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_waveInGetDevCapsW_resolved
        ret 12
    Fwd_waveInGetDevCapsW_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_waveInGetErrorTextA(void) {
    __asm {
        push 157
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_waveInGetErrorTextA_resolved
        ret 12
    Fwd_waveInGetErrorTextA_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_waveInGetErrorTextW(void) {
    __asm {
        push 158
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_waveInGetErrorTextW_resolved
        ret 12
    Fwd_waveInGetErrorTextW_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_waveInGetID(void) {
    __asm {
        push 159
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_waveInGetID_resolved
        ret 8
    Fwd_waveInGetID_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_waveInGetNumDevs(void) {
    __asm {
        push 160
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_waveInGetNumDevs_resolved
        ret
    Fwd_waveInGetNumDevs_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_waveInGetPosition(void) {
    __asm {
        push 161
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_waveInGetPosition_resolved
        ret 12
    Fwd_waveInGetPosition_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_waveInMessage(void) {
    __asm {
        push 162
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_waveInMessage_resolved
        ret 16
    Fwd_waveInMessage_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_waveInOpen(void) {
    __asm {
        push 163
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_waveInOpen_resolved
        ret 24
    Fwd_waveInOpen_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_waveInPrepareHeader(void) {
    __asm {
        push 164
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_waveInPrepareHeader_resolved
        ret 12
    Fwd_waveInPrepareHeader_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_waveInReset(void) {
    __asm {
        push 165
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_waveInReset_resolved
        ret 4
    Fwd_waveInReset_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_waveInStart(void) {
    __asm {
        push 166
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_waveInStart_resolved
        ret 4
    Fwd_waveInStart_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_waveInStop(void) {
    __asm {
        push 167
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_waveInStop_resolved
        ret 4
    Fwd_waveInStop_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_waveInUnprepareHeader(void) {
    __asm {
        push 168
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_waveInUnprepareHeader_resolved
        ret 12
    Fwd_waveInUnprepareHeader_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_winmmDbgOut(void) {
    __asm {
        push 169
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_winmmDbgOut_resolved
        ret
    Fwd_winmmDbgOut_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_winmmSetDebugLevel(void) {
    __asm {
        push 170
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_winmmSetDebugLevel_resolved
        ret
    Fwd_winmmSetDebugLevel_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_wid32Message(void) {
    __asm {
        push 171
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_wid32Message_resolved
        ret
    Fwd_wid32Message_resolved:
        jmp eax
    }
}

extern "C" __declspec(naked) void __cdecl Fwd_wod32Message(void) {
    __asm {
        push 172
        call dword ptr [g_ForwardedWinmmResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_wod32Message_resolved
        ret
    Fwd_wod32Message_resolved:
        jmp eax
    }
}

extern "C" FARPROC (__cdecl *g_ForwardedWinmmOrdinalResolver)(unsigned int) =
    &traceproxy::TraceResolveForwardedWinmmOrdinal;

extern "C" __declspec(naked) void __cdecl Fwd_Ordinal2(void) {
    __asm {
        push 2
        call dword ptr [g_ForwardedWinmmOrdinalResolver]
        add esp, 4
        test eax, eax
        jnz Fwd_Ordinal2_resolved
        ret 12
    Fwd_Ordinal2_resolved:
        jmp eax
    }
}
