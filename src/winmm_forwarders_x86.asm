.386
.model flat, C
option casemap:none

EXTERN TraceResolveForwardedWinmm:PROC
EXTERN TraceResolveForwardedWinmmOrdinal:PROC

.code

PUBLIC Fwd_mciExecute
Fwd_mciExecute PROC
    push 0
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_mciExecute_resolved
    ret 4
Fwd_mciExecute_resolved:
    jmp eax
Fwd_mciExecute ENDP

PUBLIC Fwd_CloseDriver
Fwd_CloseDriver PROC
    push 1
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_CloseDriver_resolved
    ret 12
Fwd_CloseDriver_resolved:
    jmp eax
Fwd_CloseDriver ENDP

PUBLIC Fwd_DefDriverProc
Fwd_DefDriverProc PROC
    push 2
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_DefDriverProc_resolved
    ret 20
Fwd_DefDriverProc_resolved:
    jmp eax
Fwd_DefDriverProc ENDP

PUBLIC Fwd_DriverCallback
Fwd_DriverCallback PROC
    push 3
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_DriverCallback_resolved
    ret 28
Fwd_DriverCallback_resolved:
    jmp eax
Fwd_DriverCallback ENDP

PUBLIC Fwd_DrvGetModuleHandle
Fwd_DrvGetModuleHandle PROC
    push 4
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_DrvGetModuleHandle_resolved
    ret 4
Fwd_DrvGetModuleHandle_resolved:
    jmp eax
Fwd_DrvGetModuleHandle ENDP

PUBLIC Fwd_GetDriverModuleHandle
Fwd_GetDriverModuleHandle PROC
    push 5
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_GetDriverModuleHandle_resolved
    ret 4
Fwd_GetDriverModuleHandle_resolved:
    jmp eax
Fwd_GetDriverModuleHandle ENDP

PUBLIC Fwd_MigrateAllDrivers
Fwd_MigrateAllDrivers PROC
    push 6
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_MigrateAllDrivers_resolved
    ret
Fwd_MigrateAllDrivers_resolved:
    jmp eax
Fwd_MigrateAllDrivers ENDP

PUBLIC Fwd_MigrateSoundEvents
Fwd_MigrateSoundEvents PROC
    push 7
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_MigrateSoundEvents_resolved
    ret
Fwd_MigrateSoundEvents_resolved:
    jmp eax
Fwd_MigrateSoundEvents ENDP

PUBLIC Fwd_NotifyCallbackData
Fwd_NotifyCallbackData PROC
    push 8
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_NotifyCallbackData_resolved
    ret
Fwd_NotifyCallbackData_resolved:
    jmp eax
Fwd_NotifyCallbackData ENDP

PUBLIC Fwd_OpenDriver
Fwd_OpenDriver PROC
    push 9
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_OpenDriver_resolved
    ret 12
Fwd_OpenDriver_resolved:
    jmp eax
Fwd_OpenDriver ENDP

PUBLIC Fwd_SendDriverMessage
Fwd_SendDriverMessage PROC
    push 10
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_SendDriverMessage_resolved
    ret 16
Fwd_SendDriverMessage_resolved:
    jmp eax
Fwd_SendDriverMessage ENDP

PUBLIC Fwd_WOW32DriverCallback
Fwd_WOW32DriverCallback PROC
    push 11
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_WOW32DriverCallback_resolved
    ret
Fwd_WOW32DriverCallback_resolved:
    jmp eax
Fwd_WOW32DriverCallback ENDP

PUBLIC Fwd_WOW32ResolveMultiMediaHandle
Fwd_WOW32ResolveMultiMediaHandle PROC
    push 12
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_WOW32ResolveMultiMediaHandle_resolved
    ret
Fwd_WOW32ResolveMultiMediaHandle_resolved:
    jmp eax
Fwd_WOW32ResolveMultiMediaHandle ENDP

PUBLIC Fwd_WOWAppExit
Fwd_WOWAppExit PROC
    push 13
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_WOWAppExit_resolved
    ret
Fwd_WOWAppExit_resolved:
    jmp eax
Fwd_WOWAppExit ENDP

PUBLIC Fwd_WinmmLogoff
Fwd_WinmmLogoff PROC
    push 14
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_WinmmLogoff_resolved
    ret
Fwd_WinmmLogoff_resolved:
    jmp eax
Fwd_WinmmLogoff ENDP

PUBLIC Fwd_WinmmLogon
Fwd_WinmmLogon PROC
    push 15
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_WinmmLogon_resolved
    ret
Fwd_WinmmLogon_resolved:
    jmp eax
Fwd_WinmmLogon ENDP

PUBLIC Fwd_aux32Message
Fwd_aux32Message PROC
    push 16
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_aux32Message_resolved
    ret
Fwd_aux32Message_resolved:
    jmp eax
Fwd_aux32Message ENDP

PUBLIC Fwd_auxGetDevCapsA
Fwd_auxGetDevCapsA PROC
    push 17
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_auxGetDevCapsA_resolved
    ret 12
Fwd_auxGetDevCapsA_resolved:
    jmp eax
Fwd_auxGetDevCapsA ENDP

PUBLIC Fwd_auxGetDevCapsW
Fwd_auxGetDevCapsW PROC
    push 18
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_auxGetDevCapsW_resolved
    ret 12
Fwd_auxGetDevCapsW_resolved:
    jmp eax
Fwd_auxGetDevCapsW ENDP

PUBLIC Fwd_auxGetNumDevs
Fwd_auxGetNumDevs PROC
    push 19
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_auxGetNumDevs_resolved
    ret
Fwd_auxGetNumDevs_resolved:
    jmp eax
Fwd_auxGetNumDevs ENDP

PUBLIC Fwd_auxGetVolume
Fwd_auxGetVolume PROC
    push 20
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_auxGetVolume_resolved
    ret 8
Fwd_auxGetVolume_resolved:
    jmp eax
Fwd_auxGetVolume ENDP

PUBLIC Fwd_auxOutMessage
Fwd_auxOutMessage PROC
    push 21
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_auxOutMessage_resolved
    ret 16
Fwd_auxOutMessage_resolved:
    jmp eax
Fwd_auxOutMessage ENDP

PUBLIC Fwd_auxSetVolume
Fwd_auxSetVolume PROC
    push 22
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_auxSetVolume_resolved
    ret 8
Fwd_auxSetVolume_resolved:
    jmp eax
Fwd_auxSetVolume ENDP

PUBLIC Fwd_gfxAddGfx
Fwd_gfxAddGfx PROC
    push 23
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_gfxAddGfx_resolved
    ret
Fwd_gfxAddGfx_resolved:
    jmp eax
Fwd_gfxAddGfx ENDP

PUBLIC Fwd_gfxBatchChange
Fwd_gfxBatchChange PROC
    push 24
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_gfxBatchChange_resolved
    ret
Fwd_gfxBatchChange_resolved:
    jmp eax
Fwd_gfxBatchChange ENDP

PUBLIC Fwd_gfxCreateGfxFactoriesList
Fwd_gfxCreateGfxFactoriesList PROC
    push 25
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_gfxCreateGfxFactoriesList_resolved
    ret
Fwd_gfxCreateGfxFactoriesList_resolved:
    jmp eax
Fwd_gfxCreateGfxFactoriesList ENDP

PUBLIC Fwd_gfxCreateZoneFactoriesList
Fwd_gfxCreateZoneFactoriesList PROC
    push 26
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_gfxCreateZoneFactoriesList_resolved
    ret
Fwd_gfxCreateZoneFactoriesList_resolved:
    jmp eax
Fwd_gfxCreateZoneFactoriesList ENDP

PUBLIC Fwd_gfxDestroyDeviceInterfaceList
Fwd_gfxDestroyDeviceInterfaceList PROC
    push 27
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_gfxDestroyDeviceInterfaceList_resolved
    ret
Fwd_gfxDestroyDeviceInterfaceList_resolved:
    jmp eax
Fwd_gfxDestroyDeviceInterfaceList ENDP

PUBLIC Fwd_gfxEnumerateGfxs
Fwd_gfxEnumerateGfxs PROC
    push 28
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_gfxEnumerateGfxs_resolved
    ret
Fwd_gfxEnumerateGfxs_resolved:
    jmp eax
Fwd_gfxEnumerateGfxs ENDP

PUBLIC Fwd_gfxLogoff
Fwd_gfxLogoff PROC
    push 29
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_gfxLogoff_resolved
    ret
Fwd_gfxLogoff_resolved:
    jmp eax
Fwd_gfxLogoff ENDP

PUBLIC Fwd_gfxLogon
Fwd_gfxLogon PROC
    push 30
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_gfxLogon_resolved
    ret
Fwd_gfxLogon_resolved:
    jmp eax
Fwd_gfxLogon ENDP

PUBLIC Fwd_gfxModifyGfx
Fwd_gfxModifyGfx PROC
    push 31
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_gfxModifyGfx_resolved
    ret
Fwd_gfxModifyGfx_resolved:
    jmp eax
Fwd_gfxModifyGfx ENDP

PUBLIC Fwd_gfxOpenGfx
Fwd_gfxOpenGfx PROC
    push 32
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_gfxOpenGfx_resolved
    ret
Fwd_gfxOpenGfx_resolved:
    jmp eax
Fwd_gfxOpenGfx ENDP

PUBLIC Fwd_gfxRemoveGfx
Fwd_gfxRemoveGfx PROC
    push 33
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_gfxRemoveGfx_resolved
    ret
Fwd_gfxRemoveGfx_resolved:
    jmp eax
Fwd_gfxRemoveGfx ENDP

PUBLIC Fwd_joy32Message
Fwd_joy32Message PROC
    push 34
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_joy32Message_resolved
    ret
Fwd_joy32Message_resolved:
    jmp eax
Fwd_joy32Message ENDP

PUBLIC Fwd_joyConfigChanged
Fwd_joyConfigChanged PROC
    push 35
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_joyConfigChanged_resolved
    ret 4
Fwd_joyConfigChanged_resolved:
    jmp eax
Fwd_joyConfigChanged ENDP

PUBLIC Fwd_joyGetDevCapsA
Fwd_joyGetDevCapsA PROC
    push 36
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_joyGetDevCapsA_resolved
    ret 12
Fwd_joyGetDevCapsA_resolved:
    jmp eax
Fwd_joyGetDevCapsA ENDP

PUBLIC Fwd_joyGetDevCapsW
Fwd_joyGetDevCapsW PROC
    push 37
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_joyGetDevCapsW_resolved
    ret 12
Fwd_joyGetDevCapsW_resolved:
    jmp eax
Fwd_joyGetDevCapsW ENDP

PUBLIC Fwd_joyGetNumDevs
Fwd_joyGetNumDevs PROC
    push 38
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_joyGetNumDevs_resolved
    ret
Fwd_joyGetNumDevs_resolved:
    jmp eax
Fwd_joyGetNumDevs ENDP

PUBLIC Fwd_joyGetPos
Fwd_joyGetPos PROC
    push 39
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_joyGetPos_resolved
    ret 8
Fwd_joyGetPos_resolved:
    jmp eax
Fwd_joyGetPos ENDP

PUBLIC Fwd_joyGetPosEx
Fwd_joyGetPosEx PROC
    push 40
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_joyGetPosEx_resolved
    ret 8
Fwd_joyGetPosEx_resolved:
    jmp eax
Fwd_joyGetPosEx ENDP

PUBLIC Fwd_joyGetThreshold
Fwd_joyGetThreshold PROC
    push 41
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_joyGetThreshold_resolved
    ret 8
Fwd_joyGetThreshold_resolved:
    jmp eax
Fwd_joyGetThreshold ENDP

PUBLIC Fwd_joyReleaseCapture
Fwd_joyReleaseCapture PROC
    push 42
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_joyReleaseCapture_resolved
    ret 4
Fwd_joyReleaseCapture_resolved:
    jmp eax
Fwd_joyReleaseCapture ENDP

PUBLIC Fwd_joySetCapture
Fwd_joySetCapture PROC
    push 43
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_joySetCapture_resolved
    ret 16
Fwd_joySetCapture_resolved:
    jmp eax
Fwd_joySetCapture ENDP

PUBLIC Fwd_joySetThreshold
Fwd_joySetThreshold PROC
    push 44
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_joySetThreshold_resolved
    ret 8
Fwd_joySetThreshold_resolved:
    jmp eax
Fwd_joySetThreshold ENDP

PUBLIC Fwd_mci32Message
Fwd_mci32Message PROC
    push 45
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_mci32Message_resolved
    ret
Fwd_mci32Message_resolved:
    jmp eax
Fwd_mci32Message ENDP

PUBLIC Fwd_mciDriverNotify
Fwd_mciDriverNotify PROC
    push 46
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_mciDriverNotify_resolved
    ret 12
Fwd_mciDriverNotify_resolved:
    jmp eax
Fwd_mciDriverNotify ENDP

PUBLIC Fwd_mciDriverYield
Fwd_mciDriverYield PROC
    push 47
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_mciDriverYield_resolved
    ret 4
Fwd_mciDriverYield_resolved:
    jmp eax
Fwd_mciDriverYield ENDP

PUBLIC Fwd_mciFreeCommandResource
Fwd_mciFreeCommandResource PROC
    push 48
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_mciFreeCommandResource_resolved
    ret 4
Fwd_mciFreeCommandResource_resolved:
    jmp eax
Fwd_mciFreeCommandResource ENDP

PUBLIC Fwd_mciGetCreatorTask
Fwd_mciGetCreatorTask PROC
    push 49
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_mciGetCreatorTask_resolved
    ret 4
Fwd_mciGetCreatorTask_resolved:
    jmp eax
Fwd_mciGetCreatorTask ENDP

PUBLIC Fwd_mciGetDeviceIDA
Fwd_mciGetDeviceIDA PROC
    push 50
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_mciGetDeviceIDA_resolved
    ret 4
Fwd_mciGetDeviceIDA_resolved:
    jmp eax
Fwd_mciGetDeviceIDA ENDP

PUBLIC Fwd_mciGetDeviceIDFromElementIDA
Fwd_mciGetDeviceIDFromElementIDA PROC
    push 51
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_mciGetDeviceIDFromElementIDA_resolved
    ret 8
Fwd_mciGetDeviceIDFromElementIDA_resolved:
    jmp eax
Fwd_mciGetDeviceIDFromElementIDA ENDP

PUBLIC Fwd_mciGetDeviceIDFromElementIDW
Fwd_mciGetDeviceIDFromElementIDW PROC
    push 52
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_mciGetDeviceIDFromElementIDW_resolved
    ret 8
Fwd_mciGetDeviceIDFromElementIDW_resolved:
    jmp eax
Fwd_mciGetDeviceIDFromElementIDW ENDP

PUBLIC Fwd_mciGetDeviceIDW
Fwd_mciGetDeviceIDW PROC
    push 53
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_mciGetDeviceIDW_resolved
    ret 4
Fwd_mciGetDeviceIDW_resolved:
    jmp eax
Fwd_mciGetDeviceIDW ENDP

PUBLIC Fwd_mciGetDriverData
Fwd_mciGetDriverData PROC
    push 54
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_mciGetDriverData_resolved
    ret 4
Fwd_mciGetDriverData_resolved:
    jmp eax
Fwd_mciGetDriverData ENDP

PUBLIC Fwd_mciGetErrorStringA
Fwd_mciGetErrorStringA PROC
    push 55
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_mciGetErrorStringA_resolved
    ret 12
Fwd_mciGetErrorStringA_resolved:
    jmp eax
Fwd_mciGetErrorStringA ENDP

PUBLIC Fwd_mciGetErrorStringW
Fwd_mciGetErrorStringW PROC
    push 56
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_mciGetErrorStringW_resolved
    ret 12
Fwd_mciGetErrorStringW_resolved:
    jmp eax
Fwd_mciGetErrorStringW ENDP

PUBLIC Fwd_mciGetYieldProc
Fwd_mciGetYieldProc PROC
    push 57
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_mciGetYieldProc_resolved
    ret 8
Fwd_mciGetYieldProc_resolved:
    jmp eax
Fwd_mciGetYieldProc ENDP

PUBLIC Fwd_mciLoadCommandResource
Fwd_mciLoadCommandResource PROC
    push 58
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_mciLoadCommandResource_resolved
    ret 12
Fwd_mciLoadCommandResource_resolved:
    jmp eax
Fwd_mciLoadCommandResource ENDP

PUBLIC Fwd_mciSendCommandW
Fwd_mciSendCommandW PROC
    push 59
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_mciSendCommandW_resolved
    ret 16
Fwd_mciSendCommandW_resolved:
    jmp eax
Fwd_mciSendCommandW ENDP

PUBLIC Fwd_mciSetDriverData
Fwd_mciSetDriverData PROC
    push 60
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_mciSetDriverData_resolved
    ret 8
Fwd_mciSetDriverData_resolved:
    jmp eax
Fwd_mciSetDriverData ENDP

PUBLIC Fwd_mciSetYieldProc
Fwd_mciSetYieldProc PROC
    push 61
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_mciSetYieldProc_resolved
    ret 12
Fwd_mciSetYieldProc_resolved:
    jmp eax
Fwd_mciSetYieldProc ENDP

PUBLIC Fwd_mid32Message
Fwd_mid32Message PROC
    push 62
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_mid32Message_resolved
    ret
Fwd_mid32Message_resolved:
    jmp eax
Fwd_mid32Message ENDP

PUBLIC Fwd_midiConnect
Fwd_midiConnect PROC
    push 63
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_midiConnect_resolved
    ret 12
Fwd_midiConnect_resolved:
    jmp eax
Fwd_midiConnect ENDP

PUBLIC Fwd_midiDisconnect
Fwd_midiDisconnect PROC
    push 64
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_midiDisconnect_resolved
    ret 12
Fwd_midiDisconnect_resolved:
    jmp eax
Fwd_midiDisconnect ENDP

PUBLIC Fwd_midiInAddBuffer
Fwd_midiInAddBuffer PROC
    push 65
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_midiInAddBuffer_resolved
    ret 12
Fwd_midiInAddBuffer_resolved:
    jmp eax
Fwd_midiInAddBuffer ENDP

PUBLIC Fwd_midiInClose
Fwd_midiInClose PROC
    push 66
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_midiInClose_resolved
    ret 4
Fwd_midiInClose_resolved:
    jmp eax
Fwd_midiInClose ENDP

PUBLIC Fwd_midiInGetDevCapsA
Fwd_midiInGetDevCapsA PROC
    push 67
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_midiInGetDevCapsA_resolved
    ret 12
Fwd_midiInGetDevCapsA_resolved:
    jmp eax
Fwd_midiInGetDevCapsA ENDP

PUBLIC Fwd_midiInGetDevCapsW
Fwd_midiInGetDevCapsW PROC
    push 68
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_midiInGetDevCapsW_resolved
    ret 12
Fwd_midiInGetDevCapsW_resolved:
    jmp eax
Fwd_midiInGetDevCapsW ENDP

PUBLIC Fwd_midiInGetErrorTextA
Fwd_midiInGetErrorTextA PROC
    push 69
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_midiInGetErrorTextA_resolved
    ret 12
Fwd_midiInGetErrorTextA_resolved:
    jmp eax
Fwd_midiInGetErrorTextA ENDP

PUBLIC Fwd_midiInGetErrorTextW
Fwd_midiInGetErrorTextW PROC
    push 70
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_midiInGetErrorTextW_resolved
    ret 12
Fwd_midiInGetErrorTextW_resolved:
    jmp eax
Fwd_midiInGetErrorTextW ENDP

PUBLIC Fwd_midiInGetID
Fwd_midiInGetID PROC
    push 71
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_midiInGetID_resolved
    ret 8
Fwd_midiInGetID_resolved:
    jmp eax
Fwd_midiInGetID ENDP

PUBLIC Fwd_midiInGetNumDevs
Fwd_midiInGetNumDevs PROC
    push 72
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_midiInGetNumDevs_resolved
    ret
Fwd_midiInGetNumDevs_resolved:
    jmp eax
Fwd_midiInGetNumDevs ENDP

PUBLIC Fwd_midiInMessage
Fwd_midiInMessage PROC
    push 73
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_midiInMessage_resolved
    ret 16
Fwd_midiInMessage_resolved:
    jmp eax
Fwd_midiInMessage ENDP

PUBLIC Fwd_midiInOpen
Fwd_midiInOpen PROC
    push 74
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_midiInOpen_resolved
    ret 20
Fwd_midiInOpen_resolved:
    jmp eax
Fwd_midiInOpen ENDP

PUBLIC Fwd_midiInPrepareHeader
Fwd_midiInPrepareHeader PROC
    push 75
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_midiInPrepareHeader_resolved
    ret 12
Fwd_midiInPrepareHeader_resolved:
    jmp eax
Fwd_midiInPrepareHeader ENDP

PUBLIC Fwd_midiInReset
Fwd_midiInReset PROC
    push 76
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_midiInReset_resolved
    ret 4
Fwd_midiInReset_resolved:
    jmp eax
Fwd_midiInReset ENDP

PUBLIC Fwd_midiInStart
Fwd_midiInStart PROC
    push 77
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_midiInStart_resolved
    ret 4
Fwd_midiInStart_resolved:
    jmp eax
Fwd_midiInStart ENDP

PUBLIC Fwd_midiInStop
Fwd_midiInStop PROC
    push 78
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_midiInStop_resolved
    ret 4
Fwd_midiInStop_resolved:
    jmp eax
Fwd_midiInStop ENDP

PUBLIC Fwd_midiInUnprepareHeader
Fwd_midiInUnprepareHeader PROC
    push 79
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_midiInUnprepareHeader_resolved
    ret 12
Fwd_midiInUnprepareHeader_resolved:
    jmp eax
Fwd_midiInUnprepareHeader ENDP

PUBLIC Fwd_midiOutCacheDrumPatches
Fwd_midiOutCacheDrumPatches PROC
    push 80
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_midiOutCacheDrumPatches_resolved
    ret 16
Fwd_midiOutCacheDrumPatches_resolved:
    jmp eax
Fwd_midiOutCacheDrumPatches ENDP

PUBLIC Fwd_midiOutCachePatches
Fwd_midiOutCachePatches PROC
    push 81
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_midiOutCachePatches_resolved
    ret 16
Fwd_midiOutCachePatches_resolved:
    jmp eax
Fwd_midiOutCachePatches ENDP

PUBLIC Fwd_midiOutClose
Fwd_midiOutClose PROC
    push 82
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_midiOutClose_resolved
    ret 4
Fwd_midiOutClose_resolved:
    jmp eax
Fwd_midiOutClose ENDP

PUBLIC Fwd_midiOutGetDevCapsA
Fwd_midiOutGetDevCapsA PROC
    push 83
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_midiOutGetDevCapsA_resolved
    ret 12
Fwd_midiOutGetDevCapsA_resolved:
    jmp eax
Fwd_midiOutGetDevCapsA ENDP

PUBLIC Fwd_midiOutGetDevCapsW
Fwd_midiOutGetDevCapsW PROC
    push 84
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_midiOutGetDevCapsW_resolved
    ret 12
Fwd_midiOutGetDevCapsW_resolved:
    jmp eax
Fwd_midiOutGetDevCapsW ENDP

PUBLIC Fwd_midiOutGetErrorTextA
Fwd_midiOutGetErrorTextA PROC
    push 85
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_midiOutGetErrorTextA_resolved
    ret 12
Fwd_midiOutGetErrorTextA_resolved:
    jmp eax
Fwd_midiOutGetErrorTextA ENDP

PUBLIC Fwd_midiOutGetErrorTextW
Fwd_midiOutGetErrorTextW PROC
    push 86
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_midiOutGetErrorTextW_resolved
    ret 12
Fwd_midiOutGetErrorTextW_resolved:
    jmp eax
Fwd_midiOutGetErrorTextW ENDP

PUBLIC Fwd_midiOutGetID
Fwd_midiOutGetID PROC
    push 87
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_midiOutGetID_resolved
    ret 8
Fwd_midiOutGetID_resolved:
    jmp eax
Fwd_midiOutGetID ENDP

PUBLIC Fwd_midiOutGetNumDevs
Fwd_midiOutGetNumDevs PROC
    push 88
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_midiOutGetNumDevs_resolved
    ret
Fwd_midiOutGetNumDevs_resolved:
    jmp eax
Fwd_midiOutGetNumDevs ENDP

PUBLIC Fwd_midiOutGetVolume
Fwd_midiOutGetVolume PROC
    push 89
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_midiOutGetVolume_resolved
    ret 8
Fwd_midiOutGetVolume_resolved:
    jmp eax
Fwd_midiOutGetVolume ENDP

PUBLIC Fwd_midiOutLongMsg
Fwd_midiOutLongMsg PROC
    push 90
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_midiOutLongMsg_resolved
    ret 12
Fwd_midiOutLongMsg_resolved:
    jmp eax
Fwd_midiOutLongMsg ENDP

PUBLIC Fwd_midiOutMessage
Fwd_midiOutMessage PROC
    push 91
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_midiOutMessage_resolved
    ret 16
Fwd_midiOutMessage_resolved:
    jmp eax
Fwd_midiOutMessage ENDP

PUBLIC Fwd_midiOutOpen
Fwd_midiOutOpen PROC
    push 92
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_midiOutOpen_resolved
    ret 20
Fwd_midiOutOpen_resolved:
    jmp eax
Fwd_midiOutOpen ENDP

PUBLIC Fwd_midiOutPrepareHeader
Fwd_midiOutPrepareHeader PROC
    push 93
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_midiOutPrepareHeader_resolved
    ret 12
Fwd_midiOutPrepareHeader_resolved:
    jmp eax
Fwd_midiOutPrepareHeader ENDP

PUBLIC Fwd_midiOutReset
Fwd_midiOutReset PROC
    push 94
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_midiOutReset_resolved
    ret 4
Fwd_midiOutReset_resolved:
    jmp eax
Fwd_midiOutReset ENDP

PUBLIC Fwd_midiOutSetVolume
Fwd_midiOutSetVolume PROC
    push 95
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_midiOutSetVolume_resolved
    ret 8
Fwd_midiOutSetVolume_resolved:
    jmp eax
Fwd_midiOutSetVolume ENDP

PUBLIC Fwd_midiOutShortMsg
Fwd_midiOutShortMsg PROC
    push 96
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_midiOutShortMsg_resolved
    ret 8
Fwd_midiOutShortMsg_resolved:
    jmp eax
Fwd_midiOutShortMsg ENDP

PUBLIC Fwd_midiOutUnprepareHeader
Fwd_midiOutUnprepareHeader PROC
    push 97
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_midiOutUnprepareHeader_resolved
    ret 12
Fwd_midiOutUnprepareHeader_resolved:
    jmp eax
Fwd_midiOutUnprepareHeader ENDP

PUBLIC Fwd_midiStreamClose
Fwd_midiStreamClose PROC
    push 98
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_midiStreamClose_resolved
    ret 4
Fwd_midiStreamClose_resolved:
    jmp eax
Fwd_midiStreamClose ENDP

PUBLIC Fwd_midiStreamOpen
Fwd_midiStreamOpen PROC
    push 99
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_midiStreamOpen_resolved
    ret 24
Fwd_midiStreamOpen_resolved:
    jmp eax
Fwd_midiStreamOpen ENDP

PUBLIC Fwd_midiStreamOut
Fwd_midiStreamOut PROC
    push 100
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_midiStreamOut_resolved
    ret 12
Fwd_midiStreamOut_resolved:
    jmp eax
Fwd_midiStreamOut ENDP

PUBLIC Fwd_midiStreamPause
Fwd_midiStreamPause PROC
    push 101
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_midiStreamPause_resolved
    ret 4
Fwd_midiStreamPause_resolved:
    jmp eax
Fwd_midiStreamPause ENDP

PUBLIC Fwd_midiStreamPosition
Fwd_midiStreamPosition PROC
    push 102
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_midiStreamPosition_resolved
    ret 12
Fwd_midiStreamPosition_resolved:
    jmp eax
Fwd_midiStreamPosition ENDP

PUBLIC Fwd_midiStreamProperty
Fwd_midiStreamProperty PROC
    push 103
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_midiStreamProperty_resolved
    ret 12
Fwd_midiStreamProperty_resolved:
    jmp eax
Fwd_midiStreamProperty ENDP

PUBLIC Fwd_midiStreamRestart
Fwd_midiStreamRestart PROC
    push 104
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_midiStreamRestart_resolved
    ret 4
Fwd_midiStreamRestart_resolved:
    jmp eax
Fwd_midiStreamRestart ENDP

PUBLIC Fwd_midiStreamStop
Fwd_midiStreamStop PROC
    push 105
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_midiStreamStop_resolved
    ret 4
Fwd_midiStreamStop_resolved:
    jmp eax
Fwd_midiStreamStop ENDP

PUBLIC Fwd_mixerClose
Fwd_mixerClose PROC
    push 106
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_mixerClose_resolved
    ret 4
Fwd_mixerClose_resolved:
    jmp eax
Fwd_mixerClose ENDP

PUBLIC Fwd_mixerGetControlDetailsA
Fwd_mixerGetControlDetailsA PROC
    push 107
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_mixerGetControlDetailsA_resolved
    ret 12
Fwd_mixerGetControlDetailsA_resolved:
    jmp eax
Fwd_mixerGetControlDetailsA ENDP

PUBLIC Fwd_mixerGetControlDetailsW
Fwd_mixerGetControlDetailsW PROC
    push 108
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_mixerGetControlDetailsW_resolved
    ret 12
Fwd_mixerGetControlDetailsW_resolved:
    jmp eax
Fwd_mixerGetControlDetailsW ENDP

PUBLIC Fwd_mixerGetDevCapsA
Fwd_mixerGetDevCapsA PROC
    push 109
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_mixerGetDevCapsA_resolved
    ret 12
Fwd_mixerGetDevCapsA_resolved:
    jmp eax
Fwd_mixerGetDevCapsA ENDP

PUBLIC Fwd_mixerGetDevCapsW
Fwd_mixerGetDevCapsW PROC
    push 110
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_mixerGetDevCapsW_resolved
    ret 12
Fwd_mixerGetDevCapsW_resolved:
    jmp eax
Fwd_mixerGetDevCapsW ENDP

PUBLIC Fwd_mixerGetID
Fwd_mixerGetID PROC
    push 111
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_mixerGetID_resolved
    ret 12
Fwd_mixerGetID_resolved:
    jmp eax
Fwd_mixerGetID ENDP

PUBLIC Fwd_mixerGetLineControlsA
Fwd_mixerGetLineControlsA PROC
    push 112
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_mixerGetLineControlsA_resolved
    ret 12
Fwd_mixerGetLineControlsA_resolved:
    jmp eax
Fwd_mixerGetLineControlsA ENDP

PUBLIC Fwd_mixerGetLineControlsW
Fwd_mixerGetLineControlsW PROC
    push 113
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_mixerGetLineControlsW_resolved
    ret 12
Fwd_mixerGetLineControlsW_resolved:
    jmp eax
Fwd_mixerGetLineControlsW ENDP

PUBLIC Fwd_mixerGetLineInfoA
Fwd_mixerGetLineInfoA PROC
    push 114
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_mixerGetLineInfoA_resolved
    ret 12
Fwd_mixerGetLineInfoA_resolved:
    jmp eax
Fwd_mixerGetLineInfoA ENDP

PUBLIC Fwd_mixerGetLineInfoW
Fwd_mixerGetLineInfoW PROC
    push 115
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_mixerGetLineInfoW_resolved
    ret 12
Fwd_mixerGetLineInfoW_resolved:
    jmp eax
Fwd_mixerGetLineInfoW ENDP

PUBLIC Fwd_mixerGetNumDevs
Fwd_mixerGetNumDevs PROC
    push 116
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_mixerGetNumDevs_resolved
    ret
Fwd_mixerGetNumDevs_resolved:
    jmp eax
Fwd_mixerGetNumDevs ENDP

PUBLIC Fwd_mixerMessage
Fwd_mixerMessage PROC
    push 117
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_mixerMessage_resolved
    ret 16
Fwd_mixerMessage_resolved:
    jmp eax
Fwd_mixerMessage ENDP

PUBLIC Fwd_mixerOpen
Fwd_mixerOpen PROC
    push 118
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_mixerOpen_resolved
    ret 20
Fwd_mixerOpen_resolved:
    jmp eax
Fwd_mixerOpen ENDP

PUBLIC Fwd_mixerSetControlDetails
Fwd_mixerSetControlDetails PROC
    push 119
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_mixerSetControlDetails_resolved
    ret 12
Fwd_mixerSetControlDetails_resolved:
    jmp eax
Fwd_mixerSetControlDetails ENDP

PUBLIC Fwd_mmDrvInstall
Fwd_mmDrvInstall PROC
    push 120
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_mmDrvInstall_resolved
    ret
Fwd_mmDrvInstall_resolved:
    jmp eax
Fwd_mmDrvInstall ENDP

PUBLIC Fwd_mmGetCurrentTask
Fwd_mmGetCurrentTask PROC
    push 121
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_mmGetCurrentTask_resolved
    ret
Fwd_mmGetCurrentTask_resolved:
    jmp eax
Fwd_mmGetCurrentTask ENDP

PUBLIC Fwd_mmTaskBlock
Fwd_mmTaskBlock PROC
    push 122
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_mmTaskBlock_resolved
    ret 4
Fwd_mmTaskBlock_resolved:
    jmp eax
Fwd_mmTaskBlock ENDP

PUBLIC Fwd_mmTaskCreate
Fwd_mmTaskCreate PROC
    push 123
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_mmTaskCreate_resolved
    ret 12
Fwd_mmTaskCreate_resolved:
    jmp eax
Fwd_mmTaskCreate ENDP

PUBLIC Fwd_mmTaskSignal
Fwd_mmTaskSignal PROC
    push 124
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_mmTaskSignal_resolved
    ret 4
Fwd_mmTaskSignal_resolved:
    jmp eax
Fwd_mmTaskSignal ENDP

PUBLIC Fwd_mmTaskYield
Fwd_mmTaskYield PROC
    push 125
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_mmTaskYield_resolved
    ret
Fwd_mmTaskYield_resolved:
    jmp eax
Fwd_mmTaskYield ENDP

PUBLIC Fwd_mmioAdvance
Fwd_mmioAdvance PROC
    push 126
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_mmioAdvance_resolved
    ret 12
Fwd_mmioAdvance_resolved:
    jmp eax
Fwd_mmioAdvance ENDP

PUBLIC Fwd_mmioAscend
Fwd_mmioAscend PROC
    push 127
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_mmioAscend_resolved
    ret 12
Fwd_mmioAscend_resolved:
    jmp eax
Fwd_mmioAscend ENDP

PUBLIC Fwd_mmioClose
Fwd_mmioClose PROC
    push 128
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_mmioClose_resolved
    ret 8
Fwd_mmioClose_resolved:
    jmp eax
Fwd_mmioClose ENDP

PUBLIC Fwd_mmioCreateChunk
Fwd_mmioCreateChunk PROC
    push 129
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_mmioCreateChunk_resolved
    ret 12
Fwd_mmioCreateChunk_resolved:
    jmp eax
Fwd_mmioCreateChunk ENDP

PUBLIC Fwd_mmioDescend
Fwd_mmioDescend PROC
    push 130
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_mmioDescend_resolved
    ret 16
Fwd_mmioDescend_resolved:
    jmp eax
Fwd_mmioDescend ENDP

PUBLIC Fwd_mmioFlush
Fwd_mmioFlush PROC
    push 131
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_mmioFlush_resolved
    ret 8
Fwd_mmioFlush_resolved:
    jmp eax
Fwd_mmioFlush ENDP

PUBLIC Fwd_mmioGetInfo
Fwd_mmioGetInfo PROC
    push 132
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_mmioGetInfo_resolved
    ret 12
Fwd_mmioGetInfo_resolved:
    jmp eax
Fwd_mmioGetInfo ENDP

PUBLIC Fwd_mmioInstallIOProcA
Fwd_mmioInstallIOProcA PROC
    push 133
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_mmioInstallIOProcA_resolved
    ret 12
Fwd_mmioInstallIOProcA_resolved:
    jmp eax
Fwd_mmioInstallIOProcA ENDP

PUBLIC Fwd_mmioInstallIOProcW
Fwd_mmioInstallIOProcW PROC
    push 134
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_mmioInstallIOProcW_resolved
    ret 12
Fwd_mmioInstallIOProcW_resolved:
    jmp eax
Fwd_mmioInstallIOProcW ENDP

PUBLIC Fwd_mmioOpenA
Fwd_mmioOpenA PROC
    push 135
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_mmioOpenA_resolved
    ret 12
Fwd_mmioOpenA_resolved:
    jmp eax
Fwd_mmioOpenA ENDP

PUBLIC Fwd_mmioOpenW
Fwd_mmioOpenW PROC
    push 136
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_mmioOpenW_resolved
    ret 12
Fwd_mmioOpenW_resolved:
    jmp eax
Fwd_mmioOpenW ENDP

PUBLIC Fwd_mmioRead
Fwd_mmioRead PROC
    push 137
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_mmioRead_resolved
    ret 12
Fwd_mmioRead_resolved:
    jmp eax
Fwd_mmioRead ENDP

PUBLIC Fwd_mmioRenameA
Fwd_mmioRenameA PROC
    push 138
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_mmioRenameA_resolved
    ret 16
Fwd_mmioRenameA_resolved:
    jmp eax
Fwd_mmioRenameA ENDP

PUBLIC Fwd_mmioRenameW
Fwd_mmioRenameW PROC
    push 139
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_mmioRenameW_resolved
    ret 16
Fwd_mmioRenameW_resolved:
    jmp eax
Fwd_mmioRenameW ENDP

PUBLIC Fwd_mmioSeek
Fwd_mmioSeek PROC
    push 140
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_mmioSeek_resolved
    ret 12
Fwd_mmioSeek_resolved:
    jmp eax
Fwd_mmioSeek ENDP

PUBLIC Fwd_mmioSendMessage
Fwd_mmioSendMessage PROC
    push 141
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_mmioSendMessage_resolved
    ret 16
Fwd_mmioSendMessage_resolved:
    jmp eax
Fwd_mmioSendMessage ENDP

PUBLIC Fwd_mmioSetBuffer
Fwd_mmioSetBuffer PROC
    push 142
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_mmioSetBuffer_resolved
    ret 16
Fwd_mmioSetBuffer_resolved:
    jmp eax
Fwd_mmioSetBuffer ENDP

PUBLIC Fwd_mmioSetInfo
Fwd_mmioSetInfo PROC
    push 143
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_mmioSetInfo_resolved
    ret 12
Fwd_mmioSetInfo_resolved:
    jmp eax
Fwd_mmioSetInfo ENDP

PUBLIC Fwd_mmioStringToFOURCCA
Fwd_mmioStringToFOURCCA PROC
    push 144
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_mmioStringToFOURCCA_resolved
    ret 8
Fwd_mmioStringToFOURCCA_resolved:
    jmp eax
Fwd_mmioStringToFOURCCA ENDP

PUBLIC Fwd_mmioStringToFOURCCW
Fwd_mmioStringToFOURCCW PROC
    push 145
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_mmioStringToFOURCCW_resolved
    ret 8
Fwd_mmioStringToFOURCCW_resolved:
    jmp eax
Fwd_mmioStringToFOURCCW ENDP

PUBLIC Fwd_mmioWrite
Fwd_mmioWrite PROC
    push 146
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_mmioWrite_resolved
    ret 12
Fwd_mmioWrite_resolved:
    jmp eax
Fwd_mmioWrite ENDP

PUBLIC Fwd_mmsystemGetVersion
Fwd_mmsystemGetVersion PROC
    push 147
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_mmsystemGetVersion_resolved
    ret
Fwd_mmsystemGetVersion_resolved:
    jmp eax
Fwd_mmsystemGetVersion ENDP

PUBLIC Fwd_mod32Message
Fwd_mod32Message PROC
    push 148
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_mod32Message_resolved
    ret
Fwd_mod32Message_resolved:
    jmp eax
Fwd_mod32Message ENDP

PUBLIC Fwd_mxd32Message
Fwd_mxd32Message PROC
    push 149
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_mxd32Message_resolved
    ret
Fwd_mxd32Message_resolved:
    jmp eax
Fwd_mxd32Message ENDP

PUBLIC Fwd_sndPlaySoundW
Fwd_sndPlaySoundW PROC
    push 150
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_sndPlaySoundW_resolved
    ret 8
Fwd_sndPlaySoundW_resolved:
    jmp eax
Fwd_sndPlaySoundW ENDP

PUBLIC Fwd_tid32Message
Fwd_tid32Message PROC
    push 151
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_tid32Message_resolved
    ret
Fwd_tid32Message_resolved:
    jmp eax
Fwd_tid32Message ENDP

PUBLIC Fwd_timeGetSystemTime
Fwd_timeGetSystemTime PROC
    push 152
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_timeGetSystemTime_resolved
    ret 8
Fwd_timeGetSystemTime_resolved:
    jmp eax
Fwd_timeGetSystemTime ENDP

PUBLIC Fwd_waveInAddBuffer
Fwd_waveInAddBuffer PROC
    push 153
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_waveInAddBuffer_resolved
    ret 12
Fwd_waveInAddBuffer_resolved:
    jmp eax
Fwd_waveInAddBuffer ENDP

PUBLIC Fwd_waveInClose
Fwd_waveInClose PROC
    push 154
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_waveInClose_resolved
    ret 4
Fwd_waveInClose_resolved:
    jmp eax
Fwd_waveInClose ENDP

PUBLIC Fwd_waveInGetDevCapsA
Fwd_waveInGetDevCapsA PROC
    push 155
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_waveInGetDevCapsA_resolved
    ret 12
Fwd_waveInGetDevCapsA_resolved:
    jmp eax
Fwd_waveInGetDevCapsA ENDP

PUBLIC Fwd_waveInGetDevCapsW
Fwd_waveInGetDevCapsW PROC
    push 156
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_waveInGetDevCapsW_resolved
    ret 12
Fwd_waveInGetDevCapsW_resolved:
    jmp eax
Fwd_waveInGetDevCapsW ENDP

PUBLIC Fwd_waveInGetErrorTextA
Fwd_waveInGetErrorTextA PROC
    push 157
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_waveInGetErrorTextA_resolved
    ret 12
Fwd_waveInGetErrorTextA_resolved:
    jmp eax
Fwd_waveInGetErrorTextA ENDP

PUBLIC Fwd_waveInGetErrorTextW
Fwd_waveInGetErrorTextW PROC
    push 158
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_waveInGetErrorTextW_resolved
    ret 12
Fwd_waveInGetErrorTextW_resolved:
    jmp eax
Fwd_waveInGetErrorTextW ENDP

PUBLIC Fwd_waveInGetID
Fwd_waveInGetID PROC
    push 159
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_waveInGetID_resolved
    ret 8
Fwd_waveInGetID_resolved:
    jmp eax
Fwd_waveInGetID ENDP

PUBLIC Fwd_waveInGetNumDevs
Fwd_waveInGetNumDevs PROC
    push 160
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_waveInGetNumDevs_resolved
    ret
Fwd_waveInGetNumDevs_resolved:
    jmp eax
Fwd_waveInGetNumDevs ENDP

PUBLIC Fwd_waveInGetPosition
Fwd_waveInGetPosition PROC
    push 161
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_waveInGetPosition_resolved
    ret 12
Fwd_waveInGetPosition_resolved:
    jmp eax
Fwd_waveInGetPosition ENDP

PUBLIC Fwd_waveInMessage
Fwd_waveInMessage PROC
    push 162
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_waveInMessage_resolved
    ret 16
Fwd_waveInMessage_resolved:
    jmp eax
Fwd_waveInMessage ENDP

PUBLIC Fwd_waveInOpen
Fwd_waveInOpen PROC
    push 163
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_waveInOpen_resolved
    ret 24
Fwd_waveInOpen_resolved:
    jmp eax
Fwd_waveInOpen ENDP

PUBLIC Fwd_waveInPrepareHeader
Fwd_waveInPrepareHeader PROC
    push 164
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_waveInPrepareHeader_resolved
    ret 12
Fwd_waveInPrepareHeader_resolved:
    jmp eax
Fwd_waveInPrepareHeader ENDP

PUBLIC Fwd_waveInReset
Fwd_waveInReset PROC
    push 165
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_waveInReset_resolved
    ret 4
Fwd_waveInReset_resolved:
    jmp eax
Fwd_waveInReset ENDP

PUBLIC Fwd_waveInStart
Fwd_waveInStart PROC
    push 166
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_waveInStart_resolved
    ret 4
Fwd_waveInStart_resolved:
    jmp eax
Fwd_waveInStart ENDP

PUBLIC Fwd_waveInStop
Fwd_waveInStop PROC
    push 167
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_waveInStop_resolved
    ret 4
Fwd_waveInStop_resolved:
    jmp eax
Fwd_waveInStop ENDP

PUBLIC Fwd_waveInUnprepareHeader
Fwd_waveInUnprepareHeader PROC
    push 168
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_waveInUnprepareHeader_resolved
    ret 12
Fwd_waveInUnprepareHeader_resolved:
    jmp eax
Fwd_waveInUnprepareHeader ENDP

PUBLIC Fwd_winmmDbgOut
Fwd_winmmDbgOut PROC
    push 169
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_winmmDbgOut_resolved
    ret
Fwd_winmmDbgOut_resolved:
    jmp eax
Fwd_winmmDbgOut ENDP

PUBLIC Fwd_winmmSetDebugLevel
Fwd_winmmSetDebugLevel PROC
    push 170
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_winmmSetDebugLevel_resolved
    ret
Fwd_winmmSetDebugLevel_resolved:
    jmp eax
Fwd_winmmSetDebugLevel ENDP

PUBLIC Fwd_wid32Message
Fwd_wid32Message PROC
    push 171
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_wid32Message_resolved
    ret
Fwd_wid32Message_resolved:
    jmp eax
Fwd_wid32Message ENDP

PUBLIC Fwd_wod32Message
Fwd_wod32Message PROC
    push 172
    call TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_wod32Message_resolved
    ret
Fwd_wod32Message_resolved:
    jmp eax
Fwd_wod32Message ENDP

PUBLIC Fwd_Ordinal2
Fwd_Ordinal2 PROC
    push 2
    call TraceResolveForwardedWinmmOrdinal
    add esp, 4
    test eax, eax
    jnz Fwd_Ordinal2_resolved
    ret 12
Fwd_Ordinal2_resolved:
    jmp eax
Fwd_Ordinal2 ENDP

END
