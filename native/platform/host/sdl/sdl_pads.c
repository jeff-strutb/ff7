/* sdl_pads.c: game controllers through SDL 3's gamepad API (sdl_pads.h).
 *
 * Every controller SDL knows: Xbox (XInput, GameInput), PlayStation
 * (DualShock 4, DualSense), Switch Pro and Joy-Cons, the Steam Deck's own and
 * the Steam Controller (through Steam Input, or SDL's own HIDAPI drivers
 * without Steam), and the thousands its controller database maps. Each in
 * the XInput layout host.h describes: SDL names the face buttons by place
 * (south, east, west, north), which are A, B, X and Y on an Xbox pad, so a
 * PlayStation pad's cross is A and a Nintendo pad's B is A, as the game's
 * prompts expect from where the button sits.
 *
 * There are four places. A controller that comes takes the first free one and keeps it until it is
 * pulled. One connected while the game runs is picked up at the next read (they are looked for at most
 * every 250 ms), one that goes frees its place at once. Reads may come from any thread: the places are
 * kept under a lock, and SDL's own reads under its. */
#include <SDL3/SDL.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "host_common.h"
#include "sdl_pads.h"

static SDL_Gamepad *s_pads[HOST_PADS];
static int s_up;
static SDL_Mutex *s_m;
static Uint64 s_looked;                /* when the list was last looked at (ms) */

int sdl_pads_init(int own_thread)
{
    if (s_up)
        return 1;
    /* read with the window in the background too, as XInput does */
    SDL_SetHint(SDL_HINT_JOYSTICK_ALLOW_BACKGROUND_EVENTS, "1");
    if (own_thread)
        SDL_SetHint(SDL_HINT_JOYSTICK_THREAD, "1");
    if (!SDL_InitSubSystem(SDL_INIT_GAMEPAD)) {
        fprintf(stderr, "host: gamepads: %s\n", SDL_GetError());
        return 0;
    }
    s_m = SDL_CreateMutex();
    s_up = 1;
    return 1;
}

void sdl_pads_quit(void)
{
    int i;
    if (!s_up)
        return;
    SDL_LockMutex(s_m);
    for (i = 0; i < HOST_PADS; i++)
        if (s_pads[i]) {
            SDL_RumbleGamepad(s_pads[i], 0, 0, 0);
            SDL_CloseGamepad(s_pads[i]);
            s_pads[i] = NULL;
        }
    s_up = 0;
    SDL_UnlockMutex(s_m);
    SDL_QuitSubSystem(SDL_INIT_GAMEPAD);
}

/* under s_m: the places brought up to date with what SDL sees */
static void look(void)
{
    SDL_JoystickID *ids;
    Uint64 now = SDL_GetTicks();
    int n = 0, i, k;
    SDL_UpdateGamepads();
    for (i = 0; i < HOST_PADS; i++)
        if (s_pads[i] && !SDL_GamepadConnected(s_pads[i])) {
            SDL_CloseGamepad(s_pads[i]);
            s_pads[i] = NULL;
        }
    if (s_looked && now - s_looked < 250)
        return;
    s_looked = now;
    ids = SDL_GetGamepads(&n);
    for (k = 0; ids && k < n; k++) {
        int place = -1;
        for (i = 0; i < HOST_PADS; i++) {
            if (s_pads[i] && SDL_GetGamepadID(s_pads[i]) == ids[k])
                break;
            if (!s_pads[i] && place < 0)
                place = i;
        }
        if (i < HOST_PADS || place < 0 || !(s_pads[place] = SDL_OpenGamepad(ids[k])))
            continue;
        SDL_SetGamepadPlayerIndex(s_pads[place], place);        /* its light */
        if (getenv("FF7_PAD_LOG"))
            fprintf(stderr, "host: pad %d: %s (%04x:%04x)\n", place, SDL_GetGamepadName(s_pads[place]),
                    SDL_GetGamepadVendor(s_pads[place]), SDL_GetGamepadProduct(s_pads[place]));
    }
    SDL_free(ids);
    /* (nothing drains SDL's event queue on Windows: what the reads put there goes) */
    SDL_FlushEvents(SDL_EVENT_JOYSTICK_AXIS_MOTION, SDL_EVENT_GAMEPAD_STEAM_HANDLE_UPDATED);
}

/* s_m taken, and the controller in place i, if there is one; i < 0: the first there is. leave() after it */
static SDL_Gamepad *enter(int i)
{
    if (!s_up || i >= HOST_PADS)
        return NULL;
    SDL_LockMutex(s_m);
    look();
    if (i < 0)
        for (i = 0; i < HOST_PADS - 1 && !s_pads[i]; i++)
            ;
    if (!s_pads[i])
        SDL_UnlockMutex(s_m);
    return s_pads[i];
}
static void leave(void) { SDL_UnlockMutex(s_m); }

static float axis(SDL_Gamepad *g, SDL_GamepadAxis a)
{
    float v = SDL_GetGamepadAxis(g, a) / 32767.0f;
    return v < -1 ? -1 : v;
}

static int pad_read(int i, host_pad *o)
{
    /* SDL's buttons in host_pad's order; the triggers are axes */
    static const SDL_GamepadButton k_buttons[16] = {
        SDL_GAMEPAD_BUTTON_SOUTH, SDL_GAMEPAD_BUTTON_EAST, SDL_GAMEPAD_BUTTON_WEST, SDL_GAMEPAD_BUTTON_NORTH,
        SDL_GAMEPAD_BUTTON_LEFT_SHOULDER, SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER, SDL_GAMEPAD_BUTTON_BACK,
        SDL_GAMEPAD_BUTTON_START, SDL_GAMEPAD_BUTTON_LEFT_STICK, SDL_GAMEPAD_BUTTON_RIGHT_STICK,
        SDL_GAMEPAD_BUTTON_INVALID, SDL_GAMEPAD_BUTTON_INVALID,
        SDL_GAMEPAD_BUTTON_DPAD_UP, SDL_GAMEPAD_BUTTON_DPAD_RIGHT, SDL_GAMEPAD_BUTTON_DPAD_DOWN,
        SDL_GAMEPAD_BUTTON_DPAD_LEFT,
    };
    SDL_Gamepad *g;
    float lt, rt;
    int k;
    memset(o, 0, sizeof *o);
    o->pov = -1;
    if (!(g = enter(i)))
        return 0;
    o->x = axis(g, SDL_GAMEPAD_AXIS_LEFTX);
    o->y = axis(g, SDL_GAMEPAD_AXIS_LEFTY);          /* SDL's: positive downward, as host_pad's */
    o->rx = axis(g, SDL_GAMEPAD_AXIS_RIGHTX);
    o->ry = axis(g, SDL_GAMEPAD_AXIS_RIGHTY);
    lt = axis(g, SDL_GAMEPAD_AXIS_LEFT_TRIGGER);
    rt = axis(g, SDL_GAMEPAD_AXIS_RIGHT_TRIGGER);
    o->z = rt - lt;
    for (k = 0; k < 16; k++)
        if (k_buttons[k] != SDL_GAMEPAD_BUTTON_INVALID && SDL_GetGamepadButton(g, k_buttons[k]))
            o->buttons |= 1u << k;
    leave();
    if (lt > 0.5f) o->buttons |= 1u << 10;
    if (rt > 0.5f) o->buttons |= 1u << 11;
    o->pov = hostc_pov(o->buttons);
    return 1;
}

int host_pad_read(host_pad *o) { return pad_read(-1, o); }
int host_pad_read_at(int i, host_pad *o) { return pad_read(i < 0 ? HOST_PADS : i, o); }

int host_pad_there(int i)
{
    if (i < 0 || !enter(i))
        return 0;
    leave();
    return 1;
}

int host_pad_name(int i, char *buf, int n)
{
    SDL_Gamepad *g;
    const char *name;
    if (i < 0 || n <= 0 || !(g = enter(i)))
        return 0;
    name = SDL_GetGamepadName(g);
    snprintf(buf, (size_t)n, "%s", name && *name ? name : "Controller");
    leave();
    return 1;
}

int host_pad_kind(int i)
{
    SDL_Gamepad *g;
    int r = HOST_PAD_XBOX;
    if (i < 0 || !(g = enter(i)))
        return r;
    switch (SDL_GetGamepadType(g)) {
    case SDL_GAMEPAD_TYPE_PS3:
    case SDL_GAMEPAD_TYPE_PS4:
    case SDL_GAMEPAD_TYPE_PS5:
        r = HOST_PAD_PLAYSTATION;
        break;
    case SDL_GAMEPAD_TYPE_NINTENDO_SWITCH_PRO:
    case SDL_GAMEPAD_TYPE_NINTENDO_SWITCH_JOYCON_LEFT:
    case SDL_GAMEPAD_TYPE_NINTENDO_SWITCH_JOYCON_RIGHT:
    case SDL_GAMEPAD_TYPE_NINTENDO_SWITCH_JOYCON_PAIR:
        r = HOST_PAD_NINTENDO;
        break;
    default:
        /* (pads of other makers with a Nintendo pad's letters: B is the lowest) */
        if (SDL_GetGamepadButtonLabel(g, SDL_GAMEPAD_BUTTON_SOUTH) == SDL_GAMEPAD_BUTTON_LABEL_B)
            r = HOST_PAD_NINTENDO;
        break;
    }
    leave();
    return r;
}

/* the heavy (low-frequency) motor at full, held until changed (SDL's longest is 65 seconds) */
int host_pad_rumble(int i, int on)
{
    SDL_Gamepad *g;
    int r;
    if (i < 0 || !(g = enter(i)))
        return 0;
    r = SDL_RumbleGamepad(g, on ? 0xFFFF : 0, 0, on ? 0xFFFF : 0);
    leave();
    return r;
}
