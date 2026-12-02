# Mousse TODO

## Windowing

- [x] Visible window (Wayland: `wl_shm` buffer, attach and commit after configure)
- [x] Window title via `WindowCreateInfo`
- [ ] Close request sets platform shutdown flag
- [ ] Resize handling (configure -> new size)
- [ ] Minimize, maximize, fullscreen
- [ ] Focus gained/lost events
- [ ] Multiple windows (handle-based access)
- [ ] DPI / scale factor
- [ ] Cursor: visibility, shape, lock/confine
- [x] Window decorations on GNOME (`libdecor`)
- [ ] Monitor enumeration (size, refresh rate)
- [ ] Main window: define who owns the role (engine or game code), handle closing secondary windows, handle the main window being destroyed while others are open
- [ ] Close request stays a request: engine may defer it (e.g. "save before quit") and only then end the loop and destroy the window

## Input

### Mouse

- [ ] Position, buttons, wheel
- [ ] Relative motion for camera control
- [ ] Per-frame state (pressed, held, released), same model as keyboard

### Keyboard

- [ ] Linux backend: `wl_seat`, `wl_keyboard`, evdev to `KeyCode` table
- [ ] Close keymap fd
- [ ] Clear key state on focus loss
- [ ] Text input (xkbcommon), separate from key state

### Gamepad

- [ ] Device enumeration and hot-plug
- [ ] Buttons and axes, deadzones
- [ ] Rumble
- [ ] Windows: XInput, Linux: evdev

## Time

- [ ] High-resolution timer
- [ ] Sleep
- [ ] Fixed timestep helper

## Multithreading

- [ ] Thread abstraction (create, join, name, CPU count)
- [ ] Sync primitives (mutex, condition variable, atomics wrappers)
- [ ] Job system / task queue
- [ ] Propagate memory tag into jobs
- [ ] Platform events stay on the main thread

## Log

- [ ] Public color API (`set_color`, `reset_color`)
- [ ] No color codes when stdout is not a terminal
- [ ] Thread-safe output
- [ ] Runtime severity filter
- [ ] Timestamps
- [ ] Log to file

## File IO

- [ ] Path helpers (executable dir, user data dir, asset dir)
- [ ] Read/write whole file
- [ ] Memory-mapped files
- [ ] File watching (inotify / `ReadDirectoryChangesW`)
- [ ] Errors via `Error`, no exceptions

## Dynamic library / hot reload

- [ ] Load, unload, symbol lookup (`dlopen` / `LoadLibrary`)
- [ ] Game code interface with C ABI (init, update, shutdown)
- [ ] Game state owned by the engine, survives reload
- [ ] Copy library before loading (Windows locks the file)
- [ ] Trigger reload from file watcher
- [ ] ABI version check
- [ ] Allocator across the module boundary

## Vulkan integration

- [ ] Required instance extensions
- [ ] Surface creation per backend
- [ ] Swapchain recreation on resize

## Build and tooling

- [x] `mousse_build.sh`: ASan as opt-in argument
- [ ] Custom allocator: ASan guard on Linux too
- [ ] Generate `compile_commands.json`
- [ ] Release configuration
- [ ] Shader compile step
- [ ] `Error::OperationFailed` in the error enum
