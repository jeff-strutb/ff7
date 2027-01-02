/* SetupActivity.java: the first launch's screens on Android; the work is native/setup/setup.c (setup_android.c).
 *
 *   1 the images of the player's discs: the PC release's, the three of the PlayStation release and, for those who have it,
 *     a Japanese one, chosen in the system's file browser, each checked by MD5
 *   2 the data made of them, with progress
 *   3 ready: the files can be put away; Play
 *
 * After an update there is only 2, and the game starts by itself. This is a process of its own (the manifest), and the
 * game starts in a fresh one. */
package com.strutb.ff7;

import android.app.Activity;
import android.app.AlertDialog;
import android.content.ActivityNotFoundException;
import android.content.ClipData;
import android.content.Intent;
import android.content.res.Configuration;
import android.database.Cursor;
import android.graphics.Typeface;
import android.net.Uri;
import android.os.Build;
import android.os.Bundle;
import android.os.Handler;
import android.os.Looper;
import android.os.ParcelFileDescriptor;
import android.provider.OpenableColumns;
import android.system.ErrnoException;
import android.system.Os;
import android.system.OsConstants;
import android.view.Gravity;
import android.view.View;
import android.view.ViewGroup;
import android.view.WindowInsets;
import android.view.WindowManager;
import android.widget.Button;
import android.widget.LinearLayout;
import android.widget.ProgressBar;
import android.widget.ScrollView;
import android.widget.TextView;

import java.io.File;
import java.io.FileOutputStream;
import java.io.IOException;
import java.io.InputStream;
import java.io.OutputStream;

public final class SetupActivity extends Activity {
    private static final int N = 5;                 /* setup.h: SETUP_FILES */
    private static final int GREY = 0xFF909090, GREEN = 0xFF30A050, RED = 0xFFE04040;
    /* words() */
    private static final int ASK_TITLE = 0, ASK_TEXT = 1, WORK_TITLE = 2, AGAIN_TITLE = 3, OPEN_TEXT = 4, DONE_TITLE = 5, DONE_TEXT = 6,
            SAVES_TEXT = 7, MORE_TEXT = 8, FAIL_TITLE = 9, HERE_TEXT = 10, ANYWAY = 11;
    /* file() */
    private static final int TITLE = 0, ADDS = 1, EXPECTED = 2;
    /* doubt(); DOUBTS: setup.h's SETUP_DOUBTS */
    private static final int ABOUT = 0, TEXT = 1, YES = 2, NO = 3, DOUBTS = 2;

    private static final class Row {
        Uri uri;
        ParcelFileDescriptor file;
        String name = "", said;
        boolean checking, checked, ok, may, anyway;     /* may: it can be tried anyway; anyway: it is to be */
        int asked;                                      /* which choice the check under way is of */
        TextView line;
    }

    private static SetupActivity shown;
    private final Row[] rows = new Row[N];
    private final Handler ui = new Handler(Looper.getMainLooper());
    private Button go, stop;
    private ProgressBar bar;
    private TextView status;
    private boolean working, stopping;
    private boolean anyway;                         /* data that is not as expected will do */
    private int todo;                               /* LaunchActivity.look */

    static { System.loadLibrary("ff7"); }

    /* setup_android.c. A path is "fd:12", a file that is open */
    private static native String[] words();         /* as things stand; "" for what is not to be said */
    private static native String[] file(int row);
    private static native boolean here(int row);
    private static native boolean adding();         /* the data is whole, and the player wants to add to it */
    private static native void addNothing();
    private static native int of(String path);      /* which file it looks to be, -1: none */
    private static native String check(int row, String path, String name);  /* what to say of it; "+" before it: it is right; "?": it can be tried */
    private static native boolean enough(boolean[] right, boolean[] checking);
    private static native String[] doubt(int n, boolean[] unsure);          /* the n-th question before the work, null: none */
    private static native String run(int todo, String[] paths, boolean anyway);     /* null when done, else why not */
    private static native void cancel();

    @Override
    protected void onCreate(Bundle state) {
        super.onCreate(state);
        shown = this;
        for (int i = 0; i < N; i++)
            rows[i] = new Row();
        todo = LaunchActivity.look(this);
        if (todo == LaunchActivity.READY) {
            play();
            return;
        }
        if (todo != LaunchActivity.ASK) {               /* another version of the app made it */
            work();
            return;
        }
        files();
        for (int i = 0; state != null && i < N; i++) {
            String u = state.getString("file" + i);
            if (u != null)
                choose(i, Uri.parse(u));
        }
    }

    @Override
    protected void onSaveInstanceState(Bundle out) {
        super.onSaveInstanceState(out);
        for (int i = 0; i < N; i++)
            if (rows[i].uri != null)
                out.putString("file" + i, rows[i].uri.toString());
    }

    @Override
    protected void onDestroy() {
        if (shown == this)
            shown = null;
        super.onDestroy();
    }

    /* ---- the page ---- */
    private int dp(float v) {
        return Math.round(v * getResources().getDisplayMetrics().density);
    }

    @SuppressWarnings("deprecation")                    /* (the insets before Android 11) */
    private LinearLayout page() {
        LinearLayout l = new LinearLayout(this);
        ScrollView s = new ScrollView(this);
        l.setOrientation(LinearLayout.VERTICAL);
        l.setPadding(dp(24), dp(24), dp(24), dp(24));
        s.setFillViewport(true);
        s.addView(l);
        s.setOnApplyWindowInsetsListener((v, in) -> {   /* (clear of the bars and the camera) */
            if (Build.VERSION.SDK_INT >= 30) {
                android.graphics.Insets b = in.getInsets(WindowInsets.Type.systemBars() | WindowInsets.Type.displayCutout());
                v.setPadding(b.left, b.top, b.right, b.bottom);
            } else {
                v.setPadding(in.getSystemWindowInsetLeft(), in.getSystemWindowInsetTop(), in.getSystemWindowInsetRight(),
                        in.getSystemWindowInsetBottom());
            }
            return in;
        });
        setContentView(s);
        return l;
    }

    private TextView text(ViewGroup to, String s, float size, boolean bold) {
        TextView t = new TextView(this);
        t.setText(s);
        t.setTextSize(size);
        if (bold)
            t.setTypeface(Typeface.DEFAULT_BOLD);
        t.setPadding(0, dp(4), 0, dp(4));
        to.addView(t);
        return t;
    }

    private Button button(ViewGroup to, String s, View.OnClickListener on) {
        Button b = new Button(this);
        b.setText(s);
        b.setAllCaps(false);
        b.setOnClickListener(on);
        LinearLayout.LayoutParams p = new LinearLayout.LayoutParams(ViewGroup.LayoutParams.WRAP_CONTENT, ViewGroup.LayoutParams.WRAP_CONTENT);
        p.gravity = Gravity.END;
        to.addView(b, p);
        return b;
    }

    /* ---- 1: the player's files ---- */
    private void files() {
        LinearLayout l = page();
        String[] words = words();
        text(l, words[ASK_TITLE], 22, true);
        text(l, words[ASK_TEXT], 15, false);
        for (int n = 0; n < N; n++) {
            int i = n;
            String[] about = file(i);
            LinearLayout h = new LinearLayout(this);
            h.setGravity(Gravity.CENTER_VERTICAL);
            h.setPadding(0, dp(8), 0, 0);
            TextView t = text(h, about[TITLE], 15, true);
            t.setLayoutParams(new LinearLayout.LayoutParams(0, ViewGroup.LayoutParams.WRAP_CONTENT, 1));
            if (!here(i))
                button(h, "Choose...", v -> pick(i));
            l.addView(h);
            text(l, about[ADDS], 13, false).setTextColor(GREY);
            rows[i].line = text(l, "", 12, false);
            rows[i].line.setTypeface(Typeface.MONOSPACE);
        }
        LinearLayout last = new LinearLayout(this);
        last.setGravity(Gravity.END);
        if (adding())
            button(last, "Not Now", v -> {
                addNothing();
                play();
            });
        go = button(last, adding() ? "Add" : "Set Up", v -> go(0));
        l.addView(last);
        show();
    }

    private void show() {
        boolean[] right = new boolean[N], checking = new boolean[N];
        for (int i = 0; i < N; i++) {
            Row r = rows[i];
            boolean here = r.uri == null && here(i);
            right[i] = r.ok || r.may;
            checking[i] = r.checking;
            r.line.setText(here ? words()[HERE_TEXT] : r.uri == null && r.said == null ? "Expected MD5     " + file(i)[EXPECTED] : r.said);
            r.line.setTextColor(here || (r.checked && r.ok) ? GREEN : r.checked ? RED : GREY);
        }
        go.setEnabled(enough(right, checking));
    }

    /* (all of them at once, if they lie together) */
    private void pick(int i) {
        Intent p = new Intent(Intent.ACTION_OPEN_DOCUMENT).addCategory(Intent.CATEGORY_OPENABLE).setType("*/*")
                .putExtra(Intent.EXTRA_ALLOW_MULTIPLE, true);
        try {
            startActivityForResult(p, i);
        } catch (ActivityNotFoundException e) {
            rows[i].said = "This device has no file browser to choose a file with";
            show();
        }
    }

    @Override
    protected void onActivityResult(int i, int result, Intent d) {
        super.onActivityResult(i, result, d);
        if (result != RESULT_OK || d == null || i < 0 || i >= N || working)
            return;
        ClipData many = d.getClipData();
        for (int k = 0; many != null && k < many.getItemCount(); k++)
            place(i, many.getItemAt(k).getUri());
        if (many == null && d.getData() != null)
            place(i, d.getData());
    }

    /* a file goes to its own place, wherever it was chosen; one that is none of them to where it was chosen */
    private void place(int chosen, Uri u) {
        new Thread(() -> {
            int own = -1;
            try (ParcelFileDescriptor f = getContentResolver().openFileDescriptor(u, "r")) {
                if (f != null && seeks(f))
                    own = of("fd:" + f.getFd());
            } catch (IOException | RuntimeException e) {
                own = -1;                               /* (the check says why) */
            }
            int row = own < 0 ? chosen : own;
            ui.post(() -> choose(row, u));
        }).start();
    }

    private void choose(int i, Uri u) {
        Row r = rows[i];
        if (working || isDestroyed())
            return;
        int asked = ++r.asked;
        r.uri = u;
        r.checking = true;
        r.checked = r.ok = r.may = r.anyway = false;
        r.name = name(u);
        r.said = r.name + ": checking...";
        show();
        new Thread(() -> {
            ParcelFileDescriptor f = null;
            String said;
            try {
                f = open(i, u);
                said = check(i, "fd:" + f.getFd(), r.name);
            } catch (IOException | RuntimeException e) {
                said = "✗ " + r.name + " cannot be read: " + e.getMessage();
            }
            ParcelFileDescriptor is = f;
            boolean ok = said.startsWith("+"), may = said.startsWith("?");
            String line = ok || may ? said.substring(1) : said;
            ui.post(() -> {
                if (r.asked != asked || isDestroyed()) {     /* (another was chosen since) */
                    close(is);
                    return;
                }
                close(r.file);
                r.file = is;
                r.ok = ok;
                r.may = may;
                r.checked = true;
                r.checking = false;
                r.said = line;
                if (!working)
                    show();
            });
        }).start();
    }

    /* called by setup_android.c, on the check's thread */
    static void reading(int row, int percent) {
        SetupActivity a = shown;
        if (a != null)
            a.ui.post(() -> {
                Row r = a.rows[row];
                if (r.checking && !a.working)
                    r.line.setText(r.name + ": checking, " + percent + "%");
            });
    }

    private static void close(ParcelFileDescriptor f) {
        try {
            if (f != null)
                f.close();
        } catch (IOException e) {
            return;                                     /* (it was only read) */
        }
    }

    private String name(Uri u) {
        try (Cursor c = getContentResolver().query(u, new String[] { OpenableColumns.DISPLAY_NAME }, null, null, null)) {
            if (c != null && c.moveToFirst() && c.getString(0) != null)
                return c.getString(0);
        } catch (RuntimeException e) {
            return "The file";                          /* (it is read all the same, or says why not) */
        }
        return "The file";
    }

    private static boolean seeks(ParcelFileDescriptor f) {
        try {
            Os.lseek(f.getFileDescriptor(), 0, OsConstants.SEEK_SET);
            return true;
        } catch (ErrnoException e) {
            return false;
        }
    }

    /* the file as it is, or, where the app that has it only sends it (a cloud's), a copy for as long as it is needed */
    private ParcelFileDescriptor open(int i, Uri u) throws IOException {
        ParcelFileDescriptor f = getContentResolver().openFileDescriptor(u, "r");
        if (f == null)
            throw new IOException("the app that has it does not give it");
        if (seeks(f))
            return f;
        File to = new File(getCacheDir(), "chosen" + i);
        byte[] b = new byte[1 << 16];
        try (InputStream in = new ParcelFileDescriptor.AutoCloseInputStream(f); OutputStream o = new FileOutputStream(to)) {
            for (int n; (n = in.read(b)) > 0; )
                o.write(b, 0, n);
        }
        return ParcelFileDescriptor.open(to, ParcelFileDescriptor.MODE_READ_ONLY);
    }

    /* the questions about files that do not match, from the n-th on, then the work */
    private void go(int n) {
        boolean[] unsure = new boolean[N];
        for (int i = 0; i < N; i++)
            unsure[i] = rows[i].may;
        String[] d = null;
        while (n < DOUBTS && (d = doubt(n, unsure)) == null)
            n++;
        if (d == null) {
            anyway = false;
            for (Row r : rows)
                anyway |= r.anyway;
            work();
            return;
        }
        int now = n;
        new AlertDialog.Builder(this).setTitle(d[ABOUT]).setMessage(d[TEXT]).setPositiveButton(d[YES], (x, b) -> answer(now, true))
                .setNegativeButton(d[NO], (x, b) -> answer(now, false)).show();
    }

    /* (setup.c's setup_answer: the Japanese one, the last, can be left out where the others are enough) */
    private void answer(int n, boolean yes) {
        boolean last = n == DOUBTS - 1;
        if (working || isDestroyed())
            return;
        for (int i = last ? N - 1 : 0; i < (last ? N : N - 1); i++)
            rows[i].anyway = rows[i].may && yes;
        if (yes || (last && !adding()))
            go(n + 1);
    }

    /* ---- 2: the data ---- */
    private void work() {
        LinearLayout l = page();
        String[] words = words();
        working = true;
        stopping = false;
        getWindow().addFlags(WindowManager.LayoutParams.FLAG_KEEP_SCREEN_ON);
        text(l, words[todo == LaunchActivity.ASK ? WORK_TITLE : AGAIN_TITLE], 22, true);
        bar = new ProgressBar(this, null, android.R.attr.progressBarStyleHorizontal);
        bar.setMax(1000);
        l.addView(bar);
        status = text(l, "Starting", 15, false);
        text(l, words[OPEN_TEXT], 15, false);
        stop = todo != LaunchActivity.ASK ? null : button(l, "Cancel", v -> {
            stopping = true;
            stop.setEnabled(false);
            status.setText("Stopping...");
            cancel();
        });
        String[] paths = new String[N];
        for (int i = 0; i < N; i++)
            paths[i] = rows[i].ok || rows[i].anyway ? "fd:" + rows[i].file.getFd() : "";
        int now = todo;
        boolean any = anyway;
        new Thread(() -> {
            String e = run(now, paths, any);                 /* (on a thread of its own, with the room it needs) */
            ui.post(() -> done(e));
        }).start();
    }

    /* called by setup_android.c, on the setup's thread; s null: the same as before */
    static void progress(double f, String s) {
        SetupActivity a = shown;
        if (a != null)
            a.ui.post(() -> {
                if (!a.working)
                    return;
                a.bar.setProgress((int) (f * 1000));
                if (s != null && !a.stopping)
                    a.status.setText(s);
            });
    }

    /* ---- 3: the result ---- */
    private void done(String error) {
        String[] words = words();
        working = false;
        getWindow().clearFlags(WindowManager.LayoutParams.FLAG_KEEP_SCREEN_ON);
        if (error != null && stopping) {
            files();
            return;
        }
        if (error != null) {
            LinearLayout l = page();
            text(l, words[FAIL_TITLE], 22, true);
            text(l, error, 15, false).setTextColor(RED);
            button(l, todo == LaunchActivity.ASK ? "Back" : "Choose Files", v -> {
                todo = LaunchActivity.ASK;
                files();
            });
            if (!words[ANYWAY].isEmpty())
                button(l, words[ANYWAY], v -> {
                    anyway = true;
                    work();
                });
            return;
        }
        for (Row r : rows)
            close(r.file);
        File[] kept = getCacheDir().listFiles((d, n) -> n.startsWith("chosen"));
        for (File f : kept == null ? new File[0] : kept)
            f.delete();
        if (todo != LaunchActivity.ASK) {
            play();
            return;
        }
        LinearLayout l = page();
        text(l, words[DONE_TITLE], 22, true);
        text(l, words[DONE_TEXT], 15, true);
        text(l, words[SAVES_TEXT], 15, false);
        if (!words[MORE_TEXT].isEmpty())
            text(l, words[MORE_TEXT], 15, false);
        button(l, "Play", v -> play());
    }

    private void play() {
        startActivity(new Intent(this, GameActivity.class));
        finish();
    }

    @Override
    public void onConfigurationChanged(Configuration c) {
        super.onConfigurationChanged(c);                /* (the page fits itself to the screen) */
    }
}
