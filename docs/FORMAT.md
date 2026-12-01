# Trace JSONL format and comparison model

## Common envelope

Every record is one UTF-8 JSON object followed by a newline.

| Field | Meaning |
|---|---|
| timestampUtc | UTC wall-clock timestamp, ISO-8601 with millisecond precision |
| sequence | Monotonically increasing record number within this file |
| thread | Recorder thread label |
| event | Event name |
| data | Event-specific JSON object |

This envelope matches the outer structure written by Ramen's SystemNnnDiagnosticLog.appendTraceLocked.

## Recorder event families

- trace_recording_started, trace_recording_stopped, trace_metadata
- native_process_created, native_process_exited, native_process_sample, native_process_wait_error
- native_debug_api_unavailable (reduced-fidelity fallback mode)
- native_debug_process_event, native_debug_event, native_debug_wait_error
- native_thread_created, native_thread_exited
- native_module_loaded, native_module_unloaded
- native_exception, native_debug_string, native_debug_rip
- native_window_*, native_dialog_*
- native_debugger_detached, native_debugger_detach_failed

## Correlation

Both files contain UTC wall-clock timestamps and ordered sequence numbers. The HTML comparison report computes each file's relative time from its own first record. It does not assume that two independent runs started at the same wall-clock instant.

Ramen events such as screen_tap, draw_frame_presented, compose_frame, scene_anomaly and unsupported_command remain distinct from Windows observer events. A future game-specific adapter can add those semantic records to the same envelope without changing the comparison reader.

## What is not observed

This recorder does not hook CreateFile/ReadFile, DirectDraw, DirectSound, Direct3D, GDI drawing calls, private engine functions or SPT command dispatch. It therefore cannot report which archive member was read, which script offset was executed, the active layer stack, effect parameters or the dialogue currently rendered. Those require a verified in-process adapter for the target executable.
