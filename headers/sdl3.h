/*
 * Minimal self-contained SDL3 Core C API header for bindgen.
 * Covers SDL3 3.x ABI: Init/Version/Error, Window, Events & Input,
 * 2D Renderer, Audio Basics, and Timer.
 */
#ifndef SDL3_CORE_H_
#define SDL3_CORE_H_

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* --- Basic SDL3 integer typedefs --- */

typedef int8_t Sint8;
typedef uint8_t Uint8;
typedef int16_t Sint16;
typedef uint16_t Uint16;
typedef int32_t Sint32;
typedef uint32_t Uint32;
typedef int64_t Sint64;
typedef uint64_t Uint64;

/* --- Init / Version / Error --- */

typedef Uint32 SDL_InitFlags;

#define SDL_INIT_AUDIO    0x00000010u
#define SDL_INIT_VIDEO    0x00000020u
#define SDL_INIT_JOYSTICK 0x00000200u
#define SDL_INIT_HAPTIC   0x00001000u
#define SDL_INIT_GAMEPAD  0x00002000u
#define SDL_INIT_EVENTS   0x00004000u
#define SDL_INIT_SENSOR   0x00008000u
#define SDL_INIT_CAMERA   0x00010000u

extern SDL_DECLSPEC bool SDLCALL SDL_Init(SDL_InitFlags flags);
extern SDL_DECLSPEC void SDLCALL SDL_Quit(void);
extern SDL_DECLSPEC void SDLCALL SDL_QuitSubSystem(SDL_InitFlags flags);
extern SDL_DECLSPEC SDL_InitFlags SDLCALL SDL_WasInit(SDL_InitFlags flags);
extern SDL_DECLSPEC int SDLCALL SDL_GetVersion(void);
extern SDL_DECLSPEC const char * SDLCALL SDL_GetError(void);
extern SDL_DECLSPEC bool SDLCALL SDL_ClearError(void);

/* --- Window --- */

typedef struct SDL_Window SDL_Window;
typedef Uint32 SDL_WindowID;
typedef Uint64 SDL_WindowFlags;

#define SDL_WINDOW_FULLSCREEN         0x0000000000000001ULL
#define SDL_WINDOW_OPENGL             0x0000000000000002ULL
#define SDL_WINDOW_OCCLUDED           0x0000000000000004ULL
#define SDL_WINDOW_HIDDEN             0x0000000000000008ULL
#define SDL_WINDOW_BORDERLESS         0x0000000000000010ULL
#define SDL_WINDOW_RESIZABLE          0x0000000000000020ULL
#define SDL_WINDOW_MINIMIZED          0x0000000000000040ULL
#define SDL_WINDOW_MAXIMIZED          0x0000000000000080ULL
#define SDL_WINDOW_MOUSE_GRABBED      0x0000000000000100ULL
#define SDL_WINDOW_INPUT_FOCUS        0x0000000000000200ULL
#define SDL_WINDOW_MOUSE_FOCUS        0x0000000000000400ULL
#define SDL_WINDOW_EXTERNAL           0x0000000000000800ULL
#define SDL_WINDOW_MODAL              0x0000000000001000ULL
#define SDL_WINDOW_HIGH_PIXEL_DENSITY 0x0000000000002000ULL
#define SDL_WINDOW_ALWAYS_ON_TOP      0x0000000000010000ULL
#define SDL_WINDOW_VULKAN             0x0000000010000000ULL
#define SDL_WINDOW_METAL              0x0000000020000000ULL
#define SDL_WINDOW_TRANSPARENT        0x0000000040000000ULL

extern SDL_DECLSPEC SDL_Window * SDLCALL SDL_CreateWindow(const char *title, int w, int h, SDL_WindowFlags flags);
extern SDL_DECLSPEC void SDLCALL SDL_DestroyWindow(SDL_Window *window);
extern SDL_DECLSPEC bool SDLCALL SDL_SetWindowTitle(SDL_Window *window, const char *title);
extern SDL_DECLSPEC bool SDLCALL SDL_GetWindowSize(SDL_Window *window, int *w, int *h);
extern SDL_DECLSPEC bool SDLCALL SDL_SetWindowSize(SDL_Window *window, int w, int h);
extern SDL_DECLSPEC bool SDLCALL SDL_ShowWindow(SDL_Window *window);
extern SDL_DECLSPEC bool SDLCALL SDL_HideWindow(SDL_Window *window);

/* --- Events & Input --- */

typedef Uint32 SDL_KeyboardID;
typedef Uint32 SDL_MouseID;
typedef Uint32 SDL_MouseButtonFlags;
typedef Uint32 SDL_Keycode;
typedef Uint16 SDL_Keymod;
typedef Sint32 SDL_Scancode;
typedef Sint32 SDL_MouseWheelDirection;

typedef enum SDL_EventType {
    SDL_EVENT_FIRST = 0,
    SDL_EVENT_QUIT = 0x100,
    SDL_EVENT_TERMINATING = 0x101,
    SDL_EVENT_LOW_MEMORY = 0x102,
    SDL_EVENT_WINDOW_SHOWN = 0x202,
    SDL_EVENT_WINDOW_HIDDEN = 0x203,
    SDL_EVENT_WINDOW_EXPOSED = 0x204,
    SDL_EVENT_WINDOW_MOVED = 0x205,
    SDL_EVENT_WINDOW_RESIZED = 0x206,
    SDL_EVENT_WINDOW_PIXEL_SIZE_CHANGED = 0x207,
    SDL_EVENT_WINDOW_MINIMIZED = 0x209,
    SDL_EVENT_WINDOW_MAXIMIZED = 0x20A,
    SDL_EVENT_WINDOW_RESTORED = 0x20B,
    SDL_EVENT_WINDOW_MOUSE_ENTER = 0x20C,
    SDL_EVENT_WINDOW_MOUSE_LEAVE = 0x20D,
    SDL_EVENT_WINDOW_FOCUS_GAINED = 0x20E,
    SDL_EVENT_WINDOW_FOCUS_LOST = 0x20F,
    SDL_EVENT_WINDOW_CLOSE_REQUESTED = 0x210,
    SDL_EVENT_KEY_DOWN = 0x300,
    SDL_EVENT_KEY_UP = 0x301,
    SDL_EVENT_TEXT_EDITING = 0x302,
    SDL_EVENT_TEXT_INPUT = 0x303,
    SDL_EVENT_MOUSE_MOTION = 0x400,
    SDL_EVENT_MOUSE_BUTTON_DOWN = 0x401,
    SDL_EVENT_MOUSE_BUTTON_UP = 0x402,
    SDL_EVENT_MOUSE_WHEEL = 0x403,
    SDL_EVENT_JOYSTICK_AXIS_MOTION = 0x600,
    SDL_EVENT_GAMEPAD_AXIS_MOTION = 0x650,
    SDL_EVENT_GAMEPAD_BUTTON_DOWN = 0x651,
    SDL_EVENT_GAMEPAD_BUTTON_UP = 0x652,
    SDL_EVENT_USER = 0x8000,
    SDL_EVENT_LAST = 0xFFFF
} SDL_EventType;

typedef struct SDL_CommonEvent {
    Uint32 type;
    Uint32 reserved;
    Uint64 timestamp;
} SDL_CommonEvent;

typedef struct SDL_WindowEvent {
    Uint32 type;
    Uint32 reserved;
    Uint64 timestamp;
    SDL_WindowID windowID;
    Sint32 data1;
    Sint32 data2;
} SDL_WindowEvent;

typedef struct SDL_KeyboardEvent {
    Uint32 type;
    Uint32 reserved;
    Uint64 timestamp;
    SDL_WindowID windowID;
    SDL_KeyboardID which;
    SDL_Scancode scancode;
    SDL_Keycode key;
    SDL_Keymod mod;
    Uint16 raw;
    bool down;
    bool repeat;
} SDL_KeyboardEvent;

typedef struct SDL_MouseMotionEvent {
    Uint32 type;
    Uint32 reserved;
    Uint64 timestamp;
    SDL_WindowID windowID;
    SDL_MouseID which;
    SDL_MouseButtonFlags state;
    float x;
    float y;
    float xrel;
    float yrel;
} SDL_MouseMotionEvent;

typedef struct SDL_MouseButtonEvent {
    Uint32 type;
    Uint32 reserved;
    Uint64 timestamp;
    SDL_WindowID windowID;
    SDL_MouseID which;
    Uint8 button;
    bool down;
    Uint8 clicks;
    Uint8 padding;
    float x;
    float y;
} SDL_MouseButtonEvent;

typedef struct SDL_MouseWheelEvent {
    Uint32 type;
    Uint32 reserved;
    Uint64 timestamp;
    SDL_WindowID windowID;
    SDL_MouseID which;
    float x;
    float y;
    SDL_MouseWheelDirection direction;
    float mouse_x;
    float mouse_y;
    Sint32 integer_x;
    Sint32 integer_y;
} SDL_MouseWheelEvent;

typedef struct SDL_QuitEvent {
    Uint32 type;
    Uint32 reserved;
    Uint64 timestamp;
} SDL_QuitEvent;

typedef union SDL_Event {
    Uint32 type;
    SDL_CommonEvent common;
    SDL_WindowEvent window;
    SDL_KeyboardEvent key;
    SDL_MouseMotionEvent motion;
    SDL_MouseButtonEvent button;
    SDL_MouseWheelEvent wheel;
    SDL_QuitEvent quit;
    Uint8 padding[128];
} SDL_Event;

extern SDL_DECLSPEC bool SDLCALL SDL_PollEvent(SDL_Event *event);
extern SDL_DECLSPEC bool SDLCALL SDL_WaitEvent(SDL_Event *event);
extern SDL_DECLSPEC bool SDLCALL SDL_WaitEventTimeout(SDL_Event *event, Sint32 timeoutMS);
extern SDL_DECLSPEC const bool * SDLCALL SDL_GetKeyboardState(int *numkeys);
extern SDL_DECLSPEC SDL_MouseButtonFlags SDLCALL SDL_GetMouseState(float *x, float *y);
extern SDL_DECLSPEC SDL_Keymod SDLCALL SDL_GetModState(void);

/* --- 2D Renderer --- */

typedef struct SDL_Renderer SDL_Renderer;
typedef struct SDL_Texture SDL_Texture;

typedef struct SDL_FRect {
    float x;
    float y;
    float w;
    float h;
} SDL_FRect;

typedef struct SDL_FPoint {
    float x;
    float y;
} SDL_FPoint;

typedef struct SDL_Color {
    Uint8 r;
    Uint8 g;
    Uint8 b;
    Uint8 a;
} SDL_Color;

extern SDL_DECLSPEC SDL_Renderer * SDLCALL SDL_CreateRenderer(SDL_Window *window, const char *name);
extern SDL_DECLSPEC void SDLCALL SDL_DestroyRenderer(SDL_Renderer *renderer);
extern SDL_DECLSPEC bool SDLCALL SDL_SetRenderDrawColor(SDL_Renderer *renderer, Uint8 r, Uint8 g, Uint8 b, Uint8 a);
extern SDL_DECLSPEC bool SDLCALL SDL_RenderClear(SDL_Renderer *renderer);
extern SDL_DECLSPEC bool SDLCALL SDL_RenderPresent(SDL_Renderer *renderer);
extern SDL_DECLSPEC bool SDLCALL SDL_RenderLine(SDL_Renderer *renderer, float x1, float y1, float x2, float y2);
extern SDL_DECLSPEC bool SDLCALL SDL_RenderRect(SDL_Renderer *renderer, const SDL_FRect *rect);
extern SDL_DECLSPEC bool SDLCALL SDL_RenderFillRect(SDL_Renderer *renderer, const SDL_FRect *rect);
extern SDL_DECLSPEC bool SDLCALL SDL_RenderPoint(SDL_Renderer *renderer, float x, float y);
extern SDL_DECLSPEC void SDLCALL SDL_DestroyTexture(SDL_Texture *texture);

/* --- Audio Basics --- */

typedef Uint32 SDL_AudioDeviceID;

#define SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK  0xFFFFFFFFu
#define SDL_AUDIO_DEVICE_DEFAULT_RECORDING 0xFFFFFFFEu

typedef enum SDL_AudioFormat {
    SDL_AUDIO_UNKNOWN = 0x0000,
    SDL_AUDIO_U8      = 0x0008,
    SDL_AUDIO_S8      = 0x8008,
    SDL_AUDIO_S16LE   = 0x8010,
    SDL_AUDIO_S16BE   = 0x9010,
    SDL_AUDIO_S32LE   = 0x8020,
    SDL_AUDIO_S32BE   = 0x9020,
    SDL_AUDIO_F32LE   = 0x8120,
    SDL_AUDIO_F32BE   = 0x9120
} SDL_AudioFormat;

typedef struct SDL_AudioSpec {
    SDL_AudioFormat format;
    int channels;
    int freq;
} SDL_AudioSpec;

typedef struct SDL_AudioStream SDL_AudioStream;

typedef void (SDLCALL *SDL_AudioStreamCallback)(void *userdata, SDL_AudioStream *stream, int additional_amount, int total_amount);

extern SDL_DECLSPEC SDL_AudioStream * SDLCALL SDL_OpenAudioDeviceStream(SDL_AudioDeviceID devid, const SDL_AudioSpec *spec, SDL_AudioStreamCallback callback, void *userdata);
extern SDL_DECLSPEC bool SDLCALL SDL_PutAudioStreamData(SDL_AudioStream *stream, const void *buf, int len);
extern SDL_DECLSPEC bool SDLCALL SDL_ResumeAudioStreamDevice(SDL_AudioStream *stream);
extern SDL_DECLSPEC bool SDLCALL SDL_PauseAudioStreamDevice(SDL_AudioStream *stream);
extern SDL_DECLSPEC void SDLCALL SDL_DestroyAudioStream(SDL_AudioStream *stream);

/* --- Timer --- */

extern SDL_DECLSPEC Uint64 SDLCALL SDL_GetTicks(void);
extern SDL_DECLSPEC Uint64 SDLCALL SDL_GetTicksNS(void);
extern SDL_DECLSPEC void SDLCALL SDL_Delay(Uint32 ms);
extern SDL_DECLSPEC void SDLCALL SDL_DelayNS(Uint64 ns);
extern SDL_DECLSPEC Uint64 SDLCALL SDL_GetPerformanceCounter(void);
extern SDL_DECLSPEC Uint64 SDLCALL SDL_GetPerformanceFrequency(void);

#ifdef __cplusplus
}
#endif

#endif /* SDL3_CORE_H_ */
