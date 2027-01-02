# sdl3

[English](README.md) | 简体中文

面向 [Lin](https://github.com/linlang-dev/lin)（`>= 0.22.0`）的 SDL3 核心 C API 动态 FFI 绑定与惯用封装，覆盖窗口、事件、2D 渲染、音频流、手柄、属性表与定时器。

原始绑定（`src/raw.lin` 与各子表）基于 `headers/sdl3.h` 通过 `bindgen --mode dynamic` 生成（`core.ffi` C ABI 类型 + `std.ffi` C 字符串辅助 + `LoadLibraryA`/`dlopen`，零编译期 C 工具链依赖）。

## 环境要求

- **Lin**：`>= 0.22.0`（已在 Lin `0.22.0` 验证）
- **依赖**：`"lin-community/dynload" = ">=0.1.7"`

## 安装

```toml
[dependencies]
"lin-community/sdl3" = "0.1.6"
```

## 功能特性

- **169 个 SDL3 动态符号与 6 张模块化子表**：按职责拆分为 `CoreApi`（`src/raw_core.lin`）、`WindowApi`（`src/raw_window.lin`）、`RenderApi`（`src/raw_render.lin`）、`InputApi`（`src/raw_input.lin`）、`AudioApi`（`src/raw_audio.lin`）与 `PlatformApi`（`src/raw_platform.lin`），并提供高层 `Gamepad`（`src/gamepad.lin`）、`Properties`（`src/properties.lin`）、`Surface` 与 `MetalView` 封装。
- **动态加载（`core.ffi` + `std.ffi`，经由 `dynload`）**：运行时按平台默认候选名加载 `SDL3`（`SDL3.dll` / `libSDL3.so.0` / `libSDL3.so` / `libSDL3.0.dylib` / `libSDL3.dylib`），支持 `LIN_SDL3_LIB` 环境变量覆盖。
- **惯用 `defer` 资源管理**：`Context`、`Window`、`Renderer`、`Texture`、`AudioStream`、`AudioDevice` 均提供适配 `defer` 的幂等 `Destroy()`/`Close()`/`Quit()` 方法。
- **按上下文退出**：`Context.Quit()` 调用 `SDL_QuitSubSystem(flags)` 而非全局 `SDL_Quit()`，避免单个上下文销毁破坏其他存活上下文的子系统；全局关闭保留在顶层 `sdl3.Quit()`。
- **零分配事件轮询**：`ZeroEvent()` / `PollEvent()` 在栈上初始化 128 字节 `SDL_Event`；`AudioStream.PutData` 直接传入固定切片存储，避免中间拷贝。
- **安全 `Event` 联合封装**：封装 128 字节 `@ReprC @Union SDL_Event`，提供安全访问器（`Type()`、`Timestamp()`、`IsQuit()`、`IsKeyDown()`、`AsKey()`、`AsWindow()`、`AsMouseMotion()`、`AsMouseButton()`、`AsMouseWheel()`）。
- **版本与值类型辅助**：`Version`（`DecodeVersion` / `EncodeVersion` / `ToString` / `AtLeast`）、`ColorRgba` / `ColorRgb` / 预设颜色、`Rect`、`Point`、`AudioSpec` 与结构化 `SdlError`。

## 重新生成原始绑定

`src/raw.lin` 可通过 [`bindgen`](https://github.com/lin-community/bindgen) 从 `headers/sdl3.h` 生成：

```bash
bindgen --mode dynamic \
  --input headers/sdl3.h \
  --output src/raw.lin \
  --lib SDL3 \
  --libs "libSDL3.so.0,libSDL3.0.dylib" \
  --env LIN_SDL3_LIB \
  --rename keep
```

## 快速示例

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

## 环境变量

- `LIN_SDL3_LIB`：可选的 SDL3 共享库显式路径（优先级高于平台默认路径）。

## 性能基准

`sdl3` `0.1.6` / Lin `0.22.0` 实测中位数（`aarch64-macos`，`lin bench --opt speed --time 100ms --samples 3`）：

| 基准项 | 中位数 | B/op | allocs/op |
| :--- | :---: | :---: | :---: |
| `BenchCandidateLibraryPaths` | `713.3 ns` | `225 B` | `4` |
| `BenchEncodeDecodeVersion` | `9.8 ns` | `0 B` | `0` |
| `BenchColorAndRect` | `9.3 ns` | `0 B` | `0` |

## 开发与测试

所有单元测试均为无头安全（无需显示器或 GPU）：

```bash
lin fmt --check .
lin check --deny-warnings --include-tests .
lin test --no-cache -v .
lin test --no-cache --opt speed .
lin test --no-cache --race .
lin test --no-cache --ubsan .
```

## 许可证

Apache-2.0
