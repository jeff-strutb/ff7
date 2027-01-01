/* LaunchActivity.java: what the icon starts: the game, or, where its data has not been made on this device, is another
 * version's or is to be added to, the setup. It shows nothing itself. */
package com.strutb.ff7;

import android.app.Activity;
import android.content.Context;
import android.content.Intent;
import android.os.Bundle;

public final class LaunchActivity extends Activity {
    static final int ASK = 0, READY = 2;        /* native/setup/setup.h */

    static { System.loadLibrary("ff7"); }

    private static native int look(String home);    /* native/setup/setup_android.c */

    static int look(Context c) {
        return look(c.getNoBackupFilesDir().getAbsolutePath());
    }

    @Override
    protected void onCreate(Bundle state) {
        super.onCreate(state);
        startActivity(new Intent(this, look(this) == READY ? GameActivity.class : SetupActivity.class));
        finish();
    }
}
