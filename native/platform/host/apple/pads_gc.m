/* pads_gc.m: the game controllers of macOS and iOS (host/macos, host/ios), and a phone's own motor. */
#import <CoreHaptics/CoreHaptics.h>
#import <Foundation/Foundation.h>
#import <GameController/GameController.h>

#include <stdio.h>
#include <string.h>

#include "host_common.h"
#include "pads_gc.h"

/* ---- game controllers ------------------------------------------------------------- */
/* Any controller the system knows (Xbox, PlayStation, MFi, Switch Pro) through
 * GameController.framework, four at most, each in its place in s_pad until it is gone.
 * The list is looked at again at every read. */
typedef struct Pad {
    GCController *c;
    CHHapticEngine *engine;             /* the motor's, made when it first runs */
    id<CHHapticPatternPlayer> motor;    /* one event at full strength with no end */
    int runs;
} Pad;
static Pad s_pad[HOST_PADS];
static host_mutex *s_pads_lock;

static void motor_drop(Pad *p)
{
    if (p->motor && p->runs)
        [p->motor stopAtTime:CHHapticTimeImmediate error:nil];
    if (p->engine)
        [p->engine stopWithCompletionHandler:nil];
    p->motor = nil;
    p->engine = nil;
    p->runs = 0;
}

static void pad_drop(Pad *p)
{
    motor_drop(p);
    p->c = nil;
}

void pads_open(void)
{
    s_pads_lock = host_mutex_new();
    /* read with the window in the background too, as on the other systems: else what is let go there stays held */
    GCController.shouldMonitorBackgroundEvents = YES;
}

void pads_close(void)
{
    int i;
    @autoreleasepool {
        host_mutex_lock(s_pads_lock);
        for (i = 0; i < HOST_PADS; i++)
            pad_drop(&s_pad[i]);
        host_mutex_unlock(s_pads_lock);
    }
}

/* The system keeps a long press of such a button for itself (a picture of the screen) and gives a short one late:
 * the game is to have both at once */
static void ours(GCControllerButtonInput *b)
{
    if (b.boundToSystemGesture)
        b.preferredSystemGestureState = GCSystemGestureStateDisabled;
}

/* under the lock: the places brought up to date with the controllers there are */
static void pads_look(void)
{
    NSArray<GCController *> *all = GCController.controllers;
    int i;
    for (i = 0; i < HOST_PADS; i++)
        if (s_pad[i].c && ![all containsObject:s_pad[i].c])
            pad_drop(&s_pad[i]);
    for (GCController *c in all) {
        if (!c.extendedGamepad)
            continue;
        for (i = 0; i < HOST_PADS && s_pad[i].c != c; i++)
            ;
        if (i < HOST_PADS)
            continue;
        for (i = 0; i < HOST_PADS && s_pad[i].c; i++)
            ;
        if (i == HOST_PADS)
            break;
        s_pad[i].c = c;
        ours(c.extendedGamepad.buttonOptions);
        ours(c.extendedGamepad.buttonMenu);
        c.playerIndex = (GCControllerPlayerIndex)i;     /* its light */
    }
}

int host_pad_there(int i)
{
    int r;
    if (i < 0 || i >= HOST_PADS)
        return 0;
    @autoreleasepool {
        host_mutex_lock(s_pads_lock);
        pads_look();
        r = s_pad[i].c != nil;
        host_mutex_unlock(s_pads_lock);
    }
    return r;
}

/* what is printed on it. The system goes by the letters on a Nintendo pad, whose A is on the right:
 * here buttons are named by where they are */
static int kind_of(GCController *c)
{
    NSString *k = c.productCategory;
    if ([k hasPrefix:@"DualShock"] || [k hasPrefix:@"DualSense"] || [k containsString:@"PlayStation"])
        return HOST_PAD_PLAYSTATION;
    if ([k isEqualToString:@"Switch Pro Controller"] || [k isEqualToString:@"Nintendo Switch Joy-Con (L/R)"])
        return HOST_PAD_NINTENDO;
    return HOST_PAD_XBOX;
}

int host_pad_kind(int i)
{
    int r = HOST_PAD_XBOX;
    if (i < 0 || i >= HOST_PADS)
        return r;
    @autoreleasepool {
        host_mutex_lock(s_pads_lock);
        pads_look();
        if (s_pad[i].c)
            r = kind_of(s_pad[i].c);
        host_mutex_unlock(s_pads_lock);
    }
    return r;
}

/* the controller in place i; i < 0: the first there is */
static int pad_read(int i, host_pad *o)
{
    memset(o, 0, sizeof *o);
    o->pov = -1;
    if (i >= HOST_PADS)
        return 0;
    @autoreleasepool {
        GCController *c;
        GCExtendedGamepad *g;
        unsigned b = 0;
        int u, r, d, l, turned;
        host_mutex_lock(s_pads_lock);
        pads_look();
        if (i < 0)
            for (i = 0; i < HOST_PADS - 1 && !s_pad[i].c; i++)
                ;
        c = s_pad[i].c;
        host_mutex_unlock(s_pads_lock);
        g = c.extendedGamepad;
        if (!g)
            return 0;
        turned = kind_of(c) == HOST_PAD_NINTENDO;
        o->x = g.leftThumbstick.xAxis.value;
        o->y = -g.leftThumbstick.yAxis.value;
        o->z = g.rightTrigger.value - g.leftTrigger.value;
        o->rx = g.rightThumbstick.xAxis.value;
        o->ry = -g.rightThumbstick.yAxis.value;
        if (g.buttonA.pressed) b |= 1u << (turned ? 1 : 0);
        if (g.buttonB.pressed) b |= 1u << (turned ? 0 : 1);
        if (g.buttonX.pressed) b |= 1u << (turned ? 3 : 2);
        if (g.buttonY.pressed) b |= 1u << (turned ? 2 : 3);
        if (g.leftShoulder.pressed) b |= 1u << 4;
        if (g.rightShoulder.pressed) b |= 1u << 5;
        if (g.buttonOptions.pressed) b |= 1u << 6;
        if (g.buttonMenu.pressed) b |= 1u << 7;
        if (g.leftThumbstickButton.pressed) b |= 1u << 8;
        if (g.rightThumbstickButton.pressed) b |= 1u << 9;
        if (g.leftTrigger.value > 0.5f) b |= 1u << 10;
        if (g.rightTrigger.value > 0.5f) b |= 1u << 11;
        u = g.dpad.up.pressed;
        r = g.dpad.right.pressed;
        d = g.dpad.down.pressed;
        l = g.dpad.left.pressed;
        o->buttons = b | (unsigned)u << 12 | (unsigned)r << 13 | (unsigned)d << 14 | (unsigned)l << 15;
        o->pov = hostc_pov(o->buttons);
        return 1;
    }
}

int host_pad_read(host_pad *o) { return pad_read(-1, o); }

int host_pad_read_at(int i, host_pad *o)
{
    return pad_read(i < 0 ? HOST_PADS : i, o);
}

int host_pad_name(int i, char *buf, int n)
{
    int r = 0;
    if (i < 0 || i >= HOST_PADS || n <= 0)
        return 0;
    @autoreleasepool {
        host_mutex_lock(s_pads_lock);
        pads_look();
        if (s_pad[i].c) {
            const char *name = s_pad[i].c.vendorName.UTF8String;
            snprintf(buf, (size_t)n, "%s", name && *name ? name : "Controller");
            r = 1;
        }
        host_mutex_unlock(s_pads_lock);
    }
    return r;
}

/* under the lock: the pad's motor made ready to run; without a controller (p->c nil) the phone's own */
static int motor_make(Pad *p)
{
    NSError *err = nil;
    CHHapticEventParameter *strength, *heavy;
    CHHapticEvent *ev;
    CHHapticPattern *pat;
    if (p->motor)
        return 1;
    if (p->c)
        p->engine = [p->c.haptics createEngineWithLocality:GCHapticsLocalityDefault];
#if TARGET_OS_IPHONE
    else
        p->engine = [[CHHapticEngine alloc] initAndReturnError:&err];
#endif
    if (!p->engine || ![p->engine startAndReturnError:&err]) {
        p->engine = nil;
        return 0;
    }
    strength = [[CHHapticEventParameter alloc] initWithParameterID:CHHapticEventParameterIDHapticIntensity value:1.0f];
    /* (no sharpness: the heavy, slow motor) */
    heavy = [[CHHapticEventParameter alloc] initWithParameterID:CHHapticEventParameterIDHapticSharpness value:0.0f];
    ev = [[CHHapticEvent alloc] initWithEventType:CHHapticEventTypeHapticContinuous
                                       parameters:@[ strength, heavy ]
                                     relativeTime:0
                                         duration:GCHapticDurationInfinite];
    pat = [[CHHapticPattern alloc] initWithEvents:@[ ev ] parameters:@[] error:&err];
    p->motor = pat ? [p->engine createPlayerWithPattern:pat error:&err] : nil;
    if (!p->motor)
        motor_drop(p);
    return p->motor != nil;
}

/* under the lock: the motor on or off; 1 when it does as it is told */
static int motor_run(Pad *p, int on)
{
    int r = 1;
    if (on && !p->runs) {
        /* (an engine the system has stopped meanwhile is made anew) */
        r = motor_make(p) && [p->motor startAtTime:CHHapticTimeImmediate error:nil];
        if (!r) {
            motor_drop(p);
            r = motor_make(p) && [p->motor startAtTime:CHHapticTimeImmediate error:nil];
        }
        p->runs = r;
    } else if (!on && p->runs) {
        if (![p->motor stopAtTime:CHHapticTimeImmediate error:nil])
            motor_drop(p);
        p->runs = 0;
    }
    return r;
}

int host_pad_rumble(int i, int on)
{
    Pad *p;
    int r = 0;
    if (i < 0 || i >= HOST_PADS)
        return 0;
    p = &s_pad[i];
    @autoreleasepool {
        host_mutex_lock(s_pads_lock);
        if (p->c && p->c.haptics)
            r = motor_run(p, on);
        host_mutex_unlock(s_pads_lock);
    }
    return r;
}

#if TARGET_OS_IPHONE
int host_rumble(int on)
{
    static Pad own;                     /* (its c stays nil) */
    int r = 0;
    if (!CHHapticEngine.capabilitiesForHardware.supportsHaptics)
        return 0;
    @autoreleasepool {
        host_mutex_lock(s_pads_lock);
        r = motor_run(&own, on);
        host_mutex_unlock(s_pads_lock);
    }
    return r;
}
#endif
