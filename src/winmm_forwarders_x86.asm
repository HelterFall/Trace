.386
.model flat
option casemap:none

EXTERN _TraceResolveForwardedWinmm:PROC

.code

PUBLIC _Fwd_mciExecute
_Fwd_mciExecute PROC
    push 0
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_mciExecute_resolved
    ret 4
Fwd_mciExecute_resolved:
    jmp eax
_Fwd_mciExecute ENDP

PUBLIC _Fwd_CloseDriver
_Fwd_CloseDriver PROC
    push 1
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_CloseDriver_resolved
    ret 12
Fwd_CloseDriver_resolved:
    jmp eax
_Fwd_CloseDriver ENDP

PUBLIC _Fwd_DefDriverProc
_Fwd_DefDriverProc PROC
    push 2
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_DefDriverProc_resolved
    ret 20
Fwd_DefDriverProc_resolved:
    jmp eax
_Fwd_DefDriverProc ENDP

PUBLIC _Fwd_DriverCallback
_Fwd_DriverCallback PROC
    push 3
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_DriverCallback_resolved
    ret 28
Fwd_DriverCallback_resolved:
    jmp eax
_Fwd_DriverCallback ENDP

PUBLIC _Fwd_DrvGetModuleHandle
_Fwd_DrvGetModuleHandle PROC
    push 4
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_DrvGetModuleHandle_resolved
    ret 4
Fwd_DrvGetModuleHandle_resolved:
    jmp eax
_Fwd_DrvGetModuleHandle ENDP

PUBLIC _Fwd_GetDriverModuleHandle
_Fwd_GetDriverModuleHandle PROC
    push 5
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_GetDriverModuleHandle_resolved
    ret 4
Fwd_GetDriverModuleHandle_resolved:
    jmp eax
_Fwd_GetDriverModuleHandle ENDP

PUBLIC _Fwd_MigrateAllDrivers
_Fwd_MigrateAllDrivers PROC
    push 6
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_MigrateAllDrivers_resolved
    ret
Fwd_MigrateAllDrivers_resolved:
    jmp eax
_Fwd_MigrateAllDrivers ENDP

PUBLIC _Fwd_MigrateSoundEvents
_Fwd_MigrateSoundEvents PROC
    push 7
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_MigrateSoundEvents_resolved
    ret
Fwd_MigrateSoundEvents_resolved:
    jmp eax
_Fwd_MigrateSoundEvents ENDP

PUBLIC _Fwd_NotifyCallbackData
_Fwd_NotifyCallbackData PROC
    push 8
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_NotifyCallbackData_resolved
    ret
Fwd_NotifyCallbackData_resolved:
    jmp eax
_Fwd_NotifyCallbackData ENDP

PUBLIC _Fwd_OpenDriver
_Fwd_OpenDriver PROC
    push 9
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_OpenDriver_resolved
    ret 12
Fwd_OpenDriver_resolved:
    jmp eax
_Fwd_OpenDriver ENDP

PUBLIC _Fwd_SendDriverMessage
_Fwd_SendDriverMessage PROC
    push 10
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_SendDriverMessage_resolved
    ret 16
Fwd_SendDriverMessage_resolved:
    jmp eax
_Fwd_SendDriverMessage ENDP

PUBLIC _Fwd_WOW32DriverCallback
_Fwd_WOW32DriverCallback PROC
    push 11
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_WOW32DriverCallback_resolved
    ret
Fwd_WOW32DriverCallback_resolved:
    jmp eax
_Fwd_WOW32DriverCallback ENDP

PUBLIC _Fwd_WOW32ResolveMultiMediaHandle
_Fwd_WOW32ResolveMultiMediaHandle PROC
    push 12
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_WOW32ResolveMultiMediaHandle_resolved
    ret
Fwd_WOW32ResolveMultiMediaHandle_resolved:
    jmp eax
_Fwd_WOW32ResolveMultiMediaHandle ENDP

PUBLIC _Fwd_WOWAppExit
_Fwd_WOWAppExit PROC
    push 13
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_WOWAppExit_resolved
    ret
Fwd_WOWAppExit_resolved:
    jmp eax
_Fwd_WOWAppExit ENDP

PUBLIC _Fwd_WinmmLogoff
_Fwd_WinmmLogoff PROC
    push 14
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_WinmmLogoff_resolved
    ret
Fwd_WinmmLogoff_resolved:
    jmp eax
_Fwd_WinmmLogoff ENDP

PUBLIC _Fwd_WinmmLogon
_Fwd_WinmmLogon PROC
    push 15
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_WinmmLogon_resolved
    ret
Fwd_WinmmLogon_resolved:
    jmp eax
_Fwd_WinmmLogon ENDP

PUBLIC _Fwd_aux32Message
_Fwd_aux32Message PROC
    push 16
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_aux32Message_resolved
    ret
Fwd_aux32Message_resolved:
    jmp eax
_Fwd_aux32Message ENDP

PUBLIC _Fwd_auxGetDevCapsA
_Fwd_auxGetDevCapsA PROC
    push 17
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_auxGetDevCapsA_resolved
    ret 12
Fwd_auxGetDevCapsA_resolved:
    jmp eax
_Fwd_auxGetDevCapsA ENDP

PUBLIC _Fwd_auxGetDevCapsW
_Fwd_auxGetDevCapsW PROC
    push 18
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_auxGetDevCapsW_resolved
    ret 12
Fwd_auxGetDevCapsW_resolved:
    jmp eax
_Fwd_auxGetDevCapsW ENDP

PUBLIC _Fwd_auxGetNumDevs
_Fwd_auxGetNumDevs PROC
    push 19
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_auxGetNumDevs_resolved
    ret
Fwd_auxGetNumDevs_resolved:
    jmp eax
_Fwd_auxGetNumDevs ENDP

PUBLIC _Fwd_auxGetVolume
_Fwd_auxGetVolume PROC
    push 20
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_auxGetVolume_resolved
    ret 8
Fwd_auxGetVolume_resolved:
    jmp eax
_Fwd_auxGetVolume ENDP

PUBLIC _Fwd_auxOutMessage
_Fwd_auxOutMessage PROC
    push 21
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_auxOutMessage_resolved
    ret 16
Fwd_auxOutMessage_resolved:
    jmp eax
_Fwd_auxOutMessage ENDP

PUBLIC _Fwd_auxSetVolume
_Fwd_auxSetVolume PROC
    push 22
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_auxSetVolume_resolved
    ret 8
Fwd_auxSetVolume_resolved:
    jmp eax
_Fwd_auxSetVolume ENDP

PUBLIC _Fwd_gfxAddGfx
_Fwd_gfxAddGfx PROC
    push 23
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_gfxAddGfx_resolved
    ret
Fwd_gfxAddGfx_resolved:
    jmp eax
_Fwd_gfxAddGfx ENDP

PUBLIC _Fwd_gfxBatchChange
_Fwd_gfxBatchChange PROC
    push 24
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_gfxBatchChange_resolved
    ret
Fwd_gfxBatchChange_resolved:
    jmp eax
_Fwd_gfxBatchChange ENDP

PUBLIC _Fwd_gfxCreateGfxFactoriesList
_Fwd_gfxCreateGfxFactoriesList PROC
    push 25
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_gfxCreateGfxFactoriesList_resolved
    ret
Fwd_gfxCreateGfxFactoriesList_resolved:
    jmp eax
_Fwd_gfxCreateGfxFactoriesList ENDP

PUBLIC _Fwd_gfxCreateZoneFactoriesList
_Fwd_gfxCreateZoneFactoriesList PROC
    push 26
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_gfxCreateZoneFactoriesList_resolved
    ret
Fwd_gfxCreateZoneFactoriesList_resolved:
    jmp eax
_Fwd_gfxCreateZoneFactoriesList ENDP

PUBLIC _Fwd_gfxDestroyDeviceInterfaceList
_Fwd_gfxDestroyDeviceInterfaceList PROC
    push 27
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_gfxDestroyDeviceInterfaceList_resolved
    ret
Fwd_gfxDestroyDeviceInterfaceList_resolved:
    jmp eax
_Fwd_gfxDestroyDeviceInterfaceList ENDP

PUBLIC _Fwd_gfxEnumerateGfxs
_Fwd_gfxEnumerateGfxs PROC
    push 28
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_gfxEnumerateGfxs_resolved
    ret
Fwd_gfxEnumerateGfxs_resolved:
    jmp eax
_Fwd_gfxEnumerateGfxs ENDP

PUBLIC _Fwd_gfxLogoff
_Fwd_gfxLogoff PROC
    push 29
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_gfxLogoff_resolved
    ret
Fwd_gfxLogoff_resolved:
    jmp eax
_Fwd_gfxLogoff ENDP

PUBLIC _Fwd_gfxLogon
_Fwd_gfxLogon PROC
    push 30
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_gfxLogon_resolved
    ret
Fwd_gfxLogon_resolved:
    jmp eax
_Fwd_gfxLogon ENDP

PUBLIC _Fwd_gfxModifyGfx
_Fwd_gfxModifyGfx PROC
    push 31
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_gfxModifyGfx_resolved
    ret
Fwd_gfxModifyGfx_resolved:
    jmp eax
_Fwd_gfxModifyGfx ENDP

PUBLIC _Fwd_gfxOpenGfx
_Fwd_gfxOpenGfx PROC
    push 32
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_gfxOpenGfx_resolved
    ret
Fwd_gfxOpenGfx_resolved:
    jmp eax
_Fwd_gfxOpenGfx ENDP

PUBLIC _Fwd_gfxRemoveGfx
_Fwd_gfxRemoveGfx PROC
    push 33
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_gfxRemoveGfx_resolved
    ret
Fwd_gfxRemoveGfx_resolved:
    jmp eax
_Fwd_gfxRemoveGfx ENDP

PUBLIC _Fwd_joy32Message
_Fwd_joy32Message PROC
    push 34
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_joy32Message_resolved
    ret
Fwd_joy32Message_resolved:
    jmp eax
_Fwd_joy32Message ENDP

PUBLIC _Fwd_joyConfigChanged
_Fwd_joyConfigChanged PROC
    push 35
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_joyConfigChanged_resolved
    ret 4
Fwd_joyConfigChanged_resolved:
    jmp eax
_Fwd_joyConfigChanged ENDP

PUBLIC _Fwd_joyGetDevCapsA
_Fwd_joyGetDevCapsA PROC
    push 36
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_joyGetDevCapsA_resolved
    ret 12
Fwd_joyGetDevCapsA_resolved:
    jmp eax
_Fwd_joyGetDevCapsA ENDP

PUBLIC _Fwd_joyGetDevCapsW
_Fwd_joyGetDevCapsW PROC
    push 37
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_joyGetDevCapsW_resolved
    ret 12
Fwd_joyGetDevCapsW_resolved:
    jmp eax
_Fwd_joyGetDevCapsW ENDP

PUBLIC _Fwd_joyGetNumDevs
_Fwd_joyGetNumDevs PROC
    push 38
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_joyGetNumDevs_resolved
    ret
Fwd_joyGetNumDevs_resolved:
    jmp eax
_Fwd_joyGetNumDevs ENDP

PUBLIC _Fwd_joyGetPos
_Fwd_joyGetPos PROC
    push 39
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_joyGetPos_resolved
    ret 8
Fwd_joyGetPos_resolved:
    jmp eax
_Fwd_joyGetPos ENDP

PUBLIC _Fwd_joyGetPosEx
_Fwd_joyGetPosEx PROC
    push 40
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_joyGetPosEx_resolved
    ret 8
Fwd_joyGetPosEx_resolved:
    jmp eax
_Fwd_joyGetPosEx ENDP

PUBLIC _Fwd_joyGetThreshold
_Fwd_joyGetThreshold PROC
    push 41
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_joyGetThreshold_resolved
    ret 8
Fwd_joyGetThreshold_resolved:
    jmp eax
_Fwd_joyGetThreshold ENDP

PUBLIC _Fwd_joyReleaseCapture
_Fwd_joyReleaseCapture PROC
    push 42
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_joyReleaseCapture_resolved
    ret 4
Fwd_joyReleaseCapture_resolved:
    jmp eax
_Fwd_joyReleaseCapture ENDP

PUBLIC _Fwd_joySetCapture
_Fwd_joySetCapture PROC
    push 43
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_joySetCapture_resolved
    ret 16
Fwd_joySetCapture_resolved:
    jmp eax
_Fwd_joySetCapture ENDP

PUBLIC _Fwd_joySetThreshold
_Fwd_joySetThreshold PROC
    push 44
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_joySetThreshold_resolved
    ret 8
Fwd_joySetThreshold_resolved:
    jmp eax
_Fwd_joySetThreshold ENDP

PUBLIC _Fwd_mci32Message
_Fwd_mci32Message PROC
    push 45
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_mci32Message_resolved
    ret
Fwd_mci32Message_resolved:
    jmp eax
_Fwd_mci32Message ENDP

PUBLIC _Fwd_mciDriverNotify
_Fwd_mciDriverNotify PROC
    push 46
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_mciDriverNotify_resolved
    ret 12
Fwd_mciDriverNotify_resolved:
    jmp eax
_Fwd_mciDriverNotify ENDP

PUBLIC _Fwd_mciDriverYield
_Fwd_mciDriverYield PROC
    push 47
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_mciDriverYield_resolved
    ret 4
Fwd_mciDriverYield_resolved:
    jmp eax
_Fwd_mciDriverYield ENDP

PUBLIC _Fwd_mciFreeCommandResource
_Fwd_mciFreeCommandResource PROC
    push 48
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_mciFreeCommandResource_resolved
    ret 4
Fwd_mciFreeCommandResource_resolved:
    jmp eax
_Fwd_mciFreeCommandResource ENDP

PUBLIC _Fwd_mciGetCreatorTask
_Fwd_mciGetCreatorTask PROC
    push 49
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_mciGetCreatorTask_resolved
    ret 4
Fwd_mciGetCreatorTask_resolved:
    jmp eax
_Fwd_mciGetCreatorTask ENDP

PUBLIC _Fwd_mciGetDeviceIDA
_Fwd_mciGetDeviceIDA PROC
    push 50
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_mciGetDeviceIDA_resolved
    ret 4
Fwd_mciGetDeviceIDA_resolved:
    jmp eax
_Fwd_mciGetDeviceIDA ENDP

PUBLIC _Fwd_mciGetDeviceIDFromElementIDA
_Fwd_mciGetDeviceIDFromElementIDA PROC
    push 51
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_mciGetDeviceIDFromElementIDA_resolved
    ret 8
Fwd_mciGetDeviceIDFromElementIDA_resolved:
    jmp eax
_Fwd_mciGetDeviceIDFromElementIDA ENDP

PUBLIC _Fwd_mciGetDeviceIDFromElementIDW
_Fwd_mciGetDeviceIDFromElementIDW PROC
    push 52
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_mciGetDeviceIDFromElementIDW_resolved
    ret 8
Fwd_mciGetDeviceIDFromElementIDW_resolved:
    jmp eax
_Fwd_mciGetDeviceIDFromElementIDW ENDP

PUBLIC _Fwd_mciGetDeviceIDW
_Fwd_mciGetDeviceIDW PROC
    push 53
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_mciGetDeviceIDW_resolved
    ret 4
Fwd_mciGetDeviceIDW_resolved:
    jmp eax
_Fwd_mciGetDeviceIDW ENDP

PUBLIC _Fwd_mciGetDriverData
_Fwd_mciGetDriverData PROC
    push 54
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_mciGetDriverData_resolved
    ret 4
Fwd_mciGetDriverData_resolved:
    jmp eax
_Fwd_mciGetDriverData ENDP

PUBLIC _Fwd_mciGetErrorStringA
_Fwd_mciGetErrorStringA PROC
    push 55
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_mciGetErrorStringA_resolved
    ret 12
Fwd_mciGetErrorStringA_resolved:
    jmp eax
_Fwd_mciGetErrorStringA ENDP

PUBLIC _Fwd_mciGetErrorStringW
_Fwd_mciGetErrorStringW PROC
    push 56
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_mciGetErrorStringW_resolved
    ret 12
Fwd_mciGetErrorStringW_resolved:
    jmp eax
_Fwd_mciGetErrorStringW ENDP

PUBLIC _Fwd_mciGetYieldProc
_Fwd_mciGetYieldProc PROC
    push 57
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_mciGetYieldProc_resolved
    ret 8
Fwd_mciGetYieldProc_resolved:
    jmp eax
_Fwd_mciGetYieldProc ENDP

PUBLIC _Fwd_mciLoadCommandResource
_Fwd_mciLoadCommandResource PROC
    push 58
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_mciLoadCommandResource_resolved
    ret 12
Fwd_mciLoadCommandResource_resolved:
    jmp eax
_Fwd_mciLoadCommandResource ENDP

PUBLIC _Fwd_mciSendCommandW
_Fwd_mciSendCommandW PROC
    push 59
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_mciSendCommandW_resolved
    ret 16
Fwd_mciSendCommandW_resolved:
    jmp eax
_Fwd_mciSendCommandW ENDP

PUBLIC _Fwd_mciSetDriverData
_Fwd_mciSetDriverData PROC
    push 60
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_mciSetDriverData_resolved
    ret 8
Fwd_mciSetDriverData_resolved:
    jmp eax
_Fwd_mciSetDriverData ENDP

PUBLIC _Fwd_mciSetYieldProc
_Fwd_mciSetYieldProc PROC
    push 61
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_mciSetYieldProc_resolved
    ret 12
Fwd_mciSetYieldProc_resolved:
    jmp eax
_Fwd_mciSetYieldProc ENDP

PUBLIC _Fwd_mid32Message
_Fwd_mid32Message PROC
    push 62
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_mid32Message_resolved
    ret
Fwd_mid32Message_resolved:
    jmp eax
_Fwd_mid32Message ENDP

PUBLIC _Fwd_midiConnect
_Fwd_midiConnect PROC
    push 63
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_midiConnect_resolved
    ret 12
Fwd_midiConnect_resolved:
    jmp eax
_Fwd_midiConnect ENDP

PUBLIC _Fwd_midiDisconnect
_Fwd_midiDisconnect PROC
    push 64
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_midiDisconnect_resolved
    ret 12
Fwd_midiDisconnect_resolved:
    jmp eax
_Fwd_midiDisconnect ENDP

PUBLIC _Fwd_midiInAddBuffer
_Fwd_midiInAddBuffer PROC
    push 65
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_midiInAddBuffer_resolved
    ret 12
Fwd_midiInAddBuffer_resolved:
    jmp eax
_Fwd_midiInAddBuffer ENDP

PUBLIC _Fwd_midiInClose
_Fwd_midiInClose PROC
    push 66
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_midiInClose_resolved
    ret 4
Fwd_midiInClose_resolved:
    jmp eax
_Fwd_midiInClose ENDP

PUBLIC _Fwd_midiInGetDevCapsA
_Fwd_midiInGetDevCapsA PROC
    push 67
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_midiInGetDevCapsA_resolved
    ret 12
Fwd_midiInGetDevCapsA_resolved:
    jmp eax
_Fwd_midiInGetDevCapsA ENDP

PUBLIC _Fwd_midiInGetDevCapsW
_Fwd_midiInGetDevCapsW PROC
    push 68
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_midiInGetDevCapsW_resolved
    ret 12
Fwd_midiInGetDevCapsW_resolved:
    jmp eax
_Fwd_midiInGetDevCapsW ENDP

PUBLIC _Fwd_midiInGetErrorTextA
_Fwd_midiInGetErrorTextA PROC
    push 69
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_midiInGetErrorTextA_resolved
    ret 12
Fwd_midiInGetErrorTextA_resolved:
    jmp eax
_Fwd_midiInGetErrorTextA ENDP

PUBLIC _Fwd_midiInGetErrorTextW
_Fwd_midiInGetErrorTextW PROC
    push 70
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_midiInGetErrorTextW_resolved
    ret 12
Fwd_midiInGetErrorTextW_resolved:
    jmp eax
_Fwd_midiInGetErrorTextW ENDP

PUBLIC _Fwd_midiInGetID
_Fwd_midiInGetID PROC
    push 71
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_midiInGetID_resolved
    ret 8
Fwd_midiInGetID_resolved:
    jmp eax
_Fwd_midiInGetID ENDP

PUBLIC _Fwd_midiInGetNumDevs
_Fwd_midiInGetNumDevs PROC
    push 72
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_midiInGetNumDevs_resolved
    ret
Fwd_midiInGetNumDevs_resolved:
    jmp eax
_Fwd_midiInGetNumDevs ENDP

PUBLIC _Fwd_midiInMessage
_Fwd_midiInMessage PROC
    push 73
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_midiInMessage_resolved
    ret 16
Fwd_midiInMessage_resolved:
    jmp eax
_Fwd_midiInMessage ENDP

PUBLIC _Fwd_midiInOpen
_Fwd_midiInOpen PROC
    push 74
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_midiInOpen_resolved
    ret 20
Fwd_midiInOpen_resolved:
    jmp eax
_Fwd_midiInOpen ENDP

PUBLIC _Fwd_midiInPrepareHeader
_Fwd_midiInPrepareHeader PROC
    push 75
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_midiInPrepareHeader_resolved
    ret 12
Fwd_midiInPrepareHeader_resolved:
    jmp eax
_Fwd_midiInPrepareHeader ENDP

PUBLIC _Fwd_midiInReset
_Fwd_midiInReset PROC
    push 76
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_midiInReset_resolved
    ret 4
Fwd_midiInReset_resolved:
    jmp eax
_Fwd_midiInReset ENDP

PUBLIC _Fwd_midiInStart
_Fwd_midiInStart PROC
    push 77
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_midiInStart_resolved
    ret 4
Fwd_midiInStart_resolved:
    jmp eax
_Fwd_midiInStart ENDP

PUBLIC _Fwd_midiInStop
_Fwd_midiInStop PROC
    push 78
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_midiInStop_resolved
    ret 4
Fwd_midiInStop_resolved:
    jmp eax
_Fwd_midiInStop ENDP

PUBLIC _Fwd_midiInUnprepareHeader
_Fwd_midiInUnprepareHeader PROC
    push 79
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_midiInUnprepareHeader_resolved
    ret 12
Fwd_midiInUnprepareHeader_resolved:
    jmp eax
_Fwd_midiInUnprepareHeader ENDP

PUBLIC _Fwd_midiOutCacheDrumPatches
_Fwd_midiOutCacheDrumPatches PROC
    push 80
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_midiOutCacheDrumPatches_resolved
    ret 16
Fwd_midiOutCacheDrumPatches_resolved:
    jmp eax
_Fwd_midiOutCacheDrumPatches ENDP

PUBLIC _Fwd_midiOutCachePatches
_Fwd_midiOutCachePatches PROC
    push 81
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_midiOutCachePatches_resolved
    ret 16
Fwd_midiOutCachePatches_resolved:
    jmp eax
_Fwd_midiOutCachePatches ENDP

PUBLIC _Fwd_midiOutClose
_Fwd_midiOutClose PROC
    push 82
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_midiOutClose_resolved
    ret 4
Fwd_midiOutClose_resolved:
    jmp eax
_Fwd_midiOutClose ENDP

PUBLIC _Fwd_midiOutGetDevCapsA
_Fwd_midiOutGetDevCapsA PROC
    push 83
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_midiOutGetDevCapsA_resolved
    ret 12
Fwd_midiOutGetDevCapsA_resolved:
    jmp eax
_Fwd_midiOutGetDevCapsA ENDP

PUBLIC _Fwd_midiOutGetDevCapsW
_Fwd_midiOutGetDevCapsW PROC
    push 84
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_midiOutGetDevCapsW_resolved
    ret 12
Fwd_midiOutGetDevCapsW_resolved:
    jmp eax
_Fwd_midiOutGetDevCapsW ENDP

PUBLIC _Fwd_midiOutGetErrorTextA
_Fwd_midiOutGetErrorTextA PROC
    push 85
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_midiOutGetErrorTextA_resolved
    ret 12
Fwd_midiOutGetErrorTextA_resolved:
    jmp eax
_Fwd_midiOutGetErrorTextA ENDP

PUBLIC _Fwd_midiOutGetErrorTextW
_Fwd_midiOutGetErrorTextW PROC
    push 86
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_midiOutGetErrorTextW_resolved
    ret 12
Fwd_midiOutGetErrorTextW_resolved:
    jmp eax
_Fwd_midiOutGetErrorTextW ENDP

PUBLIC _Fwd_midiOutGetID
_Fwd_midiOutGetID PROC
    push 87
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_midiOutGetID_resolved
    ret 8
Fwd_midiOutGetID_resolved:
    jmp eax
_Fwd_midiOutGetID ENDP

PUBLIC _Fwd_midiOutGetNumDevs
_Fwd_midiOutGetNumDevs PROC
    push 88
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_midiOutGetNumDevs_resolved
    ret
Fwd_midiOutGetNumDevs_resolved:
    jmp eax
_Fwd_midiOutGetNumDevs ENDP

PUBLIC _Fwd_midiOutGetVolume
_Fwd_midiOutGetVolume PROC
    push 89
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_midiOutGetVolume_resolved
    ret 8
Fwd_midiOutGetVolume_resolved:
    jmp eax
_Fwd_midiOutGetVolume ENDP

PUBLIC _Fwd_midiOutLongMsg
_Fwd_midiOutLongMsg PROC
    push 90
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_midiOutLongMsg_resolved
    ret 12
Fwd_midiOutLongMsg_resolved:
    jmp eax
_Fwd_midiOutLongMsg ENDP

PUBLIC _Fwd_midiOutMessage
_Fwd_midiOutMessage PROC
    push 91
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_midiOutMessage_resolved
    ret 16
Fwd_midiOutMessage_resolved:
    jmp eax
_Fwd_midiOutMessage ENDP

PUBLIC _Fwd_midiOutOpen
_Fwd_midiOutOpen PROC
    push 92
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_midiOutOpen_resolved
    ret 20
Fwd_midiOutOpen_resolved:
    jmp eax
_Fwd_midiOutOpen ENDP

PUBLIC _Fwd_midiOutPrepareHeader
_Fwd_midiOutPrepareHeader PROC
    push 93
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_midiOutPrepareHeader_resolved
    ret 12
Fwd_midiOutPrepareHeader_resolved:
    jmp eax
_Fwd_midiOutPrepareHeader ENDP

PUBLIC _Fwd_midiOutReset
_Fwd_midiOutReset PROC
    push 94
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_midiOutReset_resolved
    ret 4
Fwd_midiOutReset_resolved:
    jmp eax
_Fwd_midiOutReset ENDP

PUBLIC _Fwd_midiOutSetVolume
_Fwd_midiOutSetVolume PROC
    push 95
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_midiOutSetVolume_resolved
    ret 8
Fwd_midiOutSetVolume_resolved:
    jmp eax
_Fwd_midiOutSetVolume ENDP

PUBLIC _Fwd_midiOutShortMsg
_Fwd_midiOutShortMsg PROC
    push 96
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_midiOutShortMsg_resolved
    ret 8
Fwd_midiOutShortMsg_resolved:
    jmp eax
_Fwd_midiOutShortMsg ENDP

PUBLIC _Fwd_midiOutUnprepareHeader
_Fwd_midiOutUnprepareHeader PROC
    push 97
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_midiOutUnprepareHeader_resolved
    ret 12
Fwd_midiOutUnprepareHeader_resolved:
    jmp eax
_Fwd_midiOutUnprepareHeader ENDP

PUBLIC _Fwd_midiStreamClose
_Fwd_midiStreamClose PROC
    push 98
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_midiStreamClose_resolved
    ret 4
Fwd_midiStreamClose_resolved:
    jmp eax
_Fwd_midiStreamClose ENDP

PUBLIC _Fwd_midiStreamOpen
_Fwd_midiStreamOpen PROC
    push 99
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_midiStreamOpen_resolved
    ret 24
Fwd_midiStreamOpen_resolved:
    jmp eax
_Fwd_midiStreamOpen ENDP

PUBLIC _Fwd_midiStreamOut
_Fwd_midiStreamOut PROC
    push 100
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_midiStreamOut_resolved
    ret 12
Fwd_midiStreamOut_resolved:
    jmp eax
_Fwd_midiStreamOut ENDP

PUBLIC _Fwd_midiStreamPause
_Fwd_midiStreamPause PROC
    push 101
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_midiStreamPause_resolved
    ret 4
Fwd_midiStreamPause_resolved:
    jmp eax
_Fwd_midiStreamPause ENDP

PUBLIC _Fwd_midiStreamPosition
_Fwd_midiStreamPosition PROC
    push 102
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_midiStreamPosition_resolved
    ret 12
Fwd_midiStreamPosition_resolved:
    jmp eax
_Fwd_midiStreamPosition ENDP

PUBLIC _Fwd_midiStreamProperty
_Fwd_midiStreamProperty PROC
    push 103
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_midiStreamProperty_resolved
    ret 12
Fwd_midiStreamProperty_resolved:
    jmp eax
_Fwd_midiStreamProperty ENDP

PUBLIC _Fwd_midiStreamRestart
_Fwd_midiStreamRestart PROC
    push 104
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_midiStreamRestart_resolved
    ret 4
Fwd_midiStreamRestart_resolved:
    jmp eax
_Fwd_midiStreamRestart ENDP

PUBLIC _Fwd_midiStreamStop
_Fwd_midiStreamStop PROC
    push 105
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_midiStreamStop_resolved
    ret 4
Fwd_midiStreamStop_resolved:
    jmp eax
_Fwd_midiStreamStop ENDP

PUBLIC _Fwd_mixerClose
_Fwd_mixerClose PROC
    push 106
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_mixerClose_resolved
    ret 4
Fwd_mixerClose_resolved:
    jmp eax
_Fwd_mixerClose ENDP

PUBLIC _Fwd_mixerGetControlDetailsA
_Fwd_mixerGetControlDetailsA PROC
    push 107
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_mixerGetControlDetailsA_resolved
    ret 12
Fwd_mixerGetControlDetailsA_resolved:
    jmp eax
_Fwd_mixerGetControlDetailsA ENDP

PUBLIC _Fwd_mixerGetControlDetailsW
_Fwd_mixerGetControlDetailsW PROC
    push 108
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_mixerGetControlDetailsW_resolved
    ret 12
Fwd_mixerGetControlDetailsW_resolved:
    jmp eax
_Fwd_mixerGetControlDetailsW ENDP

PUBLIC _Fwd_mixerGetDevCapsA
_Fwd_mixerGetDevCapsA PROC
    push 109
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_mixerGetDevCapsA_resolved
    ret 12
Fwd_mixerGetDevCapsA_resolved:
    jmp eax
_Fwd_mixerGetDevCapsA ENDP

PUBLIC _Fwd_mixerGetDevCapsW
_Fwd_mixerGetDevCapsW PROC
    push 110
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_mixerGetDevCapsW_resolved
    ret 12
Fwd_mixerGetDevCapsW_resolved:
    jmp eax
_Fwd_mixerGetDevCapsW ENDP

PUBLIC _Fwd_mixerGetID
_Fwd_mixerGetID PROC
    push 111
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_mixerGetID_resolved
    ret 12
Fwd_mixerGetID_resolved:
    jmp eax
_Fwd_mixerGetID ENDP

PUBLIC _Fwd_mixerGetLineControlsA
_Fwd_mixerGetLineControlsA PROC
    push 112
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_mixerGetLineControlsA_resolved
    ret 12
Fwd_mixerGetLineControlsA_resolved:
    jmp eax
_Fwd_mixerGetLineControlsA ENDP

PUBLIC _Fwd_mixerGetLineControlsW
_Fwd_mixerGetLineControlsW PROC
    push 113
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_mixerGetLineControlsW_resolved
    ret 12
Fwd_mixerGetLineControlsW_resolved:
    jmp eax
_Fwd_mixerGetLineControlsW ENDP

PUBLIC _Fwd_mixerGetLineInfoA
_Fwd_mixerGetLineInfoA PROC
    push 114
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_mixerGetLineInfoA_resolved
    ret 12
Fwd_mixerGetLineInfoA_resolved:
    jmp eax
_Fwd_mixerGetLineInfoA ENDP

PUBLIC _Fwd_mixerGetLineInfoW
_Fwd_mixerGetLineInfoW PROC
    push 115
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_mixerGetLineInfoW_resolved
    ret 12
Fwd_mixerGetLineInfoW_resolved:
    jmp eax
_Fwd_mixerGetLineInfoW ENDP

PUBLIC _Fwd_mixerGetNumDevs
_Fwd_mixerGetNumDevs PROC
    push 116
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_mixerGetNumDevs_resolved
    ret
Fwd_mixerGetNumDevs_resolved:
    jmp eax
_Fwd_mixerGetNumDevs ENDP

PUBLIC _Fwd_mixerMessage
_Fwd_mixerMessage PROC
    push 117
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_mixerMessage_resolved
    ret 16
Fwd_mixerMessage_resolved:
    jmp eax
_Fwd_mixerMessage ENDP

PUBLIC _Fwd_mixerOpen
_Fwd_mixerOpen PROC
    push 118
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_mixerOpen_resolved
    ret 20
Fwd_mixerOpen_resolved:
    jmp eax
_Fwd_mixerOpen ENDP

PUBLIC _Fwd_mixerSetControlDetails
_Fwd_mixerSetControlDetails PROC
    push 119
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_mixerSetControlDetails_resolved
    ret 12
Fwd_mixerSetControlDetails_resolved:
    jmp eax
_Fwd_mixerSetControlDetails ENDP

PUBLIC _Fwd_mmDrvInstall
_Fwd_mmDrvInstall PROC
    push 120
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_mmDrvInstall_resolved
    ret
Fwd_mmDrvInstall_resolved:
    jmp eax
_Fwd_mmDrvInstall ENDP

PUBLIC _Fwd_mmGetCurrentTask
_Fwd_mmGetCurrentTask PROC
    push 121
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_mmGetCurrentTask_resolved
    ret
Fwd_mmGetCurrentTask_resolved:
    jmp eax
_Fwd_mmGetCurrentTask ENDP

PUBLIC _Fwd_mmTaskBlock
_Fwd_mmTaskBlock PROC
    push 122
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_mmTaskBlock_resolved
    ret 4
Fwd_mmTaskBlock_resolved:
    jmp eax
_Fwd_mmTaskBlock ENDP

PUBLIC _Fwd_mmTaskCreate
_Fwd_mmTaskCreate PROC
    push 123
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_mmTaskCreate_resolved
    ret 12
Fwd_mmTaskCreate_resolved:
    jmp eax
_Fwd_mmTaskCreate ENDP

PUBLIC _Fwd_mmTaskSignal
_Fwd_mmTaskSignal PROC
    push 124
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_mmTaskSignal_resolved
    ret 4
Fwd_mmTaskSignal_resolved:
    jmp eax
_Fwd_mmTaskSignal ENDP

PUBLIC _Fwd_mmTaskYield
_Fwd_mmTaskYield PROC
    push 125
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_mmTaskYield_resolved
    ret
Fwd_mmTaskYield_resolved:
    jmp eax
_Fwd_mmTaskYield ENDP

PUBLIC _Fwd_mmioAdvance
_Fwd_mmioAdvance PROC
    push 126
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_mmioAdvance_resolved
    ret 12
Fwd_mmioAdvance_resolved:
    jmp eax
_Fwd_mmioAdvance ENDP

PUBLIC _Fwd_mmioAscend
_Fwd_mmioAscend PROC
    push 127
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_mmioAscend_resolved
    ret 12
Fwd_mmioAscend_resolved:
    jmp eax
_Fwd_mmioAscend ENDP

PUBLIC _Fwd_mmioClose
_Fwd_mmioClose PROC
    push 128
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_mmioClose_resolved
    ret 8
Fwd_mmioClose_resolved:
    jmp eax
_Fwd_mmioClose ENDP

PUBLIC _Fwd_mmioCreateChunk
_Fwd_mmioCreateChunk PROC
    push 129
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_mmioCreateChunk_resolved
    ret 12
Fwd_mmioCreateChunk_resolved:
    jmp eax
_Fwd_mmioCreateChunk ENDP

PUBLIC _Fwd_mmioDescend
_Fwd_mmioDescend PROC
    push 130
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_mmioDescend_resolved
    ret 16
Fwd_mmioDescend_resolved:
    jmp eax
_Fwd_mmioDescend ENDP

PUBLIC _Fwd_mmioFlush
_Fwd_mmioFlush PROC
    push 131
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_mmioFlush_resolved
    ret 8
Fwd_mmioFlush_resolved:
    jmp eax
_Fwd_mmioFlush ENDP

PUBLIC _Fwd_mmioGetInfo
_Fwd_mmioGetInfo PROC
    push 132
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_mmioGetInfo_resolved
    ret 12
Fwd_mmioGetInfo_resolved:
    jmp eax
_Fwd_mmioGetInfo ENDP

PUBLIC _Fwd_mmioInstallIOProcA
_Fwd_mmioInstallIOProcA PROC
    push 133
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_mmioInstallIOProcA_resolved
    ret 12
Fwd_mmioInstallIOProcA_resolved:
    jmp eax
_Fwd_mmioInstallIOProcA ENDP

PUBLIC _Fwd_mmioInstallIOProcW
_Fwd_mmioInstallIOProcW PROC
    push 134
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_mmioInstallIOProcW_resolved
    ret 12
Fwd_mmioInstallIOProcW_resolved:
    jmp eax
_Fwd_mmioInstallIOProcW ENDP

PUBLIC _Fwd_mmioOpenA
_Fwd_mmioOpenA PROC
    push 135
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_mmioOpenA_resolved
    ret 12
Fwd_mmioOpenA_resolved:
    jmp eax
_Fwd_mmioOpenA ENDP

PUBLIC _Fwd_mmioOpenW
_Fwd_mmioOpenW PROC
    push 136
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_mmioOpenW_resolved
    ret 12
Fwd_mmioOpenW_resolved:
    jmp eax
_Fwd_mmioOpenW ENDP

PUBLIC _Fwd_mmioRead
_Fwd_mmioRead PROC
    push 137
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_mmioRead_resolved
    ret 12
Fwd_mmioRead_resolved:
    jmp eax
_Fwd_mmioRead ENDP

PUBLIC _Fwd_mmioRenameA
_Fwd_mmioRenameA PROC
    push 138
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_mmioRenameA_resolved
    ret 16
Fwd_mmioRenameA_resolved:
    jmp eax
_Fwd_mmioRenameA ENDP

PUBLIC _Fwd_mmioRenameW
_Fwd_mmioRenameW PROC
    push 139
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_mmioRenameW_resolved
    ret 16
Fwd_mmioRenameW_resolved:
    jmp eax
_Fwd_mmioRenameW ENDP

PUBLIC _Fwd_mmioSeek
_Fwd_mmioSeek PROC
    push 140
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_mmioSeek_resolved
    ret 12
Fwd_mmioSeek_resolved:
    jmp eax
_Fwd_mmioSeek ENDP

PUBLIC _Fwd_mmioSendMessage
_Fwd_mmioSendMessage PROC
    push 141
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_mmioSendMessage_resolved
    ret 16
Fwd_mmioSendMessage_resolved:
    jmp eax
_Fwd_mmioSendMessage ENDP

PUBLIC _Fwd_mmioSetBuffer
_Fwd_mmioSetBuffer PROC
    push 142
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_mmioSetBuffer_resolved
    ret 16
Fwd_mmioSetBuffer_resolved:
    jmp eax
_Fwd_mmioSetBuffer ENDP

PUBLIC _Fwd_mmioSetInfo
_Fwd_mmioSetInfo PROC
    push 143
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_mmioSetInfo_resolved
    ret 12
Fwd_mmioSetInfo_resolved:
    jmp eax
_Fwd_mmioSetInfo ENDP

PUBLIC _Fwd_mmioStringToFOURCCA
_Fwd_mmioStringToFOURCCA PROC
    push 144
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_mmioStringToFOURCCA_resolved
    ret 8
Fwd_mmioStringToFOURCCA_resolved:
    jmp eax
_Fwd_mmioStringToFOURCCA ENDP

PUBLIC _Fwd_mmioStringToFOURCCW
_Fwd_mmioStringToFOURCCW PROC
    push 145
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_mmioStringToFOURCCW_resolved
    ret 8
Fwd_mmioStringToFOURCCW_resolved:
    jmp eax
_Fwd_mmioStringToFOURCCW ENDP

PUBLIC _Fwd_mmioWrite
_Fwd_mmioWrite PROC
    push 146
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_mmioWrite_resolved
    ret 12
Fwd_mmioWrite_resolved:
    jmp eax
_Fwd_mmioWrite ENDP

PUBLIC _Fwd_mmsystemGetVersion
_Fwd_mmsystemGetVersion PROC
    push 147
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_mmsystemGetVersion_resolved
    ret
Fwd_mmsystemGetVersion_resolved:
    jmp eax
_Fwd_mmsystemGetVersion ENDP

PUBLIC _Fwd_mod32Message
_Fwd_mod32Message PROC
    push 148
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_mod32Message_resolved
    ret
Fwd_mod32Message_resolved:
    jmp eax
_Fwd_mod32Message ENDP

PUBLIC _Fwd_mxd32Message
_Fwd_mxd32Message PROC
    push 149
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_mxd32Message_resolved
    ret
Fwd_mxd32Message_resolved:
    jmp eax
_Fwd_mxd32Message ENDP

PUBLIC _Fwd_sndPlaySoundW
_Fwd_sndPlaySoundW PROC
    push 150
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_sndPlaySoundW_resolved
    ret 8
Fwd_sndPlaySoundW_resolved:
    jmp eax
_Fwd_sndPlaySoundW ENDP

PUBLIC _Fwd_tid32Message
_Fwd_tid32Message PROC
    push 151
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_tid32Message_resolved
    ret
Fwd_tid32Message_resolved:
    jmp eax
_Fwd_tid32Message ENDP

PUBLIC _Fwd_timeGetSystemTime
_Fwd_timeGetSystemTime PROC
    push 152
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_timeGetSystemTime_resolved
    ret 8
Fwd_timeGetSystemTime_resolved:
    jmp eax
_Fwd_timeGetSystemTime ENDP

PUBLIC _Fwd_waveInAddBuffer
_Fwd_waveInAddBuffer PROC
    push 153
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_waveInAddBuffer_resolved
    ret 12
Fwd_waveInAddBuffer_resolved:
    jmp eax
_Fwd_waveInAddBuffer ENDP

PUBLIC _Fwd_waveInClose
_Fwd_waveInClose PROC
    push 154
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_waveInClose_resolved
    ret 4
Fwd_waveInClose_resolved:
    jmp eax
_Fwd_waveInClose ENDP

PUBLIC _Fwd_waveInGetDevCapsA
_Fwd_waveInGetDevCapsA PROC
    push 155
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_waveInGetDevCapsA_resolved
    ret 12
Fwd_waveInGetDevCapsA_resolved:
    jmp eax
_Fwd_waveInGetDevCapsA ENDP

PUBLIC _Fwd_waveInGetDevCapsW
_Fwd_waveInGetDevCapsW PROC
    push 156
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_waveInGetDevCapsW_resolved
    ret 12
Fwd_waveInGetDevCapsW_resolved:
    jmp eax
_Fwd_waveInGetDevCapsW ENDP

PUBLIC _Fwd_waveInGetErrorTextA
_Fwd_waveInGetErrorTextA PROC
    push 157
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_waveInGetErrorTextA_resolved
    ret 12
Fwd_waveInGetErrorTextA_resolved:
    jmp eax
_Fwd_waveInGetErrorTextA ENDP

PUBLIC _Fwd_waveInGetErrorTextW
_Fwd_waveInGetErrorTextW PROC
    push 158
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_waveInGetErrorTextW_resolved
    ret 12
Fwd_waveInGetErrorTextW_resolved:
    jmp eax
_Fwd_waveInGetErrorTextW ENDP

PUBLIC _Fwd_waveInGetID
_Fwd_waveInGetID PROC
    push 159
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_waveInGetID_resolved
    ret 8
Fwd_waveInGetID_resolved:
    jmp eax
_Fwd_waveInGetID ENDP

PUBLIC _Fwd_waveInGetNumDevs
_Fwd_waveInGetNumDevs PROC
    push 160
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_waveInGetNumDevs_resolved
    ret
Fwd_waveInGetNumDevs_resolved:
    jmp eax
_Fwd_waveInGetNumDevs ENDP

PUBLIC _Fwd_waveInGetPosition
_Fwd_waveInGetPosition PROC
    push 161
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_waveInGetPosition_resolved
    ret 12
Fwd_waveInGetPosition_resolved:
    jmp eax
_Fwd_waveInGetPosition ENDP

PUBLIC _Fwd_waveInMessage
_Fwd_waveInMessage PROC
    push 162
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_waveInMessage_resolved
    ret 16
Fwd_waveInMessage_resolved:
    jmp eax
_Fwd_waveInMessage ENDP

PUBLIC _Fwd_waveInOpen
_Fwd_waveInOpen PROC
    push 163
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_waveInOpen_resolved
    ret 24
Fwd_waveInOpen_resolved:
    jmp eax
_Fwd_waveInOpen ENDP

PUBLIC _Fwd_waveInPrepareHeader
_Fwd_waveInPrepareHeader PROC
    push 164
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_waveInPrepareHeader_resolved
    ret 12
Fwd_waveInPrepareHeader_resolved:
    jmp eax
_Fwd_waveInPrepareHeader ENDP

PUBLIC _Fwd_waveInReset
_Fwd_waveInReset PROC
    push 165
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_waveInReset_resolved
    ret 4
Fwd_waveInReset_resolved:
    jmp eax
_Fwd_waveInReset ENDP

PUBLIC _Fwd_waveInStart
_Fwd_waveInStart PROC
    push 166
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_waveInStart_resolved
    ret 4
Fwd_waveInStart_resolved:
    jmp eax
_Fwd_waveInStart ENDP

PUBLIC _Fwd_waveInStop
_Fwd_waveInStop PROC
    push 167
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_waveInStop_resolved
    ret 4
Fwd_waveInStop_resolved:
    jmp eax
_Fwd_waveInStop ENDP

PUBLIC _Fwd_waveInUnprepareHeader
_Fwd_waveInUnprepareHeader PROC
    push 168
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_waveInUnprepareHeader_resolved
    ret 12
Fwd_waveInUnprepareHeader_resolved:
    jmp eax
_Fwd_waveInUnprepareHeader ENDP

PUBLIC _Fwd_winmmDbgOut
_Fwd_winmmDbgOut PROC
    push 169
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_winmmDbgOut_resolved
    ret
Fwd_winmmDbgOut_resolved:
    jmp eax
_Fwd_winmmDbgOut ENDP

PUBLIC _Fwd_winmmSetDebugLevel
_Fwd_winmmSetDebugLevel PROC
    push 170
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_winmmSetDebugLevel_resolved
    ret
Fwd_winmmSetDebugLevel_resolved:
    jmp eax
_Fwd_winmmSetDebugLevel ENDP

PUBLIC _Fwd_wid32Message
_Fwd_wid32Message PROC
    push 171
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_wid32Message_resolved
    ret
Fwd_wid32Message_resolved:
    jmp eax
_Fwd_wid32Message ENDP

PUBLIC _Fwd_wod32Message
_Fwd_wod32Message PROC
    push 172
    call _TraceResolveForwardedWinmm
    add esp, 4
    test eax, eax
    jnz Fwd_wod32Message_resolved
    ret
Fwd_wod32Message_resolved:
    jmp eax
_Fwd_wod32Message ENDP

END
