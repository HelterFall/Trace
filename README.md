# Trace

**Trace** is a small native Windows recorder for inspecting a System-NNN game running as its original Windows executable, plus an offline side-by-side viewer for Ramen JSONL traces.

The app is built as a Win32 GUI executable with no third-party runtime or package dependencies. CI produces both x86 (Win32) and x64 builds so the appropriate binary can be tried under Winlator/Wine.

## What it records

Trace launches the selected game under the Windows Debug API and writes one JSON object per line:

- process start/exit and exit code;
- thread creation and exit;
- DLL/module load and unload;
- first- and second-chance exceptions (the initial loader breakpoint is consumed; other exceptions are passed back to the process);
- OutputDebugString messages;
- window foreground, create/destroy, show/hide, title, position and minimize/dialog events where WinEvent hooks are available;
- once-per-second working-set/private-memory and CPU-time samples.

The recorder uses a bounded 512 MiB output file. If the cap is reached it writes trace_size_limit_reached and stops appending further records.

## Ramen trace format

The reader accepts the JSONL envelope emitted by SystemNnnDiagnosticLog in Ramen:

    {
      "timestampUtc": "2026-12-01T12:34:56.789Z",
      "sequence": 1,
      "thread": "RamenSceneTraceIO",
      "event": "compose_frame",
      "data": {
        "step": 12,
        "frameId": 4
      }
    }

Trace uses the same top-level field names (timestampUtc, sequence, thread, event, data) so the files can be read by the same JSONL tooling. Its native events are deliberately namespaced as native_*.

## Important compatibility boundary

Ramen's trace is an **in-process semantic trace**: it knows SPT command offsets, scene steps, dialogue text, sprite/layer state, effect IDs and compositor state because those values exist inside the emulator.

This first Windows recorder is an **external process/OS observer**. It cannot infer private System-NNN VM state from an arbitrary closed-source game process. In particular, it does not claim to produce Ramen's commandOffset, dialogue, layers, activeEffects or compose_frame records. It records observable process and window lifecycle events and preserves a Ramen-compatible JSONL envelope.

Exact command-level parity requires a separately validated System-NNN instrumentation adapter (for example, a target-specific hook at the script dispatch and renderer boundaries). That adapter is not fabricated here: offsets, function signatures and memory layouts must be verified for the exact game build before reading them.

## Use

1. Run Trace.exe.
2. Select the original game's EXE.
3. Optionally add command-line arguments.
4. Choose an output JSONL file.
5. Press **Запустить игру + запись**. The game is launched by Trace and observed from process start.
6. Press **Остановить запись** to detach the debugger and finish the file. The intent is to leave the game running; actual detach support depends on the Windows/Wine implementation.
7. Press **Сравнить с Ramen**, select the emulator JSONL and the Windows JSONL, then save the standalone HTML report.

The comparison report normalizes each trace to its own first timestamp and displays both event timelines and per-event counts. It is useful for locating timing/order differences and correlating visible lifecycle events. It is not a semantic diff of SPT commands.

## Winlator notes

Try the Win32 build for a 32-bit game, or x64 for a 64-bit game. Winlator/Wine versions differ in their implementation of debugger and WinEvent APIs.

Trace detects the standard Wine runtime through the Wine-specific `wine_get_version` export in `ntdll.dll`. In that environment it launches the game without `DEBUG_ONLY_THIS_PROCESS` and uses the lower-fidelity process/window sampler by design. This avoids a known failure mode where a Wine build accepts the debug launch flag but `WaitForDebugEvent` immediately fails with `ERROR_INVALID_HANDLE`.

If the Wine export is hidden or the debugger fails at runtime with `ERROR_INVALID_HANDLE`, Trace records the error, attempts to detach, and switches to process/window sampling when the debugger reports that no valid debug handle exists. Other debugger errors remain visible in the log rather than being silently described as full capture.

The process/window sampler records process lifetime, CPU/memory samples and available WinEvent window events. The in-process `winmm.dll` proxy is independent of the external Debug API and can still record its configured WinMM, DirectDraw, DirectSound, GDI and file events when the game loads the proxy successfully.

The proxy configuration uses the dedicated filename `trace-proxy.ini`, not the generic `trace.ini`, to avoid colliding with a game's own configuration. With the default `AutoStart=0`, the proxy does **not** patch the game's import tables during startup. It registers F9/F10 hotkeys and waits; pressing F9 opens the JSONL segment and only then arms the API hooks. The optional low-level keyboard hook is disabled by default (`KeyboardHook=0`); ordinary `RegisterHotKey` handling is used. Set `AutoStart=1` only when startup-time instrumentation is specifically required, because that mode arms hooks as soon as the proxy loads.

A successful process launch alone does not prove that the game initialized or loaded the proxy.

The proxy records SPT file lifecycle metadata through the hooked Win32 file APIs: `spt_module_opened`, `spt_module_seek`, `spt_module_read` and `spt_module_closed`. These records contain the module path, file offsets, requested/completed byte counts and API result codes; they do **not** contain the bytes read or decoded script text. Both `CreateFileA/W` and `SetFilePointer/SetFilePointerEx` are observed. Memory-mapped I/O, native NT file calls and asynchronous completion APIs are not yet covered, so absence of these events does not prove the module was not loaded. Text drawing capture (`CaptureText`) is disabled by default.

The Debug API capture follows only the process launched directly by Trace; child helper processes are not followed.

The in-process proxy additionally instruments legacy multimedia paths used by older visual novels:

- WinMM mixer calls (mixerOpen, mixerClose, device/line/control queries and control changes) are recorded separately from wave/MIDI APIs.
- DirectDrawCreateEx is intercepted for the IDirectDraw7 interface. The proxy records surface creation, cooperative/display mode changes, blits, flips, locks/unlocks, and DC acquisition/release. It records operation metadata, not pixel contents.
- DirectSoundCreate8 is intercepted both by name and by the standard dsound.dll ordinal 11 import. The proxy records DirectSound device/buffer creation and core buffer operations including play/stop, cursor/lock/unlock, format, volume, pan and frequency. It records sizes and format metadata, not PCM sample data.

The COM instrumentation is deliberately bounded: DirectDraw surface-method hooks are installed for IDirectDraw7 returned from DirectDrawCreateEx, and DirectSound buffer hooks cover the base IDirectSoundBuffer interface returned by IDirectSound8::CreateSoundBuffer. Other DirectDraw interface versions, separately queried IDirectSoundBuffer8 interfaces, Direct3D/GPU commands, child helper processes and SPT interpreter internals are not covered. File-read interception remains limited to the hooked Win32 file APIs and recognized paths; it is not a complete filesystem monitor.

## Build from source

Use CMake with the Win32 architecture for a 32-bit build, or x64 for a 64-bit build. The GitHub Actions workflow builds and uploads both portable executables.
