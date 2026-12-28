/* host_macos.m: the macOS host: a Cocoa window, the keyboard and game controllers, and Core Audio
 * out. The game controllers are host/apple's.
 *
 * platform/main.c keeps host_pump running on the main thread, which drains Cocoa's queue; this
 * host never runs [NSApp run]. The game draws from a thread of its own into the window's
 * CAMetalLayer, so a window being resized, or a menu held open, does not stop it. What that thread
 * may ask of the window (its size, whether it can be seen) is kept in host_common.c, for AppKit
 * answers the main thread only.
 *
 * Saves and settings: the folder "Final Fantasy VII Saves" beside the app, or save beside a program without an
 * app around it; where that cannot be written, ~/Library/Application Support/Final Fantasy VII (FF7_SAVE). */
#import <Cocoa/Cocoa.h>
#import <QuartzCore/QuartzCore.h>
#import <Metal/Metal.h>
#import <AudioToolbox/AudioToolbox.h>
#import <IOKit/hidsystem/IOLLEvent.h>

#include "host_common.h"
#include "pads_gc.h"

static char s_save[1024], s_res[1024];
static id s_awake;                    /* held while the game runs: the display stays on */

/* ---- process -------------------------------------------------------------------- */
@interface FF7AppDelegate : NSObject <NSApplicationDelegate>
@end
@implementation FF7AppDelegate
/* Quit, from the menu or the Dock: the game is asked to end, and main() returns */
- (NSApplicationTerminateReply)applicationShouldTerminate:(NSApplication *)app
{
    (void)app;
    hostc_close();
    return NSTerminateCancel;
}
- (BOOL)applicationSupportsSecureRestorableState:(NSApplication *)app { (void)app; return YES; }
@end

static FF7AppDelegate *s_app_delegate;

static NSMenu *menu_add(NSMenu *bar, NSString *title)
{
    NSMenuItem *item = [NSMenuItem new];
    NSMenu *m = [[NSMenu alloc] initWithTitle:title];
    [item setSubmenu:m];
    [bar addItem:item];
    return m;
}

static void menus(void)
{
    NSMenu *bar = [NSMenu new], *m;
    NSMenuItem *i;
    NSString *name = @HOST_APP_NAME;
    m = menu_add(bar, name);
    [m addItemWithTitle:[@"Hide " stringByAppendingString:name] action:@selector(hide:) keyEquivalent:@"h"];
    i = [m addItemWithTitle:@"Hide Others" action:@selector(hideOtherApplications:) keyEquivalent:@"h"];
    [i setKeyEquivalentModifierMask:NSEventModifierFlagOption | NSEventModifierFlagCommand];
    [m addItem:[NSMenuItem separatorItem]];
    [m addItemWithTitle:[@"Quit " stringByAppendingString:name] action:@selector(terminate:) keyEquivalent:@"q"];
    m = menu_add(bar, @"View");
    i = [m addItemWithTitle:@"Enter Full Screen" action:@selector(toggleFullScreen:) keyEquivalent:@"f"];
    [i setKeyEquivalentModifierMask:NSEventModifierFlagControl | NSEventModifierFlagCommand];
    m = menu_add(bar, @"Window");
    [m addItemWithTitle:@"Minimize" action:@selector(performMiniaturize:) keyEquivalent:@"m"];
    [m addItemWithTitle:@"Zoom" action:@selector(performZoom:) keyEquivalent:@""];
    [m addItemWithTitle:@"Close" action:@selector(performClose:) keyEquivalent:@"w"];
    [NSApp setMainMenu:bar];
    [NSApp setWindowsMenu:m];
}

void host_init(int argc, char **argv)
{
    (void)argc;
    (void)argv;
    hostc_init();
    pads_open();
    @autoreleasepool {
        NSBundle *b = [NSBundle mainBundle];
        NSString *r = [b resourcePath], *p = [[b bundlePath] stringByDeletingLastPathComponent];
        const char *e = getenv("FF7_RESDIR"), *beside[2];

        [NSApplication sharedApplication];
        [NSApp setActivationPolicy:NSApplicationActivationPolicyRegular];
        s_app_delegate = [FF7AppDelegate new];
        [NSApp setDelegate:s_app_delegate];
        menus();
        [NSApp finishLaunching];

        /* without an app around it, the program's folder is both */
        snprintf(s_res, sizeof s_res, "%s", e ? e : r ? [r fileSystemRepresentation] : ".");
        beside[0] = r ? [r fileSystemRepresentation] : ".";
        beside[1] = p ? [p fileSystemRepresentation] : NULL;     /* beside the app */
        hostc_find_data(beside, 2);

        e = getenv("FF7_SAVE");
        if (e && e[0]) {
            snprintf(s_save, sizeof s_save, "%s", e);
            [[NSFileManager defaultManager] createDirectoryAtPath:[NSString stringWithUTF8String:s_save]
                                      withIntermediateDirectories:YES attributes:nil error:nil];
        } else {
            NSString *base = [NSSearchPathForDirectoriesInDomains(NSApplicationSupportDirectory,
                                                                 NSUserDomainMask, YES) firstObject];
            char old[1024];
            if ([[b bundlePath] hasSuffix:@".app"])
                snprintf(s_save, sizeof s_save, "%s/" HOST_APP_NAME " Saves", [p fileSystemRepresentation]);
            else
                snprintf(s_save, sizeof s_save, "%s/save", [[b bundlePath] fileSystemRepresentation]);
            snprintf(old, sizeof old, "%s/" HOST_APP_NAME, base ? [base fileSystemRepresentation] : ".");
            hostc_make_saves(s_save, sizeof s_save, old);
        }
        /* a game played with a controller must not let the display sleep, nor be napped */
        s_awake = [[NSProcessInfo processInfo]
            beginActivityWithOptions:NSActivityUserInitiated | NSActivityLatencyCritical |
                                     NSActivityIdleDisplaySleepDisabled
                              reason:@HOST_APP_NAME];
    }
}

void host_shutdown(void)
{
    host_audio_close();
    pads_close();
    host_window_close();
    if (s_awake)
        [[NSProcessInfo processInfo] endActivity:s_awake];
    s_awake = nil;
}

const char *host_save_dir(void) { return s_save; }
const char *host_resource_dir(void) { return s_res; }

/* ---- keys: mac virtual key -> DirectInput scan code and Win32 virtual key ---------- */
static const struct { uint16_t mac; uint8_t dik; uint8_t vk; } k_keys[] = {
    { 0x35, 0x01, 0x1B }, { 0x24, 0x1C, 0x0D }, { 0x4C, 0x9C, 0x0D }, { 0x31, 0x39, 0x20 },
    { 0x30, 0x0F, 0x09 }, { 0x33, 0x0E, 0x08 },
    { 0x7B, 0xCB, 0x25 }, { 0x7C, 0xCD, 0x27 }, { 0x7E, 0xC8, 0x26 }, { 0x7D, 0xD0, 0x28 },
    { 0x38, 0x2A, 0x10 }, { 0x3C, 0x36, 0x10 }, { 0x3B, 0x1D, 0x11 }, { 0x3E, 0x9D, 0x11 },
    { 0x3A, 0x38, 0x12 }, { 0x3D, 0xB8, 0x12 },
    { 0x00, 0x1E, 'A' }, { 0x0B, 0x30, 'B' }, { 0x08, 0x2E, 'C' }, { 0x02, 0x20, 'D' },
    { 0x0E, 0x12, 'E' }, { 0x03, 0x21, 'F' }, { 0x05, 0x22, 'G' }, { 0x04, 0x23, 'H' },
    { 0x22, 0x17, 'I' }, { 0x26, 0x24, 'J' }, { 0x28, 0x25, 'K' }, { 0x25, 0x26, 'L' },
    { 0x2E, 0x32, 'M' }, { 0x2D, 0x31, 'N' }, { 0x1F, 0x18, 'O' }, { 0x23, 0x19, 'P' },
    { 0x0C, 0x10, 'Q' }, { 0x0F, 0x13, 'R' }, { 0x01, 0x1F, 'S' }, { 0x11, 0x14, 'T' },
    { 0x20, 0x16, 'U' }, { 0x09, 0x2F, 'V' }, { 0x0D, 0x11, 'W' }, { 0x07, 0x2D, 'X' },
    { 0x10, 0x15, 'Y' }, { 0x06, 0x2C, 'Z' },
    { 0x12, 0x02, '1' }, { 0x13, 0x03, '2' }, { 0x14, 0x04, '3' }, { 0x15, 0x05, '4' },
    { 0x17, 0x06, '5' }, { 0x16, 0x07, '6' }, { 0x1A, 0x08, '7' }, { 0x1C, 0x09, '8' },
    { 0x19, 0x0A, '9' }, { 0x1D, 0x0B, '0' },
    { 0x7A, 0x3B, 0x70 }, { 0x78, 0x3C, 0x71 }, { 0x63, 0x3D, 0x72 }, { 0x76, 0x3E, 0x73 },
    { 0x60, 0x3F, 0x74 }, { 0x61, 0x40, 0x75 }, { 0x62, 0x41, 0x76 }, { 0x64, 0x42, 0x77 },
    { 0x65, 0x43, 0x78 }, { 0x6D, 0x44, 0x79 }, { 0x67, 0x57, 0x7A }, { 0x6F, 0x58, 0x7B },
    { 0x32, 0x29, 0xC0 }, { 0x1B, 0x0C, 0xBD }, { 0x18, 0x0D, 0xBB }, { 0x21, 0x1A, 0xDB },
    { 0x1E, 0x1B, 0xDD }, { 0x2A, 0x2B, 0xDC }, { 0x29, 0x27, 0xBA }, { 0x27, 0x28, 0xDE },
    { 0x2B, 0x33, 0xBC }, { 0x2F, 0x34, 0xBE }, { 0x2C, 0x35, 0xBF },
    { 0x73, 0xC7, 0x24 }, { 0x74, 0xC9, 0x21 }, { 0x77, 0xCF, 0x23 }, { 0x79, 0xD1, 0x22 },
    { 0x72, 0xD2, 0x2D }, { 0x75, 0xD3, 0x2E },
    { 0x52, 0x52, 0x60 }, { 0x53, 0x4F, 0x61 }, { 0x54, 0x50, 0x62 }, { 0x55, 0x51, 0x63 },
    { 0x56, 0x4B, 0x64 }, { 0x57, 0x4C, 0x65 }, { 0x58, 0x4D, 0x66 }, { 0x59, 0x47, 0x67 },
    { 0x5B, 0x48, 0x68 }, { 0x5C, 0x49, 0x69 }, { 0x41, 0x53, 0x6E }, { 0x43, 0x37, 0x6A },
    { 0x45, 0x4E, 0x6B }, { 0x4E, 0x4A, 0x6D }, { 0x4B, 0xB5, 0x6F },
};

static uint8_t s_down[128];          /* by mac key code: held, for modifier changes */

static void key_event(uint16_t mac, int down)
{
    size_t i;
    if (mac < 128) {
        if (s_down[mac] == down)
            return;               /* auto-repeat and modifier duplicates */
        s_down[mac] = (uint8_t)down;
    }
    for (i = 0; i < sizeof k_keys / sizeof k_keys[0]; i++)
        if (k_keys[i].mac == mac) {
            hostc_key(k_keys[i].vk, k_keys[i].dik, down);
            return;
        }
}

/* ---- the window ----------------------------------------------------------------- */
@interface FF7View : NSView
@end

@interface FF7WindowDelegate : NSObject <NSWindowDelegate>
@end

static NSWindow *s_win;
static FF7View *s_view;
static CAMetalLayer *s_layer;
static FF7WindowDelegate *s_delegate;
static int s_want_full, s_turning;       /* full screen asked for; its animation runs */

/* the drawing area in true pixels */
static void size_changed(void)
{
    CGFloat sc;
    CGSize b;
    if (!s_win || !s_view)
        return;
    sc = [s_win backingScaleFactor];
    b = [s_view bounds].size;
    if ([s_layer contentsScale] != sc)
        [s_layer setContentsScale:sc];
    hostc_size((int)floor(b.width * sc + 0.5), (int)floor(b.height * sc + 0.5));
}

/* the rate of the display the window is on: its mode's own (59.94), or the most it can do when
 * the mode does not say */
static void screen_changed(void)
{
    NSScreen *s = [s_win screen] ?: [NSScreen mainScreen];
    CGDirectDisplayID id = [[[s deviceDescription] objectForKey:@"NSScreenNumber"] unsignedIntValue];
    CGDisplayModeRef m = CGDisplayCopyDisplayMode(id);
    double hz = m ? CGDisplayModeGetRefreshRate(m) : 0;
    if (m)
        CGDisplayModeRelease(m);
    if (hz <= 1)
        hz = (double)[s maximumFramesPerSecond];
    hostc_refresh(hz);
}

static void full_step(void)
{
    if (s_win && !s_turning && s_want_full != (([s_win styleMask] & NSWindowStyleMaskFullScreen) != 0))
        [s_win toggleFullScreen:nil];
}

@implementation FF7View
- (CALayer *)makeBackingLayer
{
    CGColorSpaceRef srgb = CGColorSpaceCreateWithName(kCGColorSpaceSRGB);
    s_layer = [CAMetalLayer layer];
    [s_layer setPixelFormat:MTLPixelFormatBGRA8Unorm];
    [s_layer setFramebufferOnly:YES];
    [s_layer setOpaque:YES];
    [s_layer setColorspace:srgb];            /* the game's colours, on a wide-gamut display too */
    [s_layer setBackgroundColor:CGColorGetConstantColor(kCGColorBlack)];
    CGColorSpaceRelease(srgb);
    return s_layer;
}
- (BOOL)wantsUpdateLayer { return YES; }
- (BOOL)isOpaque { return YES; }
- (BOOL)acceptsFirstResponder { return YES; }
- (void)setFrameSize:(NSSize)s
{
    [super setFrameSize:s];
    size_changed();
}
- (void)viewDidChangeBackingProperties
{
    [super viewDidChangeBackingProperties];
    size_changed();
}
/* the game has no pointer: the system's is hidden over the view, until a menu asks for it */
- (void)resetCursorRects
{
    static NSCursor *blank;
    if (hostc_cursor_on()) {
        [self addCursorRect:[self bounds] cursor:[NSCursor arrowCursor]];
        return;
    }
    if (!blank) {
        NSImage *img = [[NSImage alloc] initWithSize:NSMakeSize(1, 1)];
        blank = [[NSCursor alloc] initWithImage:img hotSpot:NSZeroPoint];
    }
    [self addCursorRect:[self bounds] cursor:blank];
}
- (void)point:(NSEvent *)ev pressed:(int)pressed
{
    NSPoint at = [self convertPoint:[ev locationInWindow] fromView:nil];
    CGFloat k = [s_win backingScaleFactor];
    hostc_point((float)(at.x * k), (float)(([self bounds].size.height - at.y) * k), pressed);
}
- (void)mouseMoved:(NSEvent *)ev { [self point:ev pressed:0]; }
- (void)mouseDragged:(NSEvent *)ev { [self point:ev pressed:0]; }
- (void)mouseDown:(NSEvent *)ev { [self point:ev pressed:1]; }
- (void)keyDown:(NSEvent *)ev
{
    NSString *c;
    if ([ev modifierFlags] & NSEventModifierFlagCommand)
        return;                              /* a shortcut the menus did not want */
    key_event([ev keyCode], 1);
    c = [ev characters];
    if (![ev isARepeat] && [c length] == 1) {
        unichar ch = [c characterAtIndex:0];
        if (ch == 0x7F)
            ch = 0x08;                       /* the Mac's Backspace */
        if (hostc_writes(ch) || ch == 0x0D || ch == 0x08 || ch == 0x1B)
            hostc_char(ch);
    }
}
- (void)keyUp:(NSEvent *)ev { key_event([ev keyCode], 0); }
- (void)flagsChanged:(NSEvent *)ev
{
    /* a modifier's own key code: down when its side's bit is set, or, from a keyboard that does
     * not tell the sides apart, when the modifier is */
    static const struct { uint16_t key; NSUInteger side, both, any; } m[] = {
        { 0x38, NX_DEVICELSHIFTKEYMASK, NX_DEVICELSHIFTKEYMASK | NX_DEVICERSHIFTKEYMASK, NSEventModifierFlagShift },
        { 0x3C, NX_DEVICERSHIFTKEYMASK, NX_DEVICELSHIFTKEYMASK | NX_DEVICERSHIFTKEYMASK, NSEventModifierFlagShift },
        { 0x3B, NX_DEVICELCTLKEYMASK, NX_DEVICELCTLKEYMASK | NX_DEVICERCTLKEYMASK, NSEventModifierFlagControl },
        { 0x3E, NX_DEVICERCTLKEYMASK, NX_DEVICELCTLKEYMASK | NX_DEVICERCTLKEYMASK, NSEventModifierFlagControl },
        { 0x3A, NX_DEVICELALTKEYMASK, NX_DEVICELALTKEYMASK | NX_DEVICERALTKEYMASK, NSEventModifierFlagOption },
        { 0x3D, NX_DEVICERALTKEYMASK, NX_DEVICELALTKEYMASK | NX_DEVICERALTKEYMASK, NSEventModifierFlagOption },
    };
    NSUInteger f = [ev modifierFlags];
    size_t i;
    for (i = 0; i < sizeof m / sizeof m[0]; i++)
        if (m[i].key == [ev keyCode])
            key_event(m[i].key, (f & ((f & m[i].both) ? m[i].side : m[i].any)) != 0);
}
@end

@implementation FF7WindowDelegate
- (BOOL)windowShouldClose:(NSWindow *)w
{
    (void)w;
    hostc_close();
    return NO;                /* the window goes when the game has ended */
}
- (void)windowDidBecomeKey:(NSNotification *)n { (void)n; hostc_focus(1); }
- (void)windowDidResignKey:(NSNotification *)n
{
    size_t i;
    (void)n;
    /* keys held when focus leaves go up, or they stay down for good */
    for (i = 0; i < 128; i++)
        if (s_down[i])
            key_event((uint16_t)i, 0);
    hostc_focus(0);
}
- (void)windowDidChangeOcclusionState:(NSNotification *)n
{
    (void)n;
    hostc_visible(([s_win occlusionState] & NSWindowOcclusionStateVisible) != 0);
}
- (void)windowDidChangeScreen:(NSNotification *)n { (void)n; screen_changed(); size_changed(); }
- (void)displaysChanged:(NSNotification *)n { (void)n; screen_changed(); }
- (void)windowWillEnterFullScreen:(NSNotification *)n { (void)n; s_turning = s_want_full = 1; }
- (void)windowWillExitFullScreen:(NSNotification *)n { (void)n; s_turning = 1; s_want_full = 0; }
/* what was asked for while the animation ran happens after it */
- (void)turned:(int)full
{
    s_turning = 0;
    hostc_full(full);
    dispatch_async(dispatch_get_main_queue(), ^{ full_step(); });
}
- (void)windowDidEnterFullScreen:(NSNotification *)n { (void)n; [self turned:1]; }
- (void)windowDidExitFullScreen:(NSNotification *)n { (void)n; [self turned:0]; }
- (void)windowDidFailToEnterFullScreen:(NSWindow *)w { (void)w; s_turning = s_want_full = 0; hostc_full(0); }
- (void)windowDidFailToExitFullScreen:(NSWindow *)w { (void)w; s_turning = 0; s_want_full = 1; hostc_full(1); }
@end

int host_window_open(const char *title)
{
    @autoreleasepool {
        NSScreen *scr = [NSScreen mainScreen];
        NSRect room = scr ? [scr visibleFrame] : NSMakeRect(0, 0, 1280, 800);
        CGFloat sc = scr ? [scr backingScaleFactor] : 1;
        NSRect r;
        int w, h;
        if (s_win)
            return 1;
        if (hostc_env_size(&w, &h)) {
            r = NSMakeRect(0, 0, w / sc, h / sc);
        } else {
            hostc_first_size((int)room.size.width, (int)room.size.height, &w, &h);
            r = NSMakeRect(0, 0, w, h);
        }
        s_win = [[NSWindow alloc] initWithContentRect:r
                                            styleMask:NSWindowStyleMaskTitled | NSWindowStyleMaskClosable |
                                                      NSWindowStyleMaskMiniaturizable | NSWindowStyleMaskResizable
                                              backing:NSBackingStoreBuffered
                                                defer:NO];
        if (!s_win)
            return 0;
        [s_win setReleasedWhenClosed:NO];
        [s_win setRestorable:NO];
        [s_win setTitle:[NSString stringWithUTF8String:title ? title : HOST_APP_NAME]];
        [s_win setContentMinSize:NSMakeSize(1, 1)];
        [s_win setCollectionBehavior:NSWindowCollectionBehaviorFullScreenPrimary];
        s_view = [[FF7View alloc] initWithFrame:r];
        [s_view setWantsLayer:YES];
        [s_view setLayerContentsRedrawPolicy:NSViewLayerContentsRedrawNever];
        (void)[s_view layer];                /* made now */
        hostc_handle((__bridge void *)s_layer);
        s_delegate = [FF7WindowDelegate new];
        [s_win setDelegate:s_delegate];
        [[NSNotificationCenter defaultCenter] addObserver:s_delegate selector:@selector(displaysChanged:)
                                                     name:NSApplicationDidChangeScreenParametersNotification
                                                   object:nil];
        [s_win setContentView:s_view];
        [s_win setAcceptsMouseMovedEvents:YES];
        [s_win center];
        hostc_visible(1);
        [s_win makeKeyAndOrderFront:nil];
        [s_win makeFirstResponder:s_view];
        size_changed();
        screen_changed();
        if (!hostc_env_on("FF7_NOACTIVATE"))   /* a run started in the background stays there */
            [NSApp activateIgnoringOtherApps:YES];
        if (hostc_env_on("FF7_FULLSCREEN"))
            host_fullscreen(1);
    }
    return s_layer != nil;
}

void host_window_close(void)
{
    if (s_win) {
        [[NSNotificationCenter defaultCenter] removeObserver:s_delegate];
        [s_win setDelegate:nil];
        [s_win orderOut:nil];
        hostc_visible(0);
        hostc_handle(NULL);
        s_win = nil;
        s_view = nil;
        s_layer = nil;
    }
}

/* the layer's drawable follows here, on the thread that draws, so that it never changes size
 * under a frame */
void host_window_pixels(int *w, int *h)
{
    CAMetalLayer *l = (__bridge CAMetalLayer *)host_window_handle();
    CGSize want;
    *w = *h = 0;
    if (!l)
        return;
    hostc_get_size(w, h);
    want = CGSizeMake(*w, *h);
    if (*w > 0 && *h > 0 && !CGSizeEqualToSize([l drawableSize], want))
        [l setDrawableSize:want];
}

void host_fullscreen(int on)
{
    dispatch_async(dispatch_get_main_queue(), ^{
        s_want_full = on != 0;
        full_step();
    });
}

void host_cursor(int on)
{
    hostc_cursor(on);
    dispatch_async(dispatch_get_main_queue(), ^{
        if (s_win)
            [s_win invalidateCursorRectsForView:s_view];
    });
}

void host_pump(uint32_t wait_ms)
{
    @autoreleasepool {
        NSDate *until = wait_ms == 0 ? [NSDate distantPast]
                      : wait_ms == 0xFFFFFFFFu ? [NSDate distantFuture]
                      : [NSDate dateWithTimeIntervalSinceNow:wait_ms / 1000.0];
        NSEvent *e;
        while ((e = [NSApp nextEventMatchingMask:NSEventMaskAny untilDate:until
                                          inMode:NSDefaultRunLoopMode dequeue:YES]) != nil) {
            /* AppKit keeps a key's release from the window while Command is held */
            if ([e type] == NSEventTypeKeyUp && ([e modifierFlags] & NSEventModifierFlagCommand))
                [[NSApp keyWindow] sendEvent:e];
            else
                [NSApp sendEvent:e];
            until = [NSDate distantPast];      /* the rest of what is queued, no more waiting */
        }
    }
}

static void message(const char *text, const char *caption)
{
    @autoreleasepool {
        NSAlert *a = [NSAlert new];
        [a setMessageText:[NSString stringWithUTF8String:caption ? caption : HOST_APP_NAME] ?: @HOST_APP_NAME];
        [a setInformativeText:[NSString stringWithUTF8String:text ? text : ""] ?: @""];
        [NSApp activateIgnoringOtherApps:YES];
        [a runModal];
    }
}

void host_message_box(const char *text, const char *caption)
{
    if (hostc_on_main())
        message(text, caption);
    else
        dispatch_sync(dispatch_get_main_queue(), ^{ message(text, caption); });
}

/* ---- audio out: an output unit pulling the platform's mixer --------------------- */
static AudioComponentInstance s_unit;
static host_audio_fn s_afn;
static void *s_auser;

static OSStatus render(void *ref, AudioUnitRenderActionFlags *flags, const AudioTimeStamp *ts,
                       UInt32 bus, UInt32 frames, AudioBufferList *io)
{
    (void)ref; (void)flags; (void)ts; (void)bus;
    if (s_afn)
        s_afn((float *)io->mBuffers[0].mData, (int)frames, s_auser);
    else
        memset(io->mBuffers[0].mData, 0, io->mBuffers[0].mDataByteSize);
    return noErr;
}

int host_audio_open(int rate, host_audio_fn fn, void *user)
{
    AudioComponentDescription desc = { kAudioUnitType_Output, kAudioUnitSubType_DefaultOutput,
                                       kAudioUnitManufacturer_Apple, 0, 0 };
    AudioStreamBasicDescription fmt;
    AURenderCallbackStruct cb = { render, NULL };
    AudioComponent comp;
    if (s_unit)
        return 1;
    comp = AudioComponentFindNext(NULL, &desc);
    if (!comp || AudioComponentInstanceNew(comp, &s_unit) != noErr)
        return 0;
    memset(&fmt, 0, sizeof fmt);
    fmt.mSampleRate = rate;
    fmt.mFormatID = kAudioFormatLinearPCM;
    fmt.mFormatFlags = kAudioFormatFlagIsFloat | kAudioFormatFlagIsPacked;
    fmt.mFramesPerPacket = 1;
    fmt.mChannelsPerFrame = 2;
    fmt.mBitsPerChannel = 32;
    fmt.mBytesPerFrame = 8;
    fmt.mBytesPerPacket = 8;
    s_afn = fn;
    s_auser = user;
    if (AudioUnitSetProperty(s_unit, kAudioUnitProperty_StreamFormat, kAudioUnitScope_Input, 0,
                             &fmt, sizeof fmt) != noErr ||
        AudioUnitSetProperty(s_unit, kAudioUnitProperty_SetRenderCallback, kAudioUnitScope_Input, 0,
                             &cb, sizeof cb) != noErr ||
        AudioUnitInitialize(s_unit) != noErr || AudioOutputUnitStart(s_unit) != noErr) {
        AudioComponentInstanceDispose(s_unit);
        s_unit = NULL;
        return 0;
    }
    return 1;
}

void host_audio_close(void)
{
    if (s_unit) {
        AudioOutputUnitStop(s_unit);
        AudioUnitUninitialize(s_unit);
        AudioComponentInstanceDispose(s_unit);
        s_unit = NULL;
    }
}
