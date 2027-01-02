/* setup_macos.m: the first launch's window on the Mac (AppKit); the work is setup.c.
 *
 *   1 the images of the player's discs: the PC release's, the three of the PlayStation release and, for those who have it,
 *     a Japanese one; each is checked by MD5
 *   2 the data made of them, with progress
 *   3 ready: the files can be put away; Play
 *
 * After an update, or in a new folder, there is only 2, and the game starts by itself. The game's own window comes after
 * this one, in the same run of the program: as the game's host does, this takes Cocoa's events itself and never runs
 * [NSApp run]. FF7_SNAPSHOT=DIR shows no window, but writes each page to DIR as a PNG and goes on by itself. */
#import <Cocoa/Cocoa.h>
#include <mach-o/dyld.h>
#include "files.h"
#include "setup.h"

#define WIDTH 620
#define PAGE_WIDTH (WIDTH - 56)

/* ---- the folders ---- */
bool setup_host_system(char *out, size_t bytes)
{
    const char *test = getenv("FF7_HOMEDIR");            /* (a test's own) */
    @autoreleasepool {
        NSString *base = test ? [@(test) stringByAppendingPathComponent:@"Library/Application Support"]
                              : NSSearchPathForDirectoriesInDomains(NSApplicationSupportDirectory, NSUserDomainMask, YES).firstObject;
        if (!base)
            return false;
        snprintf(out, bytes, "%s", [base stringByAppendingPathComponent:@SETUP_ID].fileSystemRepresentation);
    }
    return true;
}

/* beside the app, or beside the program where that is in none */
bool setup_host_beside(char *out, size_t bytes)
{
    char path[SU_PATH], real[PATH_MAX];
    uint32_t n = sizeof path;
    if (_NSGetExecutablePath(path, &n) != 0 || !realpath(path, real))
        return false;
    @autoreleasepool {
        NSString *folder = [@(real) stringByDeletingLastPathComponent];
        if ([folder hasSuffix:@".app/Contents/MacOS"])
            folder = folder.stringByDeletingLastPathComponent.stringByDeletingLastPathComponent.stringByDeletingLastPathComponent;
        snprintf(out, bytes, "%s", [folder stringByAppendingPathComponent:@SETUP_GAME " Data"].fileSystemRepresentation);
    }
    return true;
}

void setup_host_playing(void) {}

/* ---- the pages' parts ---- */
static volatile int g_cancel;
static NSString *g_snapshots;

static NSTextField *label(NSString *s, CGFloat size, BOOL bold)
{
    NSTextField *t = [NSTextField wrappingLabelWithString:s];
    t.font = bold ? [NSFont boldSystemFontOfSize:size] : [NSFont systemFontOfSize:size];
    t.selectable = YES;
    t.preferredMaxLayoutWidth = PAGE_WIDTH;
    return t;
}

static NSTextField *note(NSString *s)
{
    NSTextField *t = label(s, 12, NO);
    t.textColor = NSColor.secondaryLabelColor;
    return t;
}

static NSTextField *mono(NSString *s)
{
    NSTextField *t = label(s, 11, NO);
    t.font = [NSFont monospacedSystemFontOfSize:11 weight:NSFontWeightRegular];
    t.textColor = NSColor.secondaryLabelColor;
    return t;
}

static NSStackView *stack(NSUserInterfaceLayoutOrientation way, NSArray<NSView *> *views, CGFloat spacing)
{
    NSStackView *s = [NSStackView stackViewWithViews:views];
    s.orientation = way;
    if (way == NSUserInterfaceLayoutOrientationVertical)
        s.alignment = NSLayoutAttributeLeading;
    s.spacing = spacing;
    return s;
}
#define COLUMN NSUserInterfaceLayoutOrientationVertical
#define ROW NSUserInterfaceLayoutOrientationHorizontal

@interface Setup : NSObject <NSApplicationDelegate, NSWindowDelegate>
@property (strong) NSWindow *window;
@property (strong) NSButton *go;
@property (strong) NSProgressIndicator *bar;
@property (strong) NSTextField *status;
@property int todo, result;                     /* result: -1 while it is open */
@property BOOL working, leaving, anyway;         /* anyway: data that is not as expected will do */
@end

typedef struct Reading { void *setup, *path; int file, percent; } Reading;

@implementation Setup {
    NSString *_file[SETUP_FILES];               /* nil: not chosen */
    double _read[SETUP_FILES];                  /* how much of it has been read */
    NSTextField *_line[SETUP_FILES];
    SetupChoice _choice;
}

/* Quit, or the window closed: a setup under way is stopped first, and clears up after itself */
- (void)leave
{
    if (self.working) {
        self.leaving = YES;
        [self stop:nil];
    } else {
        self.result = 0;
    }
}
- (NSApplicationTerminateReply)applicationShouldTerminate:(NSApplication *)app { [self leave]; return NSTerminateCancel; }
- (BOOL)windowShouldClose:(NSWindow *)w { [self leave]; return NO; }

- (NSButton *)button:(NSString *)t action:(SEL)a { return [NSButton buttonWithTitle:t target:self action:a]; }

/* the page: its content, and the buttons' row at the bottom right, the default one last */
- (void)page:(NSArray<NSView *> *)rows buttons:(NSArray<NSButton *> *)buttons
{
    NSView *root = [NSView new], *content = stack(COLUMN, rows, 14), *bb = stack(ROW, buttons, 8);
    content.translatesAutoresizingMaskIntoConstraints = NO;
    bb.translatesAutoresizingMaskIntoConstraints = NO;
    [root addSubview:content];
    [root addSubview:bb];
    [NSLayoutConstraint activateConstraints:@[
        [content.topAnchor constraintEqualToAnchor:root.topAnchor constant:24],
        [content.leadingAnchor constraintEqualToAnchor:root.leadingAnchor constant:28],
        [content.trailingAnchor constraintEqualToAnchor:root.trailingAnchor constant:-28],
        [bb.trailingAnchor constraintEqualToAnchor:root.trailingAnchor constant:-20],
        [bb.bottomAnchor constraintEqualToAnchor:root.bottomAnchor constant:-20],
        [content.bottomAnchor constraintLessThanOrEqualToAnchor:bb.topAnchor constant:-16],
    ]];
    if (!self.working)
        buttons.lastObject.keyEquivalent = @"\r";
    self.window.contentView = root;
    [self snapshot:self.working ? nil : buttons.lastObject];
}

/* FF7_SNAPSHOT: the page to a file, then on as its default button goes */
- (void)snapshot:(NSButton *)next
{
    static int n;
    if (!g_snapshots)
        return;
    dispatch_after(dispatch_time(DISPATCH_TIME_NOW, 300 * NSEC_PER_MSEC), dispatch_get_main_queue(), ^{
        NSView *v = self.window.contentView;
        NSRect r = v.bounds;
        for (int f = 0; f < SETUP_FILES; f++)
            if (self->_choice.checking[f]) {    /* (a file's line is to come) */
                [self snapshot:next];
                return;
            }
        NSBitmapImageRep *rep = [v bitmapImageRepForCachingDisplayInRect:r];
        [v.effectiveAppearance performAsCurrentDrawingAppearance:^{
            NSGraphicsContext *g = [NSGraphicsContext graphicsContextWithBitmapImageRep:rep];
            [NSGraphicsContext saveGraphicsState];
            NSGraphicsContext.currentContext = g;
            [NSColor.windowBackgroundColor setFill];
            NSRectFill(r);
            [v displayRectIgnoringOpacity:r inContext:g];
            [NSGraphicsContext restoreGraphicsState];
        }];
        [[rep representationUsingType:NSBitmapImageFileTypePNG properties:@{}]
            writeToFile:[g_snapshots stringByAppendingPathComponent:[NSString stringWithFormat:@"page%02d.png", ++n]] atomically:YES];
        if (next == self.go && next.enabled)
            [next performClick:nil];
        else if (next)
            self.result = next.action == @selector(play:);
    });
}

/* ---- 1: the files ---- */
- (void)ask
{
    NSMutableArray<NSView *> *rows = [NSMutableArray arrayWithArray:@[ label(@(setup_ask_title()), 20, YES), label(@(setup_ask_text()), 13, NO) ]];
    BOOL adding = setup_asked_for();
    self.go = [self button:adding ? @"Add" : @"Set Up" action:@selector(setUp:)];
    for (int f = 0; f < SETUP_FILES; f++) {
        NSButton *choose = [self button:@"Choose..." action:@selector(choose:)];
        choose.tag = f;
        choose.hidden = setup_has(f);
        _line[f] = mono(@"");
        [rows addObject:stack(COLUMN, @[ stack(ROW, @[ label(@(setup_file_title(f)), 13, YES), choose ], 8), note(@(setup_file_adds(f))),
                                         _line[f] ], 3)];
    }
    [self show];
    for (int f = 0; f < SETUP_FILES; f++)       /* (named on the command line) */
        if (_file[f] && !_choice.checking[f] && !_choice.check[f].md5[0])
            [self check:_file[f] as:f];
    [self page:rows buttons:@[ [self button:adding ? @"Not Now" : @"Quit" action:adding ? @selector(notNow:) : @selector(quit:)], self.go ]];
}

- (void)give:(NSString *)path { int f = setup_file_of(path.fileSystemRepresentation); if (f >= 0) _file[f] = path; }

/* each file's line, from its check; one that adds to the game and does not match is left out */
- (void)show
{
    self.go.enabled = setup_can_go(&_choice);
    for (int f = 0; f < SETUP_FILES; f++) {
        char t[1024];
        NSColor *c = NSColor.secondaryLabelColor;
        NSString *said;
        if (_choice.checking[f]) {
            said = [NSString stringWithFormat:@"%@: checking, %d%%", _file[f].lastPathComponent, (int)(_read[f] * 100)];
        } else if (_choice.chosen[f]) {
            setup_check_text(f, _file[f].lastPathComponent.UTF8String, &_choice.check[f], t, sizeof t);
            said = @(t);
            c = _choice.check[f].ok ? NSColor.systemGreenColor : NSColor.systemRedColor;
        } else if (setup_has(f)) {
            said = @SETUP_HERE_TEXT;
            c = NSColor.systemGreenColor;
        } else {
            said = [NSString stringWithFormat:@"Expected MD5 %s", setup_file_md5(f)];
        }
        _line[f].stringValue = said;
        _line[f].textColor = c;
    }
}

static void read_cb(void *ctx, double done)
{
    Reading *r = ctx;
    if ((int)(done * 100) == r->percent)
        return;
    r->percent = (int)(done * 100);
    Setup *s = (__bridge Setup *)r->setup;
    NSString *path = (__bridge NSString *)r->path;
    int f = r->file;
    dispatch_async(dispatch_get_main_queue(), ^{
        if (s->_choice.checking[f] && [path isEqualToString:s->_file[f]]) {
            s->_read[f] = done;
            [s show];
        }
    });
}

- (void)check:(NSString *)path as:(int)f
{
    _file[f] = path;
    _choice.chosen[f] = false;
    _choice.checking[f] = true;
    _read[f] = 0;
    [self show];
    dispatch_async(dispatch_get_global_queue(QOS_CLASS_USER_INITIATED, 0), ^{
        SetupCheck c;
        Reading r = { (__bridge void *)self, (__bridge void *)path, f, 0 };
        setup_check(path.fileSystemRepresentation, f, &c, read_cb, &r, NULL);
        dispatch_async(dispatch_get_main_queue(), ^{
            if ([path isEqualToString:self->_file[f]]) {    /* (else another was chosen since) */
                self->_choice.check[f] = c;
                self->_choice.chosen[f] = true;
                self->_choice.checking[f] = false;
            }
            [self show];
        });
    });
}

/* a file goes to its own place, wherever it was chosen; one that is none of them to where it was chosen */
- (void)choose:(NSButton *)b
{
    NSOpenPanel *p = [NSOpenPanel openPanel];
    int f = (int)b.tag;
    p.canChooseFiles = YES;
    p.canChooseDirectories = NO;
    p.allowsMultipleSelection = YES;                        /* (all of them at once, if they lie together) */
    p.message = [NSString stringWithFormat:@"Choose %s", setup_file_title(f)];
    [p beginSheetModalForWindow:self.window completionHandler:^(NSModalResponse r) {
        if (r == NSModalResponseOK)
            for (NSURL *u in p.URLs) {
                int own = setup_file_of(u.path.fileSystemRepresentation);
                [self check:u.path as:own < 0 ? f : own];
            }
    }];
}

/* ---- 2: the data ---- */
static void progress(void *ctx, double f, const char *s)
{
    Setup *me = (__bridge Setup *)ctx;
    NSString *said = s ? @(s) : nil;
    dispatch_async(dispatch_get_main_queue(), ^{
        me.bar.doubleValue = f;
        if (said && !g_cancel)
            me.status.stringValue = said;
    });
}

static void work_main(void *arg)
{
    Setup *me = (__bridge_transfer Setup *)arg;
    @autoreleasepool {
        char err[1024] = "", *file[SETUP_FILES] = { NULL };
        for (int f = 0; f < SETUP_FILES; f++)
            if (me->_file[f] && setup_takes(&me->_choice, f))
                file[f] = strdup(me->_file[f].fileSystemRepresentation);
        bool ok = setup_work(me.todo == SETUP_ASK ? (const char *const *)file : NULL, me.anyway, progress, (__bridge void *)me, &g_cancel, err, sizeof err);
        for (int f = 0; f < SETUP_FILES; f++)
            free(file[f]);
        NSString *said = @(err);
        dispatch_async(dispatch_get_main_queue(), ^{ [me done:ok error:said]; });
    }
}

- (void)setUp:(id)s { [self go:0]; }

/* the questions about files that do not match, from the n-th on, then the work */
- (void)go:(int)n
{
    SetupDoubt d;
    while (n < SETUP_DOUBTS && !setup_doubt(&_choice, n, &d))
        n++;
    if (n == SETUP_DOUBTS) {
        self.todo = SETUP_ASK;
        self.anyway = setup_any_anyway(&_choice);
        [self work];
        return;
    }
    if (g_snapshots || setup_told_anyway()) {
        if (setup_answer(&_choice, n, setup_told_anyway()))
            [self go:n + 1];
        else if (g_snapshots)
            self.result = 0;
        return;
    }
    NSAlert *a = [NSAlert new];
    a.alertStyle = NSAlertStyleWarning;
    a.messageText = @(d.title);
    a.informativeText = @(d.text);
    [a addButtonWithTitle:@(d.no)];
    [a addButtonWithTitle:@(d.yes)];
    [a beginSheetModalForWindow:self.window completionHandler:^(NSModalResponse r) {
        if (setup_answer(&self->_choice, n, r == NSAlertSecondButtonReturn))
            [self go:n + 1];
    }];
}

- (void)goAnyway:(id)s { self.anyway = YES; [self work]; }

- (void)work
{
    self.bar = [NSProgressIndicator new];
    self.bar.indeterminate = NO;
    self.bar.minValue = 0;
    self.bar.maxValue = 1;
    [self.bar.widthAnchor constraintEqualToConstant:PAGE_WIDTH].active = YES;
    self.status = label(@"Starting", 13, NO);
    g_cancel = 0;
    self.working = YES;
    [self page:@[ label(self.todo == SETUP_ASK ? @SETUP_WORK_TITLE : @SETUP_AGAIN_TITLE, 20, YES), self.bar, self.status ]
       buttons:self.todo == SETUP_ASK ? @[ [self button:@"Cancel" action:@selector(stop:)] ] : @[]];
    void *me = (__bridge_retained void *)self;
    if (!setup_thread(work_main, me, false)) {
        (void)(__bridge_transfer Setup *)me;
        [self done:false error:@"The system started no thread for it."];
    }
}

- (void)stop:(NSButton *)b
{
    g_cancel = 1;
    b.enabled = NO;
    self.status.stringValue = @"Stopping...";
}

/* ---- 3: the result ---- */
- (void)done:(bool)ok error:(NSString *)err
{
    self.working = NO;
    if (self.leaving) {
        self.result = 0;
    } else if (ok && self.todo != SETUP_ASK) {
        self.result = 1;
    } else if (ok) {
        char saves[SU_PATH + 512];
        NSMutableArray<NSView *> *rows = [NSMutableArray arrayWithArray:@[ label(@SETUP_DONE_TITLE, 20, YES), label(@SETUP_DONE_TEXT, 13, YES) ]];
        setup_saves_text(saves, sizeof saves);
        [rows addObject:label(@(saves), 13, NO)];
        [rows addObject:label(@SETUP_KEYS_TEXT " Control-Command-F switches to full screen and back.", 13, NO)];
        if (setup_more_text()[0])
            [rows addObject:label(@(setup_more_text()), 13, NO)];
        [self page:rows buttons:@[ [self button:@"Quit" action:@selector(quit:)], [self button:@"Play" action:@selector(play:)] ]];
    } else if (g_cancel) {
        [self ask];
    } else {
        [self failed:@SETUP_FAIL_TITLE text:err back:self.todo == SETUP_ASK ? @"Back" : @"Choose Files"];
    }
}

- (void)failed:(NSString *)title text:(NSString *)text back:(NSString *)back
{
    NSTextField *t = label(text, 13, NO);
    NSButton *quit = [self button:@"Quit" action:@selector(quit:)];
    t.textColor = NSColor.systemRedColor;
    [self page:@[ label(title, 20, YES), t ] buttons:!back ? @[ quit ]
        : setup_differs() ? @[ quit, [self button:@SETUP_ANYWAY action:@selector(goAnyway:)], [self button:back action:@selector(back:)] ]
        : @[ quit, [self button:back action:@selector(back:)] ]];
}

- (void)back:(id)s { self.todo = SETUP_ASK; [self ask]; }
- (void)play:(id)s { self.result = 1; }
- (void)notNow:(id)s { setup_want_no_files(); self.result = 1; }
- (void)quit:(id)s { [self leave]; }
@end

bool setup_host_screens(int todo)
{
    int result;
    @autoreleasepool {
        Setup *me = [Setup new];
        NSMenu *bar = [NSMenu new], *app = [NSMenu new];
        NSMenuItem *item = [NSMenuItem new];
        NSArray<NSString *> *a = NSProcessInfo.processInfo.arguments;
        g_snapshots = NSProcessInfo.processInfo.environment[@"FF7_SNAPSHOT"];
        [NSApplication sharedApplication];
        [NSApp setActivationPolicy:g_snapshots ? NSApplicationActivationPolicyProhibited : NSApplicationActivationPolicyRegular];
        NSApp.delegate = me;
        [app addItemWithTitle:@"Quit " SETUP_GAME action:@selector(terminate:) keyEquivalent:@"q"];
        item.submenu = app;
        [bar addItem:item];
        NSApp.mainMenu = bar;
        [NSApp finishLaunching];
        me.result = -1;
        me.todo = todo;
        me.window = [[NSWindow alloc] initWithContentRect:NSMakeRect(0, 0, WIDTH, 660)
                                                styleMask:NSWindowStyleMaskTitled | NSWindowStyleMaskClosable | NSWindowStyleMaskMiniaturizable
                                                  backing:NSBackingStoreBuffered defer:NO];
        me.window.releasedWhenClosed = NO;
        me.window.title = @SETUP_GAME;
        me.window.delegate = me;
        for (NSUInteger i = 1; i + 1 < a.count; i++)
            if ([a[i] isEqualToString:@"--file"])
                [me give:a[++i]];
        if (todo == SETUP_STUCK)
            [me failed:@SETUP_STUCK_TITLE text:@(setup_trouble()) back:nil];
        else if (todo == SETUP_ASK)
            [me ask];
        else
            [me work];
        [me.window center];
        if (!g_snapshots) {
            [me.window makeKeyAndOrderFront:nil];
            [NSApp activateIgnoringOtherApps:YES];
        }
        while (me.result < 0) {
            @autoreleasepool {
                NSEvent *e = [NSApp nextEventMatchingMask:NSEventMaskAny untilDate:[NSDate dateWithTimeIntervalSinceNow:0.25]
                                                   inMode:NSDefaultRunLoopMode dequeue:YES];
                if (e)
                    [NSApp sendEvent:e];
                [NSApp updateWindows];
            }
        }
        result = me.result;
        me.window.delegate = nil;
        [me.window orderOut:nil];
        [me.window close];
        NSApp.delegate = nil;                   /* (the game's host sets its own menu) */
        NSApp.mainMenu = nil;
    }
    return result && !g_snapshots;
}
