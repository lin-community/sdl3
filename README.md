# sdl3

SDL3 core C API dynamic FFI bindings and idiomatic Lin wrappers for windowing, events, 2D rendering, audio streams, and timers.

Raw bindings (`src/raw.lin`) are generated directly from `headers/sdl3.h` using `bindgen --mode dynamic` (`core.ffi` C ABI types + `std.ffi` C-string helpers + `LoadLibraryA`/`dlopen`, zero link-time C toolchain dependency).

## Features

- **Dynamic Loading (`core.ffi` + `std.ffi`)**: Loads `SDL3` at runtime with cross-platform candidate resolution (`SDL3.dll` / `libSDL3.so.0` / `libSDL3.so` / `libSDL3.0.dylib` / `libSDL3.dylib`) and `LIN_SDL3_LIB` environment variable override.
- **Idiomatic `defer` Resource Management**: `Context`, `Window`, `Renderer`, `Texture`, and `AudioStream` all provide idempotent `Destroy()`/`Close()`/`Quit()` methods designed for Lin's `defer`.
- **Per-Context Shutdown**: `Context.Quit()` calls `SDL_QuitSubSystem(flags)` rather than global `SDL_Quit()`, so tearing down one context does not destroy subsystems initialized by other live contexts. Top-level `sdl3.Quit()` remains the explicit global shutdown.
- **Zero-Allocation Event Polling**: `ZeroEvent()` / `PollEvent()` initialize the 128-byte `SDL_Event` on the stack; `AudioStream.PutData` passes pinned list storage directly to SDL without an intermediate copy.
- **Safe `Event` Union Wrapper**: Wraps the 128-byte `@ReprC @Union SDL_Event` with safe accessors (`Type()`, `Timestamp()`, `IsQuit()`, `IsKeyDown()`, `AsKey()`, `AsWindow()`, `AsMouseMotion()`, `AsMouseButton()`, `AsMouseWheel()`).
- **Version & Value Helpers**: `Version` (`DecodeVersion` / `EncodeVersion` / `ToString` / `AtLeast`), `ColorRgba` / `ColorRgb` / color presets, `Rect`, `Point`, `AudioSpec`, and structured `SdlError`.

## Regenerating Raw Bindings

`src/raw.lin` is generated from `headers/sdl3.h` with [`bindgen`](https://github.com/lin-community/bindgen):

```bash
bindgen --mode dynamic \
  --input headers/sdl3.h \
  --output src/raw.lin \
  --lib SDL3 \
  --libs "libSDL3.so.0,libSDL3.0.dylib" \
  --env LIN_SDL3_LIB \
  --rename keep
```

## Quick Example

```lin
import sdl3

fun main() -> Unit ! sdl3.SdlError {
	if !sdl3.IsAvailable() {
		return .Ok(.())
	}

	let ctx = try sdl3.Init((sdl3.SDL_INIT_VIDEO | sdl3.SDL_INIT_EVENTS) as U32)
	defer ctx.Quit()

	let win = try ctx.CreateWindow(
		"Hello SDL3",
		800,
		600,
		sdl3.SDL_WINDOW_RESIZABLE | sdl3.SDL_WINDOW_HIGH_PIXEL_DENSITY,
	)
	defer win.Destroy()

	let ren = try win.CreateRenderer("")
	defer ren.Destroy()

	var running = true
	for running {
		for {
			match ctx.PollEvent() {
				.Some(ev) => {
					if ev.IsQuit() {
						running = false
					}
				}
				.None => break
			}
		}

		try ren.SetColor(sdl3.ColorRgb(24, 28, 36))
		try ren.Clear()
		try ren.SetColor(sdl3.COLOR_CYAN)
		try ren.FillRect(sdl3.Rect(100.0, 100.0, 200.0, 120.0))
		try ren.Present()
		ctx.Delay(16 as U32)
	}
	.Ok(.())
}
```

## Environment Variables

- `LIN_SDL3_LIB`: Optional explicit path to the SDL3 shared library (takes precedence over platform defaults).

## Development & Testing

All unit tests are headless-safe (no display or GPU required):

```bash
lin fmt --check .
lin check --deny-warnings .
lin test --no-cache -v .
```

## License

Apache-2.0
