#!/bin/sh
# Makes FinalFantasyVII.apk, for Android 8 and later on 64-bit ARM (or x86-64): the game (native/build.sh, Vulkan) with
# the player's own data in it, as package_app.sh does for the Mac.
#
#   native/package_android.sh --data DIR [--made DIR] [--no-build]
#   native/package_android.sh --bare [--no-build]
#
#   --data, --made, --no-build   as for package_app.sh
#   --bare         a release's, without any of the game's data: it makes that on the device, of the player's own discs
#                  (native/setup), with the screens in release/android/java
#   env: VERSION=1.0  VERSION_CODE=1    the version the app says it is
#        ANDROID_HOME      the SDK: build-tools and a platform, 35 or later
#        ANDROID_NDK_HOME  the NDK, as for build.sh
#        ANDROID_KEYSTORE, ANDROID_KEY_ALIAS, ANDROID_KEY_PASS   the key that signs it (default: one made
#                          here for this folder; an app is updated only by one with the same key)
#        ARCH=arm64        or x86_64, the processor; as for build.sh
#        TAG               as for build.sh
#
#   build/native/android-vulkan/FinalFantasyVII.apk      (-x86_64 and -bare after the folder's name, for those)
#
# The data is stored in it as it is, under assets/data, and the game reads it from there
# (platform/host/android/apk.c): nothing is unpacked on the phone. It has no Java of its own but for a release's setup.
# Saves and settings are in the app's own files.
# Onto the device that is connected: adb install -r build/native/android-vulkan/FinalFantasyVII.apk
set -e
CALLED=$(pwd)
cd "$(dirname "$0")/.."

die() { echo "package_android: $*" >&2; exit 1; }
. native/platform/host/appdata.sh

DATA=$FF7_DATA
MADE=build/native/data
BUILD=1 BARE=0
while [ $# -gt 0 ]; do
    case $1 in
        --data) [ $# -gt 1 ] || die "--data needs a folder"; DATA=$2; shift 2 ;;
        --made) [ $# -gt 1 ] || die "--made needs a folder"; MADE=$(full "$2"); shift 2 ;;
        --bare) BARE=1; shift ;;
        --no-build) BUILD=0; shift ;;
        *) die "unknown argument $1" ;;
    esac
done
export BARE
data_check
ARCH=${ARCH:-arm64} KIND=
case $ARCH in
    arm64) ABI=arm64-v8a ;;
    x86_64) ABI=x86_64 KIND=-x86_64 ;;
    *) die "ARCH is arm64 or x86_64, not $ARCH" ;;
esac
export ARCH
[ $BARE = 0 ] || KIND=$KIND-bare
SDK=
for d in "$ANDROID_HOME" "$HOME/Library/Android/sdk" "$HOME/Android/Sdk" /opt/homebrew/share/android-commandlinetools; do
    [ -n "$d" ] || continue
    TOOLS=$(ls -d "$d"/build-tools/3[5-9]* 2>/dev/null | sort -V | tail -1)
    JAR=$(ls "$d"/platforms/android-3[5-9]*/android.jar 2>/dev/null | sort -V | tail -1)
    [ -x "$TOOLS/aapt2" ] && [ -f "$JAR" ] && SDK=$d && break
done
[ -n "$SDK" ] || die "no Android SDK with build-tools and a platform, 35 or later (ANDROID_HOME)"

OUT=build/native/android-vulkan$KIND${TAG:+-$TAG}
APK=$OUT/FinalFantasyVII.apk
[ $BUILD = 0 ] || HOST=android RENDER=vulkan native/build.sh
[ -f $OUT/libff7.so ] || die "$OUT/libff7.so is not there (run without --no-build)"

D=$OUT/apk
rm -rf "$D" "$APK" "$OUT/unsigned.apk"
mkdir -p "$D/lib/$ABI" "$D/res/values" "$D/res/values-v28" "$D/res/values-v30" "$D/res/xml"
cp $OUT/libff7.so "$D/lib/$ABI/libff7.so"
STRIP=$(ls "$ANDROID_NDK_HOME"/toolchains/llvm/prebuilt/*/bin/llvm-strip \
    /opt/homebrew/share/android-ndk/toolchains/llvm/prebuilt/*/bin/llvm-strip \
    /usr/local/share/android-ndk/toolchains/llvm/prebuilt/*/bin/llvm-strip \
    "$SDK"/ndk/*/toolchains/llvm/prebuilt/*/bin/llvm-strip 2>/dev/null | head -1) || true
[ -x "$STRIP" ] || die "no Android NDK (ANDROID_NDK_HOME)"
"$STRIP" --strip-unneeded "$D/lib/$ABI/libff7.so"
# an adaptive icon: the launcher shows the middle 72 of its 108 units, cut to its own shape
mkdir -p "$D/res/drawable-nodpi" "$D/res/mipmap-anydpi"
cp native/icon/icon.png "$D/res/drawable-nodpi/picture.png"
cat > "$D/res/mipmap-anydpi/icon.xml" <<'EOF'
<adaptive-icon xmlns:android="http://schemas.android.com/apk/res/android">
    <background><color android:color="#FFFFFF"/></background>
    <foreground><inset android:drawable="@drawable/picture" android:inset="16.67%"/></foreground>
</adaptive-icon>
EOF
# the whole screen, the part beside the camera too (28: at the short sides, 30: at any)
theme() {
    cat > "$D/res/$1/style.xml" <<EOF
<resources>
    <style name="Game" parent="@android:style/Theme.Material.NoActionBar.Fullscreen">
        <item name="android:windowBackground">@android:color/black</item>$2
    </style>
</resources>
EOF
}
theme values
theme values-v28 '
        <item name="android:windowLayoutInDisplayCutoutMode">shortEdges</item>'
theme values-v30 '
        <item name="android:windowLayoutInDisplayCutoutMode">always</item>'
# what the system keeps for a new phone: the saves and the settings, but not the quick save, which only
# this build of the game can read and which is far over the 25 MB an app may have there
cat > "$D/res/xml/backup.xml" <<'EOF'
<full-backup-content><exclude domain="file" path="quick.sav"/></full-backup-content>
EOF
cat > "$D/res/xml/extraction.xml" <<'EOF'
<data-extraction-rules>
    <cloud-backup><exclude domain="file" path="quick.sav"/></cloud-backup>
    <device-transfer><exclude domain="file" path="quick.sav"/></device-transfer>
</data-extraction-rules>
EOF
NATIVE='android:name="android.app.NativeActivity" android:exported="true"'
ICON='
            <intent-filter>
                <action android:name="android.intent.action.MAIN"/>
                <category android:name="android.intent.category.LAUNCHER"/>
            </intent-filter>'
CODE=false SETUP=
if [ $BARE = 1 ]; then
    # the icon starts LaunchActivity, which goes on to the game or to the setup. The setup has a process of its own, so that
    # the game then starts in a fresh one
    CODE=true
    SETUP="
        <activity android:name=\"com.strutb.ff7.LaunchActivity\" android:exported=\"true\">$ICON
        </activity>
        <activity android:name=\"com.strutb.ff7.SetupActivity\" android:exported=\"false\" android:process=\":setup\"
            android:theme=\"@android:style/Theme.Material.NoActionBar\" android:screenOrientation=\"fullUser\"
            android:configChanges=\"orientation|screenSize|smallestScreenSize|screenLayout|density|keyboard|keyboardHidden|navigation|uiMode|fontScale|layoutDirection|locale\"/>"
    NATIVE='android:name="com.strutb.ff7.GameActivity" android:exported="false"' ICON=
fi
cat > "$D/AndroidManifest.xml" <<EOF
<?xml version="1.0" encoding="utf-8"?>
<manifest xmlns:android="http://schemas.android.com/apk/res/android" package="com.strutb.finalfantasyvii"
    android:versionCode="${VERSION_CODE:-1}" android:versionName="${VERSION:-1.0}">
    <uses-sdk android:minSdkVersion="26" android:targetSdkVersion="35"/>
    <uses-feature android:name="android.hardware.vulkan.version" android:version="0x400003" android:required="true"/>
    <uses-feature android:name="android.hardware.touchscreen" android:required="false"/>
    <uses-feature android:name="android.hardware.gamepad" android:required="false"/>
    <uses-permission android:name="android.permission.VIBRATE"/>
    <application android:label="Final Fantasy VII" android:hasCode="$CODE" android:appCategory="game" android:isGame="true"
        android:extractNativeLibs="false" android:allowBackup="true" android:fullBackupContent="@xml/backup"
        android:dataExtractionRules="@xml/extraction" android:enableOnBackInvokedCallback="false"
        android:theme="@style/Game" android:icon="@mipmap/icon">$SETUP
        <activity $NATIVE android:launchMode="singleTask"
            android:screenOrientation="userLandscape" android:resizeableActivity="true" android:windowSoftInputMode="adjustNothing"
            android:configChanges="mcc|mnc|orientation|screenSize|smallestScreenSize|screenLayout|density|keyboard|keyboardHidden|navigation|uiMode|touchscreen|fontScale|layoutDirection|locale|colorMode">
            <meta-data android:name="android.app.lib_name" android:value="ff7"/>$ICON
        </activity>
    </application>
</manifest>
EOF
"$TOOLS/aapt2" compile --dir "$D/res" -o "$OUT/res.zip"
"$TOOLS/aapt2" link -o "$OUT/unsigned.apk" -I "$JAR" --manifest "$D/AndroidManifest.xml" "$OUT/res.zip"
data_put "$D/assets/data"
PARTS=lib
if [ $BARE = 1 ]; then
    rm -rf "$OUT/classes"
    mkdir "$OUT/classes"
    javac --release 11 -Xlint:all,-options -Werror -cp "$JAR" -d "$OUT/classes" release/android/java/com/strutb/ff7/*.java
    "$TOOLS/d8" --release --min-api 26 --lib "$JAR" --output "$D" "$OUT"/classes/com/strutb/ff7/*.class
    PARTS="classes.dex lib"
fi
[ ! -d "$D/assets" ] || PARTS="lib assets"
# shellcheck disable=SC2086
(cd "$D" && zip -q -X -D -0 -r ../unsigned.apk $PARTS)         # (as they are: both are read in the file)
rm -rf "$D/assets"
KEY=${ANDROID_KEYSTORE:-$OUT/debug.keystore}
ALIAS=${ANDROID_KEY_ALIAS:-debug}
KEYPASS=${ANDROID_KEY_PASS:-android}
export KEYPASS
[ -f "$KEY" ] || [ -n "$ANDROID_KEYSTORE" ] || keytool -genkeypair -keystore "$KEY" -storepass:env KEYPASS -keypass:env KEYPASS \
    -alias "$ALIAS" -keyalg RSA -keysize 2048 -validity 10000 -dname "CN=debug" 2>/dev/null
"$TOOLS/zipalign" -f -P 16 4 "$OUT/unsigned.apk" "$APK"
"$TOOLS/apksigner" sign --ks "$KEY" --ks-pass env:KEYPASS --ks-key-alias "$ALIAS" --key-pass env:KEYPASS "$APK"
rm -f "$OUT/unsigned.apk" "$OUT/res.zip" "$APK.idsig"
echo "packaged: $APK ($(du -sh "$APK" | cut -f1 | tr -d ' '))"
