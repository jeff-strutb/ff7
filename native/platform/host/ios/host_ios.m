/* host_ios.m: the iOS and iPadOS host: the app and its scene, a view that shows the pictures, touch, a
 * keyboard when there is one, and Core Audio out. The game controllers are host/apple's; time, threads
 * and files host/posix's; what is the same on Android host/phone's.
 *
 * UIKit keeps the process's main thread. The program (platform/main.c, ff7_program) has a thread of its
 * own, started when the scene is first in front.
 *
 * The Metal renderer draws into the view's CAMetalLayer, a pixel of it for each of the screen's. The
 * view has whatever shape the system gives the app: a phone held either way, a tablet's window of any
 * size.
 *
 * iOS takes no work for the graphics card from an app in the background, so the system is held up in
 * sceneDidEnterBackground until the thread that draws has let go of the layer.
 *
 * The game's data is in the app (data), saves and settings in the app's own Library/Application
 * Support/Final Fantasy VII (FF7_SAVE). */
#import <UIKit/UIKit.h>
#import <AVFoundation/AVFoundation.h>
#import <AudioToolbox/AudioToolbox.h>
#import <Metal/Metal.h>
#import <QuartzCore/QuartzCore.h>

#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "pads_gc.h"
#include "phone.h"

static int s_argc;
static char **s_argv;
static char s_save[1024], s_res[1024];

/* ---- a keyboard: HID usage -> Win32 virtual key ------------------------------------- */
static void kb_event(long u, int down)
{
    static const struct { uint8_t hid, vk, dik; } k[] = {
        { 0x28, 0x0D }, { 0x58, 0x0D, 0x9C }, { 0x29, 0x1B }, { 0x2A, 0x08 }, { 0x2B, 0x09 }, { 0x2C, 0x20 },
        { 0x4F, 0x27 }, { 0x50, 0x25 }, { 0x51, 0x28 }, { 0x52, 0x26 },
        { 0xE1, 0x10 }, { 0xE5, 0x10, 0x36 }, { 0xE0, 0x11 }, { 0xE4, 0x11, 0x9D }, { 0xE2, 0x12 }, { 0xE6, 0x12, 0xB8 },
        { 0x35, 0xC0 }, { 0x2D, 0xBD }, { 0x2E, 0xBB }, { 0x2F, 0xDB }, { 0x30, 0xDD }, { 0x31, 0xDC },
        { 0x33, 0xBA }, { 0x34, 0xDE }, { 0x36, 0xBC }, { 0x37, 0xBE }, { 0x38, 0xBF },
        { 0x4A, 0x24 }, { 0x4B, 0x21 }, { 0x4D, 0x23 }, { 0x4E, 0x22 }, { 0x49, 0x2D }, { 0x4C, 0x2E },
        { 0x54, 0x6F }, { 0x55, 0x6A }, { 0x56, 0x6D }, { 0x57, 0x6B }, { 0x62, 0x60 }, { 0x63, 0x6E },
    };
    size_t i;
    int vk = 0, dik = 0;
    if (u >= 0x04 && u <= 0x1D)
        vk = 'A' + (int)(u - 0x04);
    else if (u >= 0x1E && u <= 0x26)
        vk = '1' + (int)(u - 0x1E);
    else if (u == 0x27)
        vk = '0';
    else if (u >= 0x3A && u <= 0x45)
        vk = 0x70 + (int)(u - 0x3A);
    else if (u >= 0x59 && u <= 0x61)            /* the number pad's 1 to 9 */
        vk = 0x61 + (int)(u - 0x59);
    for (i = 0; !vk && i < sizeof k / sizeof k[0]; i++)
        if (k[i].hid == u) {
            vk = k[i].vk;
            dik = k[i].dik;
        }
    if (vk)
        phone_key(vk, dik, down);
}

/* ---- the view: the picture, and the fingers on it --------------------------------------- */
static CAMetalLayer *s_layer;

@interface FF7View : UIView
@end

@implementation FF7View {
    NSMutableDictionary<NSValue *, NSNumber *> *_ids;   /* finger -> its id */
}
+ (Class)layerClass { return [CAMetalLayer class]; }

- (void)measure
{
    CGFloat sc = self.window.windowScene.screen.nativeScale ?: 1;
    CGSize b = self.bounds.size;
    UIEdgeInsets s = self.safeAreaInsets;
    int inset[4] = { (int)(s.left * sc), (int)(s.top * sc), (int)(s.right * sc), (int)(s.bottom * sc) };
    self.contentScaleFactor = sc;
    phone_measure((float)sc, inset);
    /* (the renderer makes the layer's drawables that size, between two pictures) */
    hostc_size((int)floor(b.width * sc + 0.5), (int)floor(b.height * sc + 0.5));
}
- (void)layoutSubviews
{
    [super layoutSubviews];
    [self measure];
}
- (void)safeAreaInsetsDidChange
{
    [super safeAreaInsetsDidChange];
    [self measure];
}

- (int)idOf:(UITouch *)t
{
    NSValue *key = [NSValue valueWithNonretainedObject:t];
    NSNumber *had = _ids[key];
    int i = 0;
    if (!_ids)
        _ids = [NSMutableDictionary new];
    if (had)
        return had.intValue;
    while ([_ids.allValues containsObject:@(i)])
        i++;
    _ids[key] = @(i);
    return i;
}
- (void)send:(NSSet<UITouch *> *)touches phase:(int)phase
{
    CGFloat sc = self.contentScaleFactor;
    for (UITouch *t in touches) {
        CGPoint p = [t locationInView:self];
        hostc_touch([self idOf:t], phase, (float)(p.x * sc), (float)(p.y * sc));
        if (phase == HOST_TOUCH_UP)
            [_ids removeObjectForKey:[NSValue valueWithNonretainedObject:t]];
    }
}
- (void)touchesBegan:(NSSet<UITouch *> *)t withEvent:(UIEvent *)ev { (void)ev; [self send:t phase:HOST_TOUCH_DOWN]; }
- (void)touchesMoved:(NSSet<UITouch *> *)t withEvent:(UIEvent *)ev { (void)ev; [self send:t phase:HOST_TOUCH_MOVE]; }
- (void)touchesEnded:(NSSet<UITouch *> *)t withEvent:(UIEvent *)ev { (void)ev; [self send:t phase:HOST_TOUCH_UP]; }
- (void)touchesCancelled:(NSSet<UITouch *> *)t withEvent:(UIEvent *)ev { (void)ev; [self send:t phase:HOST_TOUCH_UP]; }
@end

static FF7View *s_view;

/* ---- the system's keyboard ------------------------------------------------------------------ */
/* A view nobody sees that takes text: while it is the first responder the keyboard is up */
@interface FF7TextView : UIView <UIKeyInput>
@property (nonatomic) UITextAutocapitalizationType autocapitalizationType;
@property (nonatomic) UITextAutocorrectionType autocorrectionType;
@property (nonatomic) UITextSpellCheckingType spellCheckingType;
@property (nonatomic) UITextSmartQuotesType smartQuotesType;
@property (nonatomic) UITextSmartDashesType smartDashesType;
@property (nonatomic) UIKeyboardType keyboardType;
@property (nonatomic) UIKeyboardAppearance keyboardAppearance;
@property (nonatomic) UIReturnKeyType returnKeyType;
@end

static FF7TextView *s_text;
static int s_text_on;                   /* (the main thread's) */

@implementation FF7TextView
- (BOOL)canBecomeFirstResponder { return YES; }
- (BOOL)hasText { return YES; }
- (void)insertText:(NSString *)text
{
    NSUInteger i;
    for (i = 0; i < text.length; i++) {
        unichar c = [text characterAtIndex:i];
        if (c == '\n' || c == '\r')
            hostc_text('\r');
        else if (c >= ' ' && c != 127 && !CFStringIsSurrogateHighCharacter(c) && !CFStringIsSurrogateLowCharacter(c))
            hostc_text(c);
    }
}
- (void)deleteBackward { hostc_text('\b'); }
- (BOOL)resignFirstResponder
{
    BOOL r = [super resignFirstResponder];
    if (r && s_text_on) {               /* the player has put it away */
        s_text_on = 0;
        hostc_text(0);
        dispatch_async(dispatch_get_main_queue(), ^{
            if (!s_text_on)
                [s_view.window.rootViewController becomeFirstResponder];
        });
    }
    return r;
}
@end

void host_text(int on)
{
    dispatch_async(dispatch_get_main_queue(), ^{
        if (on && !s_text) {
            s_text = [[FF7TextView alloc] initWithFrame:CGRectMake(0, 0, 1, 1)];
            s_text.userInteractionEnabled = NO;
            s_text.autocapitalizationType = UITextAutocapitalizationTypeWords;
            s_text.autocorrectionType = UITextAutocorrectionTypeNo;
            s_text.spellCheckingType = UITextSpellCheckingTypeNo;
            s_text.smartQuotesType = UITextSmartQuotesTypeNo;
            s_text.smartDashesType = UITextSmartDashesTypeNo;
            s_text.keyboardType = UIKeyboardTypeASCIICapable;
            s_text.keyboardAppearance = UIKeyboardAppearanceDark;
            s_text.returnKeyType = UIReturnKeyDone;
            [s_view addSubview:s_text];
        }
        if (on) {
            s_text_on = [s_text becomeFirstResponder];
        } else if (s_text_on) {
            s_text_on = 0;
            [s_text resignFirstResponder];
            [s_view.window.rootViewController becomeFirstResponder];
        }
    });
}

@interface FF7ViewController : UIViewController
@end

@implementation FF7ViewController {
    CADisplayLink *_link;
}
- (void)loadView
{
    CGColorSpaceRef srgb = CGColorSpaceCreateWithName(kCGColorSpaceSRGB);
    s_view = [[FF7View alloc] initWithFrame:CGRectZero];
    s_view.backgroundColor = [UIColor blackColor];
    s_view.multipleTouchEnabled = YES;
    s_layer = (CAMetalLayer *)s_view.layer;
    s_layer.pixelFormat = MTLPixelFormatBGRA8Unorm;
    s_layer.framebufferOnly = YES;
    s_layer.opaque = YES;
    s_layer.colorspace = srgb;          /* the game's colours, on a wide-gamut display too */
    CGColorSpaceRelease(srgb);
    self.view = s_view;
}
- (BOOL)prefersStatusBarHidden { return YES; }
- (BOOL)prefersHomeIndicatorAutoHidden { return YES; }
/* a finger at an edge is the game's first: the system's gesture takes a second one */
- (UIRectEdge)preferredScreenEdgesDeferringSystemGestures { return UIRectEdgeAll; }
- (UIInterfaceOrientationMask)supportedInterfaceOrientations { return UIInterfaceOrientationMaskAll; }
- (BOOL)canBecomeFirstResponder { return YES; }

/* The pictures are the game thread's. The link only asks the system for the display's full rate, which
 * it else keeps down where the rate can change (120 Hz). With the battery being saved there are 60 */
- (void)tick:(CADisplayLink *)link { (void)link; }
- (void)rate:(NSNotification *)n
{
    float hz = (float)s_view.window.windowScene.screen.maximumFramesPerSecond;
    (void)n;
    if (hz < 30)
        hz = 60;
    if (hz > 60 && [NSProcessInfo processInfo].lowPowerModeEnabled)
        hz = 60;
    if (hz > 60)
        _link.preferredFrameRateRange = CAFrameRateRangeMake(60, hz, hz);
    else
        _link.preferredFrameRateRange = CAFrameRateRangeDefault;
    hostc_refresh(hz);
}
- (void)rateSoon:(NSNotification *)n
{
    dispatch_async(dispatch_get_main_queue(), ^{ [self rate:n]; });      /* (it comes on any thread) */
}
- (void)viewDidAppear:(BOOL)animated
{
    [super viewDidAppear:animated];
    [self becomeFirstResponder];
    if (!_link) {
        _link = [CADisplayLink displayLinkWithTarget:self selector:@selector(tick:)];
        [_link addToRunLoop:[NSRunLoop mainRunLoop] forMode:NSRunLoopCommonModes];
        [[NSNotificationCenter defaultCenter] addObserver:self selector:@selector(rateSoon:)
                                                     name:NSProcessInfoPowerStateDidChangeNotification object:nil];
    }
    [self rate:nil];
}

- (int)keys:(NSSet<UIPress *> *)presses down:(int)down
{
    int any = 0;
    if (down && s_text_on)              /* they are text now */
        return 0;
    for (UIPress *p in presses)
        if (p.key) {
            NSString *c = p.key.characters;
            kb_event((long)p.key.keyCode, down);
            any = 1;
            if (down && c.length == 1) {
                unichar ch = [c characterAtIndex:0];
                if (ch < 0x7F && (ch >= 0x20 || ch == 0x0D || ch == 0x08))
                    hostc_char(ch);
            }
            if (down && p.key.keyCode == UIKeyboardHIDUsageKeyboardEscape)
                hostc_char(0x1B);
        }
    return any;
}
- (void)pressesBegan:(NSSet<UIPress *> *)presses withEvent:(UIPressesEvent *)ev
{
    if (![self keys:presses down:1])
        [super pressesBegan:presses withEvent:ev];
}
- (void)pressesEnded:(NSSet<UIPress *> *)presses withEvent:(UIPressesEvent *)ev
{
    if (![self keys:presses down:0])
        [super pressesEnded:presses withEvent:ev];
}
- (void)pressesCancelled:(NSSet<UIPress *> *)presses withEvent:(UIPressesEvent *)ev
{
    if (![self keys:presses down:0])
        [super pressesCancelled:presses withEvent:ev];
}
@end

/* ---- the app and its scene ----------------------------------------------------------- */
static void audio_again(void);
static void audio_rest(void);

static void *program(void *arg)
{
    int code;
    (void)arg;
    code = ff7_program(s_argc, s_argv);
    exit(code);                         /* there is no game any more, and nothing to be seen */
}

@interface FF7SceneDelegate : UIResponder <UIWindowSceneDelegate>
@property (strong, nonatomic) UIWindow *window;
@end

@implementation FF7SceneDelegate
- (void)scene:(UIScene *)scene willConnectToSession:(UISceneSession *)session options:(UISceneConnectionOptions *)opt
{
    (void)session;
    (void)opt;
    self.window = [[UIWindow alloc] initWithWindowScene:(UIWindowScene *)scene];
    self.window.backgroundColor = [UIColor blackColor];
    self.window.rootViewController = [FF7ViewController new];
    [self.window makeKeyAndVisible];
}
- (void)sceneWillEnterForeground:(UIScene *)scene
{
    (void)scene;
    phone_window_come((__bridge void *)s_layer);
}
- (void)sceneDidBecomeActive:(UIScene *)scene
{
    static int started;
    (void)scene;
    [UIApplication sharedApplication].idleTimerDisabled = YES;  /* (a controller is no touch: the screen stays on) */
    phone_front(1);
    audio_again();
    if (!started) {
        pthread_attr_t a;
        pthread_t t;
        started = 1;
        [self.window layoutIfNeeded];
        [s_view measure];
        pthread_attr_init(&a);
        pthread_attr_setstacksize(&a, 8u << 20);
        pthread_attr_setdetachstate(&a, PTHREAD_CREATE_DETACHED);
        pthread_create(&t, &a, program, NULL);
        pthread_attr_destroy(&a);
    }
}
- (void)sceneWillResignActive:(UIScene *)scene
{
    (void)scene;
    phone_front(0);
    audio_rest();
}
- (void)sceneDidEnterBackground:(UIScene *)scene
{
    (void)scene;
    /* the game draws again many times a second, or is loading: one that does not is not waited for long */
    if (!phone_window_go(1000))
        fprintf(stderr, "host: the renderer has not let go of the window\n");
}
@end

@interface FF7AppDelegate : UIResponder <UIApplicationDelegate>
@end

@implementation FF7AppDelegate
- (UISceneConfiguration *)application:(UIApplication *)app
    configurationForConnectingSceneSession:(UISceneSession *)session
                                   options:(UISceneConnectionOptions *)opt
{
    UISceneConfiguration *c = [[UISceneConfiguration alloc] initWithName:@"Default" sessionRole:session.role];
    (void)app;
    (void)opt;
    c.delegateClass = [FF7SceneDelegate class];
    return c;
}
@end

int main(int argc, char **argv)
{
    s_argc = argc;
    s_argv = argv;
    hostc_init();
    phone_init();
    @autoreleasepool {
        return UIApplicationMain(argc, argv, nil, NSStringFromClass([FF7AppDelegate class]));
    }
}

/* ---- the process -------------------------------------------------------------------------- */
void host_init(int argc, char **argv)
{
    (void)argc;
    (void)argv;
    pads_open();
    @autoreleasepool {
        NSString *r = [[NSBundle mainBundle] resourcePath];
        const char *e = getenv("FF7_RESDIR"), *beside[1];
        snprintf(s_res, sizeof s_res, "%s", e ? e : r ? [r fileSystemRepresentation] : ".");
        beside[0] = s_res;
        hostc_find_data(beside, 1);

        e = getenv("FF7_SAVE");
        if (e && e[0]) {
            snprintf(s_save, sizeof s_save, "%s", e);
        } else {
            NSString *base = [NSSearchPathForDirectoriesInDomains(NSApplicationSupportDirectory,
                                                                 NSUserDomainMask, YES) firstObject];
            snprintf(s_save, sizeof s_save, "%s/" HOST_APP_NAME, base ? [base fileSystemRepresentation] : ".");
        }
        /* (a new app has no Application Support yet) */
        [[NSFileManager defaultManager] createDirectoryAtPath:[NSString stringWithUTF8String:s_save]
                                  withIntermediateDirectories:YES attributes:nil error:NULL];
    }
}

void host_shutdown(void)
{
    host_audio_close();
    pads_close();
}

int host_can_quit(void) { return 0; }
const char *host_save_dir(void) { return s_save; }
const char *host_resource_dir(void) { return s_res; }

void host_window_pixels(int *w, int *h) { hostc_get_size(w, h); }

void host_message_box(const char *text, const char *caption)
{
    @autoreleasepool {
        NSString *t = [NSString stringWithUTF8String:text ? text : ""] ?: @"";
        NSString *c = [NSString stringWithUTF8String:caption ? caption : HOST_APP_NAME] ?: @HOST_APP_NAME;
        dispatch_semaphore_t done = dispatch_semaphore_create(0);
        fprintf(stderr, "%s: %s\n", c.UTF8String, t.UTF8String);
        if ([NSThread isMainThread])
            return;
        dispatch_async(dispatch_get_main_queue(), ^{
            UIAlertController *a = [UIAlertController alertControllerWithTitle:c message:t
                                                                preferredStyle:UIAlertControllerStyleAlert];
            [a addAction:[UIAlertAction actionWithTitle:@"OK" style:UIAlertActionStyleDefault
                                                handler:^(UIAlertAction *x) { (void)x; dispatch_semaphore_signal(done); }]];
            if (s_view.window.rootViewController)
                [s_view.window.rootViewController presentViewController:a animated:YES completion:nil];
            else
                dispatch_semaphore_signal(done);
        });
        dispatch_semaphore_wait(done, DISPATCH_TIME_FOREVER);
    }
}

/* ---- sound out: an output unit pulling the platform's mixer ----------------------------------- */
static AudioComponentInstance s_unit;
static host_audio_fn s_afn;             /* NULL: no sound is wanted */
static void *s_auser;
static int s_arate;
static NSObject *s_alock;               /* the game's thread opens, the main thread starts again */

static OSStatus render(void *ref, AudioUnitRenderActionFlags *flags, const AudioTimeStamp *ts,
                       UInt32 bus, UInt32 frames, AudioBufferList *io)
{
    (void)ref; (void)flags; (void)ts; (void)bus;
    s_afn((float *)io->mBuffers[0].mData, (int)frames, s_auser);
    phone_sound((float *)io->mBuffers[0].mData, (int)frames);
    return noErr;
}

static int audio_ok(OSStatus r, const char *what)
{
    if (r != noErr)
        fprintf(stderr, "host: audio: %s: %d\n", what, (int)r);
    return r == noErr;
}

static void audio_drop(void)
{
    if (s_unit) {
        AudioOutputUnitStop(s_unit);
        AudioUnitUninitialize(s_unit);
        AudioComponentInstanceDispose(s_unit);
        s_unit = NULL;
    }
}

/* The session: a game is heard with the phone's silent switch on too, as a film is (the volume buttons are
 * what turns it down), and the player's own music goes on beside it */
static void audio_session(void)
{
    AVAudioSession *as = [AVAudioSession sharedInstance];
    NSError *e = nil;
    if (![as setCategory:AVAudioSessionCategoryPlayback mode:AVAudioSessionModeDefault
                 options:AVAudioSessionCategoryOptionMixWithOthers error:&e])
        fprintf(stderr, "host: audio: category: %s\n", e.localizedDescription.UTF8String);
    [as setPreferredSampleRate:s_arate error:NULL];
    [as setPreferredIOBufferDuration:512.0 / s_arate error:NULL];
    if (![as setActive:YES error:&e])
        fprintf(stderr, "host: audio: session: %s\n", e.localizedDescription.UTF8String);
}

static int audio_make(void)
{
    AudioComponentDescription desc = { kAudioUnitType_Output, kAudioUnitSubType_RemoteIO,
                                       kAudioUnitManufacturer_Apple, 0, 0 };
    AudioStreamBasicDescription fmt;
    AURenderCallbackStruct cb = { render, NULL };
    AudioComponent comp = AudioComponentFindNext(NULL, &desc);
    if (!comp || !audio_ok(AudioComponentInstanceNew(comp, &s_unit), "unit"))
        return 0;
    memset(&fmt, 0, sizeof fmt);
    fmt.mSampleRate = s_arate;
    fmt.mFormatID = kAudioFormatLinearPCM;
    fmt.mFormatFlags = kAudioFormatFlagIsFloat | kAudioFormatFlagIsPacked;
    fmt.mFramesPerPacket = 1;
    fmt.mChannelsPerFrame = 2;
    fmt.mBitsPerChannel = 32;
    fmt.mBytesPerFrame = 8;
    fmt.mBytesPerPacket = 8;
    if (audio_ok(AudioUnitSetProperty(s_unit, kAudioUnitProperty_StreamFormat, kAudioUnitScope_Input, 0, &fmt, sizeof fmt), "format") &&
        audio_ok(AudioUnitSetProperty(s_unit, kAudioUnitProperty_SetRenderCallback, kAudioUnitScope_Input, 0, &cb, sizeof cb), "callback") &&
        audio_ok(AudioUnitInitialize(s_unit), "initialize"))
        return 1;
    audio_drop();
    return 0;
}

/* Starts the sound, or starts it again: when it opens, when the app is in front again, when an interruption has
 * ended. What could not be had one time is asked for again the next */
static void audio_again(void)
{
    if (!s_alock || !phone_in_front())
        return;
    @autoreleasepool {
        @synchronized (s_alock) {
            if (s_afn) {
                audio_session();
                if (s_unit || audio_make())
                    audio_ok(AudioOutputUnitStart(s_unit), "start");
            }
        }
    }
}

/* the app is not in front: the game stands still, and its music with it */
static void audio_rest(void)
{
    if (!s_alock)
        return;
    @synchronized (s_alock) {
        if (s_unit)
            AudioOutputUnitStop(s_unit);
    }
}

int host_audio_open(int rate, host_audio_fn fn, void *user)
{
    static int told;
    NSNotificationCenter *nc = [NSNotificationCenter defaultCenter];
    if (s_alock && s_afn)
        return 1;
    s_afn = fn;
    s_auser = user;
    s_arate = rate;
    if (!s_alock)
        s_alock = [NSObject new];
    audio_again();
    if (told++)
        return 1;
    /* a call or an alarm stops the unit, and when it ends the app may have been in front all along */
    [nc addObserverForName:AVAudioSessionInterruptionNotification object:nil queue:[NSOperationQueue mainQueue]
                usingBlock:^(NSNotification *n) {
                    if ([n.userInfo[AVAudioSessionInterruptionTypeKey] unsignedIntegerValue] == AVAudioSessionInterruptionTypeEnded)
                        audio_again();
                }];
    /* the system's sound server was started anew: nothing made before is any good */
    [nc addObserverForName:AVAudioSessionMediaServicesWereResetNotification object:nil queue:[NSOperationQueue mainQueue]
                usingBlock:^(NSNotification *n) {
                    (void)n;
                    @synchronized (s_alock) {
                        audio_drop();
                    }
                    audio_again();
                }];
    return 1;                           /* (what fails now may work when the app is next in front) */
}

void host_audio_close(void)
{
    if (!s_alock)
        return;
    @synchronized (s_alock) {
        audio_drop();
        s_afn = NULL;
    }
}
