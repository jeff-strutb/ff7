/* setup_ios.m: the first launch's screens on the iPhone and iPad (UIKit), over the game's own; the work is setup.c.
 *
 *   1 the images of the player's discs: the PC release's, the three of the PlayStation release and, for those who have it,
 *     a Japanese one, chosen in the system's file browser (Files, iCloud Drive); each is checked by MD5
 *   2 the data made of them, with progress
 *   3 ready: the files can be put away; Play
 *
 * After an update there is only 2, and the game starts by itself. The game's thread waits in setup_host_screens meanwhile.
 * The files are read where they are, with nothing copied: a disc is up to three quarters of a gigabyte. The data is in the app's Application
 * Support, left out of the device's backups, which the saves beside it are in. */
#import <UIKit/UIKit.h>
#import <UniformTypeIdentifiers/UniformTypeIdentifiers.h>
#include <stdio.h>
#include <stdlib.h>
#include "files.h"
#include "setup.h"

bool setup_host_beside(char *out, size_t bytes) { (void)out, (void)bytes; return false; }

/* the host's own place for the saves */
bool setup_host_system(char *out, size_t bytes)
{
    @autoreleasepool {
        NSString *base = NSSearchPathForDirectoriesInDomains(NSApplicationSupportDirectory, NSUserDomainMask, YES).firstObject;
        if (!base)
            return false;
        snprintf(out, bytes, "%s", [base stringByAppendingPathComponent:@SETUP_ID].fileSystemRepresentation);
    }
    return true;
}

static void leave_out_of_backups(void)
{
    @autoreleasepool {
        [[NSURL fileURLWithPath:@(setup_data())] setResourceValue:@YES forKey:NSURLIsExcludedFromBackupKey error:NULL];
    }
}

void setup_host_playing(void) { leave_out_of_backups(); }

@interface SetupController : UIViewController <UIDocumentPickerDelegate>
@property int todo;
@property (copy) void (^over)(void);
- (void)done:(bool)ok error:(NSString *)err;
@end

typedef struct Reading { void *setup, *file; int which, percent; } Reading;

static volatile int g_cancel;

@implementation SetupController {
    UIStackView *_page;
    UILabel *_line[SETUP_FILES], *_status;
    UIProgressView *_bar;
    UIButton *_go, *_stop;
    NSURL *_file[SETUP_FILES];                  /* nil: not chosen */
    double _read[SETUP_FILES];
    SetupChoice _choice;
    int _picking;
    BOOL _anyway;                               /* data that is not as expected will do */
}

static void progress(void *ctx, double f, const char *s)
{
    SetupController *me = (__bridge SetupController *)ctx;
    NSString *said = s ? @(s) : nil;
    dispatch_async(dispatch_get_main_queue(), ^{
        [me->_bar setProgress:(float)f animated:NO];
        if (said && !g_cancel)
            me->_status.text = said;
    });
}

static void work_main(void *arg)
{
    SetupController *me = (__bridge_transfer SetupController *)arg;
    @autoreleasepool {
        char err[1024] = "", *file[SETUP_FILES] = { NULL };
        BOOL open[SETUP_FILES] = { NO };
        for (int f = 0; f < SETUP_FILES; f++)
            if (me->_file[f] && setup_takes(&me->_choice, f)) {
                open[f] = [me->_file[f] startAccessingSecurityScopedResource];
                file[f] = strdup(me->_file[f].path.fileSystemRepresentation);
            }
        bool ok = setup_work(me.todo == SETUP_ASK ? (const char *const *)file : NULL, me->_anyway, progress, (__bridge void *)me, &g_cancel, err, sizeof err);
        for (int f = 0; f < SETUP_FILES; f++) {
            free(file[f]);
            if (open[f])
                [me->_file[f] stopAccessingSecurityScopedResource];
        }
        leave_out_of_backups();
        NSString *said = @(err);
        dispatch_async(dispatch_get_main_queue(), ^{ [me done:ok error:said]; });
    }
}

- (void)viewDidLoad
{
    UIScrollView *scroll = [UIScrollView new];
    UILayoutGuide *safe, *in;
    [super viewDidLoad];
    self.overrideUserInterfaceStyle = UIUserInterfaceStyleDark;
    self.view.backgroundColor = UIColor.systemBackgroundColor;
    _page = [UIStackView new];
    _page.axis = UILayoutConstraintAxisVertical;
    _page.spacing = 12;
    scroll.translatesAutoresizingMaskIntoConstraints = NO;
    _page.translatesAutoresizingMaskIntoConstraints = NO;
    [self.view addSubview:scroll];
    [scroll addSubview:_page];
    safe = self.view.safeAreaLayoutGuide;
    in = scroll.contentLayoutGuide;
    NSLayoutConstraint *wide = [_page.widthAnchor constraintEqualToAnchor:scroll.frameLayoutGuide.widthAnchor constant:-48];
    wide.priority = 999;                        /* (a tablet's page is no wider than a page) */
    [NSLayoutConstraint activateConstraints:@[
        [scroll.topAnchor constraintEqualToAnchor:safe.topAnchor], [scroll.bottomAnchor constraintEqualToAnchor:safe.bottomAnchor],
        [scroll.leadingAnchor constraintEqualToAnchor:safe.leadingAnchor], [scroll.trailingAnchor constraintEqualToAnchor:safe.trailingAnchor],
        [_page.topAnchor constraintEqualToAnchor:in.topAnchor constant:24], [_page.bottomAnchor constraintEqualToAnchor:in.bottomAnchor constant:-24],
        [_page.centerXAnchor constraintEqualToAnchor:scroll.frameLayoutGuide.centerXAnchor],
        [in.widthAnchor constraintEqualToAnchor:scroll.frameLayoutGuide.widthAnchor], wide,
        [_page.widthAnchor constraintLessThanOrEqualToAnchor:scroll.frameLayoutGuide.widthAnchor constant:-48],
        [_page.widthAnchor constraintLessThanOrEqualToConstant:620],
    ]];
    if (self.todo == SETUP_STUCK)
        [self failed:@SETUP_STUCK_TITLE text:@(setup_trouble()) back:nil];
    else if (self.todo == SETUP_ASK)
        [self ask];
    else
        [self work];
}

- (UILabel *)label:(NSString *)s style:(UIFontTextStyle)style bold:(BOOL)bold
{
    UILabel *t = [UILabel new];
    UIFont *f = [UIFont preferredFontForTextStyle:style];
    t.font = bold ? [UIFont boldSystemFontOfSize:f.pointSize] : f;
    t.numberOfLines = 0;
    t.text = s;
    [_page addArrangedSubview:t];
    return t;
}

- (UIButton *)button:(NSString *)s main:(BOOL)main action:(SEL)a
{
    UIButtonConfiguration *c = main ? [UIButtonConfiguration filledButtonConfiguration] : [UIButtonConfiguration grayButtonConfiguration];
    UIButton *b;
    c.title = s;
    b = [UIButton buttonWithConfiguration:c primaryAction:nil];
    [b addTarget:self action:a forControlEvents:UIControlEventPrimaryActionTriggered];
    [b setContentHuggingPriority:UILayoutPriorityRequired forAxis:UILayoutConstraintAxisHorizontal];
    [b setContentCompressionResistancePriority:UILayoutPriorityRequired forAxis:UILayoutConstraintAxisHorizontal];
    return b;
}

/* the page's own buttons, at its right, the main one last */
- (void)last:(NSArray<UIButton *> *)buttons
{
    UIStackView *row = [[UIStackView alloc] initWithArrangedSubviews:[@[ [UIView new] ] arrayByAddingObjectsFromArray:buttons]];
    row.spacing = 8;
    [_page addArrangedSubview:row];
}

- (void)clear
{
    for (UIView *v in _page.arrangedSubviews)
        [v removeFromSuperview];
    for (int f = 0; f < SETUP_FILES; f++)
        _line[f] = nil;
    _bar = nil;
    _status = nil;
    _go = _stop = nil;
    UIApplication.sharedApplication.idleTimerDisabled = NO;
}

/* ---- 1: the files ---- */
- (void)ask
{
    BOOL adding = setup_asked_for();
    self.todo = SETUP_ASK;
    [self clear];
    [self label:@(setup_ask_title()) style:UIFontTextStyleTitle1 bold:YES];
    [self label:@(setup_ask_text()) style:UIFontTextStyleBody bold:NO];
    for (int f = 0; f < SETUP_FILES; f++) {
        UILabel *t = [self label:@(setup_file_title(f)) style:UIFontTextStyleBody bold:YES], *adds;
        UIButton *b = [self button:@"Choose..." main:NO action:@selector(choose:)];
        UIStackView *row;
        b.tag = f;
        b.hidden = setup_has(f);
        [t removeFromSuperview];
        row = [[UIStackView alloc] initWithArrangedSubviews:@[ t, b ]];
        row.spacing = 8;
        row.alignment = UIStackViewAlignmentCenter;
        [_page addArrangedSubview:row];
        [_page setCustomSpacing:4 afterView:row];
        adds = [self label:@(setup_file_adds(f)) style:UIFontTextStyleFootnote bold:NO];
        adds.textColor = UIColor.secondaryLabelColor;
        [_page setCustomSpacing:4 afterView:adds];
        _line[f] = [self label:@"" style:UIFontTextStyleCaption1 bold:NO];
        _line[f].font = [UIFont monospacedSystemFontOfSize:_line[f].font.pointSize weight:UIFontWeightRegular];
    }
    _go = [self button:adding ? @"Add" : @"Set Up" main:YES action:@selector(setUp)];
    [self last:adding ? @[ [self button:@"Not Now" main:NO action:@selector(notNow)], _go ] : @[ _go ]];
    [self show];
}

#if TARGET_OS_SIMULATOR
/* A test has no finger: FF7_FILES names files, with a colon between them, and FF7_GO goes on from page to page. */
- (void)viewDidAppear:(BOOL)animated
{
    NSDictionary<NSString *, NSString *> *env = NSProcessInfo.processInfo.environment;
    [super viewDidAppear:animated];
    for (NSString *path in [env[@"FF7_FILES"] componentsSeparatedByString:@":"])
        [self check:[NSURL fileURLWithPath:path] as:MAX(setup_file_of(path.fileSystemRepresentation), 0)];
    if (env[@"FF7_GO"])
        [NSTimer scheduledTimerWithTimeInterval:env[@"FF7_GO"].doubleValue repeats:YES block:^(NSTimer *t) {
            if (self->_go.enabled)
                [self setUp];
            else if (!self->_go && !self->_bar)
                [t invalidate], [self play];
        }];
}
#endif

/* each file's lines, from its check; one that adds to the game and does not match is left out */
- (void)show
{
    _go.enabled = setup_can_go(&_choice);
    for (int f = 0; f < SETUP_FILES; f++) {
        char t[2048];
        UIColor *c = UIColor.secondaryLabelColor;
        NSString *said;
        if (_choice.checking[f]) {
            said = [NSString stringWithFormat:@"%@: checking, %d%%", _file[f].lastPathComponent, (int)(_read[f] * 100)];
        } else if (_choice.chosen[f]) {
            setup_check_text(f, _file[f].lastPathComponent.UTF8String, &_choice.check[f], t, sizeof t);
            said = @(t);
            c = _choice.check[f].ok ? UIColor.systemGreenColor : UIColor.systemRedColor;
        } else if (setup_has(f)) {
            said = @SETUP_HERE_TEXT;
            c = UIColor.systemGreenColor;
        } else {
            said = [NSString stringWithFormat:@"Expected MD5     %s", setup_file_md5(f)];
        }
        _line[f].text = said;
        _line[f].textColor = c;
    }
}

- (void)choose:(UIButton *)b
{
    UIDocumentPickerViewController *p = [[UIDocumentPickerViewController alloc] initForOpeningContentTypes:@[ UTTypeItem ]];
    _picking = (int)b.tag;
    p.allowsMultipleSelection = YES;                        /* (all of them at once, if they lie together) */
    p.delegate = self;
    [self presentViewController:p animated:YES completion:nil];
}

/* a file goes to its own place, wherever it was chosen; one that is none of them to where it was chosen */
- (void)documentPicker:(UIDocumentPickerViewController *)p didPickDocumentsAtURLs:(NSArray<NSURL *> *)urls
{
    int chosen = _picking;
    (void)p;
    for (NSURL *u in urls) {
        dispatch_async(dispatch_get_global_queue(QOS_CLASS_USER_INITIATED, 0), ^{      /* (iCloud may have to fetch it) */
            BOOL open = [u startAccessingSecurityScopedResource];
            [[NSFileCoordinator new] coordinateReadingItemAtURL:u options:0 error:NULL byAccessor:^(NSURL *at) { (void)at; }];
            int own = setup_file_of(u.path.fileSystemRepresentation);
            if (open)
                [u stopAccessingSecurityScopedResource];
            dispatch_async(dispatch_get_main_queue(), ^{ [self check:u as:own < 0 ? chosen : own]; });
        });
    }
}

static void read_cb(void *ctx, double done)
{
    Reading *r = ctx;
    if ((int)(done * 100) == r->percent)
        return;
    r->percent = (int)(done * 100);
    SetupController *s = (__bridge SetupController *)r->setup;
    NSURL *file = (__bridge NSURL *)r->file;
    int f = r->which;
    dispatch_async(dispatch_get_main_queue(), ^{
        if (s->_choice.checking[f] && s->_file[f] == file) {
            s->_read[f] = done;
            [s show];
        }
    });
}

- (void)check:(NSURL *)file as:(int)f
{
    if (self.todo != SETUP_ASK || !_go)
        return;                                 /* (it came once the page was over) */
    _file[f] = file;
    _choice.chosen[f] = false;
    _choice.checking[f] = true;
    _read[f] = 0;
    [self show];
    dispatch_async(dispatch_get_global_queue(QOS_CLASS_USER_INITIATED, 0), ^{
        BOOL open = [file startAccessingSecurityScopedResource];
        SetupCheck c;
        Reading r = { (__bridge void *)self, (__bridge void *)file, f, 0 };
        setup_check(file.path.fileSystemRepresentation, f, &c, read_cb, &r, NULL);
        if (open)
            [file stopAccessingSecurityScopedResource];
        dispatch_async(dispatch_get_main_queue(), ^{
            if (self->_file[f] == file) {       /* (else another was chosen since) */
                self->_choice.check[f] = c;
                self->_choice.chosen[f] = true;
                self->_choice.checking[f] = false;
            }
            [self show];
        });
    });
}

/* ---- 2: the data ---- */
- (void)setUp { [self go:0]; }

/* the questions about files that do not match, from the n-th on, then the work */
- (void)go:(int)n
{
    SetupDoubt d;
    if (self.presentedViewController)
        return;
    while (n < SETUP_DOUBTS && !setup_doubt(&_choice, n, &d))
        n++;
    if (n == SETUP_DOUBTS) {
        _anyway = setup_any_anyway(&_choice);
        [self work];
        return;
    }
    UIAlertController *a = [UIAlertController alertControllerWithTitle:@(d.title) message:@(d.text) preferredStyle:UIAlertControllerStyleAlert];
    void (^answer)(bool) = ^(bool yes) {
        if (setup_answer(&self->_choice, n, yes))
            dispatch_async(dispatch_get_main_queue(), ^{ [self go:n + 1]; });       /* (once this one is gone) */
    };
    [a addAction:[UIAlertAction actionWithTitle:@(d.no) style:UIAlertActionStyleCancel handler:^(UIAlertAction *x) { (void)x; answer(false); }]];
    [a addAction:[UIAlertAction actionWithTitle:@(d.yes) style:UIAlertActionStyleDefault handler:^(UIAlertAction *x) { (void)x; answer(true); }]];
    [self presentViewController:a animated:YES completion:nil];
}

- (void)goAnyway { _anyway = YES; [self work]; }

- (void)work
{
    void *me = (__bridge_retained void *)self;
    [self clear];
    UIApplication.sharedApplication.idleTimerDisabled = YES;
    [self label:self.todo == SETUP_ASK ? @SETUP_WORK_TITLE : @SETUP_AGAIN_TITLE style:UIFontTextStyleTitle1 bold:YES];
    _bar = [[UIProgressView alloc] initWithProgressViewStyle:UIProgressViewStyleDefault];
    [_page addArrangedSubview:_bar];
    _status = [self label:@"Starting" style:UIFontTextStyleBody bold:NO];
    [self label:@SETUP_OPEN_TEXT style:UIFontTextStyleBody bold:NO];
    if (self.todo == SETUP_ASK) {
        _stop = [self button:@"Cancel" main:NO action:@selector(stop)];
        [self last:@[ _stop ]];
    }
    g_cancel = 0;
    if (!setup_thread(work_main, me, false)) {
        (void)(__bridge_transfer SetupController *)me;
        [self done:false error:@"The system started no thread for it."];
    }
}

- (void)stop
{
    g_cancel = 1;
    _stop.enabled = NO;
    _status.text = @"Stopping...";
}

/* ---- 3: the result ---- */
- (void)failed:(NSString *)title text:(NSString *)text back:(NSString *)back
{
    [self clear];
    [self label:title style:UIFontTextStyleTitle1 bold:YES];
    [self label:text style:UIFontTextStyleBody bold:NO].textColor = UIColor.systemRedColor;
    if (back)
        [self last:setup_differs() ? @[ [self button:@SETUP_ANYWAY main:NO action:@selector(goAnyway)], [self button:back main:YES action:@selector(ask)] ]
                                   : @[ [self button:back main:YES action:@selector(ask)] ]];
}

- (void)done:(bool)ok error:(NSString *)err
{
    char saves[1024];
    if (!ok && g_cancel) {
        [self ask];
    } else if (!ok) {
        [self failed:@SETUP_FAIL_TITLE text:err back:self.todo == SETUP_ASK ? @"Back" : @"Choose Files"];
    } else if (self.todo != SETUP_ASK) {
        [self play];
    } else {
        [self clear];
        [self label:@SETUP_DONE_TITLE style:UIFontTextStyleTitle1 bold:YES];
        [self label:@SETUP_DONE_TEXT style:UIFontTextStyleBody bold:YES];
        setup_saves_text(saves, sizeof saves);
        [self label:@(saves) style:UIFontTextStyleBody bold:NO];
        if (setup_more_text()[0])
            [self label:@(setup_more_text()) style:UIFontTextStyleBody bold:NO];
        [self last:@[ [self button:@"Play" main:YES action:@selector(play)] ]];
    }
}

- (void)play
{
    UIApplication.sharedApplication.idleTimerDisabled = NO;
    self.over();
}
- (void)notNow { setup_want_no_files(); [self play]; }
- (BOOL)prefersStatusBarHidden { return YES; }
@end

bool setup_host_screens(int todo)
{
    dispatch_semaphore_t over = dispatch_semaphore_create(0);
    dispatch_async(dispatch_get_main_queue(), ^{
        UIWindowScene *scene = nil;
        for (UIScene *s in UIApplication.sharedApplication.connectedScenes)
            if ([s isKindOfClass:[UIWindowScene class]])
                scene = (UIWindowScene *)s;
        UIViewController *root = scene.windows.firstObject.rootViewController;
        SetupController *c = [SetupController new];
        c.todo = todo;
        c.modalPresentationStyle = UIModalPresentationFullScreen;
        c.over = ^{
            [root dismissViewControllerAnimated:NO completion:^{
                [root becomeFirstResponder];    /* (the keyboard is the game's again) */
                dispatch_semaphore_signal(over);
            }];
        };
        [root presentViewController:c animated:NO completion:nil];
    });
    dispatch_semaphore_wait(over, DISPATCH_TIME_FOREVER);
    return true;
}
