#!/bin/sh
# Makes "Final Fantasy VII.app" for iPhone and iPad (iOS 15 and later): the game (native/build.sh) with the
# player's own data in it, as package_app.sh does for the Mac.
#
#   build/native/ios-metal/Final Fantasy VII.app                 for the Simulator (the default)
#   build/native/ios-device-metal/Final Fantasy VII.app          for a device (--device)
#   build/native/ios-device-metal/Final Fantasy VII.xcarchive    for TestFlight (--archive)
#
#   native/package_ios.sh [--device | --archive] --data DIR [--made DIR] [--no-build]
#   native/package_ios.sh --bare [--no-build]
#
#   --device       for a device. Signed with IOS_SIGN and IOS_PROFILE, or without them with a certificate and
#                  a profile found on this Mac (platform/host/ios/sign.sh); where there is none it is left
#                  unsigned, for a tool that signs it (Xcode, Sideloadly, AltStore)
#   --archive      for a device, in an archive that Xcode's Organizer opens, signs and sends to App Store
#                  Connect (open the .xcarchive, then Distribute App)
#   --bare         a release's (release/build.sh): for a device, without any of the game's data and not signed:
#                  build/native/ios-device-metal-bare
#   --data, --made, --no-build   as for package_app.sh
#   env: VERSION=1.0    the version the app says it is
#        BUILD_NUMBER=1 the build of that version: App Store Connect takes each number once
#        IOS_SIGN       the signing identity (security find-identity -v -p codesigning)
#        IOS_PROFILE    the provisioning profile for the bundle id; its entitlements sign the app
#        IOS_BUNDLE_ID  the bundle id (default com.strutb.finalfantasyvii)
#        TAG            as for build.sh
#
# Saves and settings are in the app's own Library/Application Support.
# Into the Simulator that is booted: xcrun simctl install booted "build/native/ios-metal/Final Fantasy VII.app"
set -e
CALLED=$(pwd)
cd "$(dirname "$0")/.."

die() { echo "package_ios: $*" >&2; exit 1; }
. native/platform/host/appdata.sh

DATA=$FF7_DATA
MADE=build/native/data
BUILD=1 DEVICE=0 ARCHIVE=0 BARE=0
while [ $# -gt 0 ]; do
    case $1 in
        --device) DEVICE=1; shift ;;
        --archive) DEVICE=1; ARCHIVE=1; shift ;;
        --bare) DEVICE=1; BARE=1; shift ;;
        --data) [ $# -gt 1 ] || die "--data needs a folder"; DATA=$2; shift 2 ;;
        --made) [ $# -gt 1 ] || die "--made needs a folder"; MADE=$(full "$2"); shift 2 ;;
        --no-build) BUILD=0; shift ;;
        *) die "unknown argument $1" ;;
    esac
done
export BARE
data_check
KIND=
[ $BARE = 0 ] || KIND=-bare
if [ $DEVICE = 1 ]; then
    IOS_SDK=iphoneos PLAT=iPhoneOS OUT=build/native/ios-device-metal$KIND${TAG:+-$TAG}
else
    IOS_SDK=iphonesimulator PLAT=iPhoneSimulator OUT=build/native/ios-metal${TAG:+-$TAG}
fi
export IOS_SDK
ID=${IOS_BUNDLE_ID:-com.strutb.finalfantasyvii}
APP="$OUT/Final Fantasy VII.app"
[ $BUILD = 0 ] || HOST=ios RENDER=metal native/build.sh
[ -f $OUT/ff7 ] || die "$OUT/ff7 is not there (run without --no-build)"

rm -rf "$APP"
mkdir -p "$APP"
cp $OUT/ff7 "$APP/ff7"
xcrun strip -S -x "$APP/ff7"
data_put "$APP/data"
printf 'APPL????' > "$APP/PkgInfo"
# (what Xcode writes in every app it builds: App Store Connect reads the SDK from it)
sdk() { xcrun -sdk $IOS_SDK "$1"; }
SDKV=$(sdk --show-sdk-version); SDKB=$(sdk --show-sdk-build-version)
XCV=$(xcodebuild -version | awk '/^Xcode/ { split($2, v, "."); printf "%02d%d%d", v[1], v[2], v[3] }')
XCB=$(xcodebuild -version | awk '/^Build/ { print $3 }')
TURNS="<string>UIInterfaceOrientationLandscapeRight</string><string>UIInterfaceOrientationLandscapeLeft</string>"
cat > "$APP/Info.plist" <<EOF
<?xml version="1.0" encoding="UTF-8"?>
<!DOCTYPE plist PUBLIC "-//Apple//DTD PLIST 1.0//EN" "http://www.apple.com/DTDs/PropertyList-1.0.dtd">
<plist version="1.0">
<dict>
    <key>CFBundleName</key><string>Final Fantasy VII</string>
    <key>CFBundleDisplayName</key><string>Final Fantasy VII</string>
    <key>CFBundleIdentifier</key><string>$ID</string>
    <key>CFBundleExecutable</key><string>ff7</string>
    <key>CFBundlePackageType</key><string>APPL</string>
    <key>CFBundleShortVersionString</key><string>${VERSION:-1.0}</string>
    <key>CFBundleVersion</key><string>${BUILD_NUMBER:-1}</string>
    <key>CFBundleSupportedPlatforms</key><array><string>$PLAT</string></array>
    <key>LSApplicationCategoryType</key><string>public.app-category.role-playing-games</string>
    <key>LSRequiresIPhoneOS</key><true/>
    <key>MinimumOSVersion</key><string>15.0</string>
    <key>UIDeviceFamily</key><array><integer>1</integer><integer>2</integer></array>
    <key>UIRequiredDeviceCapabilities</key><array><string>arm64</string><string>metal</string></array>
    <key>UILaunchScreen</key><dict/>
    <key>UIStatusBarHidden</key><true/>
    <key>UISupportedInterfaceOrientations</key><array>$TURNS</array>
    <key>UISupportedInterfaceOrientations~ipad</key><array>$TURNS</array>
    <key>UIRequiresFullScreen</key><true/>
    <key>UIApplicationSceneManifest</key>
    <dict><key>UIApplicationSupportsMultipleScenes</key><false/></dict>
    <key>CADisableMinimumFrameDurationOnPhone</key><true/>
    <key>ITSAppUsesNonExemptEncryption</key><false/>
    <key>BuildMachineOSBuild</key><string>$(sw_vers -buildVersion)</string>
    <key>DTCompiler</key><string>com.apple.compilers.llvm.clang.1_0</string>
    <key>DTPlatformName</key><string>$IOS_SDK</string>
    <key>DTPlatformVersion</key><string>$SDKV</string>
    <key>DTPlatformBuild</key><string>$SDKB</string>
    <key>DTSDKName</key><string>$IOS_SDK$SDKV</string>
    <key>DTSDKBuild</key><string>$SDKB</string>
    <key>DTXcode</key><string>$XCV</string>
    <key>DTXcodeBuild</key><string>$XCB</string>
    <key>GCSupportsControllerUserInteraction</key><true/>
    <key>GCSupportedGameControllers</key>
    <array><dict><key>ProfileName</key><string>ExtendedGamepad</string></dict></array>
</dict>
</plist>
EOF
# the privacy manifest: nothing is collected. The two calls Apple wants a reason for: stat, on the app's own
# files (C617.1), and mach_absolute_time, to wait for the next tick (35F9.1)
cat > "$APP/PrivacyInfo.xcprivacy" <<EOF
<?xml version="1.0" encoding="UTF-8"?>
<!DOCTYPE plist PUBLIC "-//Apple//DTD PLIST 1.0//EN" "http://www.apple.com/DTDs/PropertyList-1.0.dtd">
<plist version="1.0">
<dict>
    <key>NSPrivacyTracking</key><false/>
    <key>NSPrivacyTrackingDomains</key><array/>
    <key>NSPrivacyCollectedDataTypes</key><array/>
    <key>NSPrivacyAccessedAPITypes</key>
    <array>
        <dict>
            <key>NSPrivacyAccessedAPIType</key><string>NSPrivacyAccessedAPICategoryFileTimestamp</string>
            <key>NSPrivacyAccessedAPITypeReasons</key><array><string>C617.1</string></array>
        </dict>
        <dict>
            <key>NSPrivacyAccessedAPIType</key><string>NSPrivacyAccessedAPICategorySystemBootTime</string>
            <key>NSPrivacyAccessedAPITypeReasons</key><array><string>35F9.1</string></array>
        </dict>
    </array>
</dict>
</plist>
EOF
SET=$OUT/icon.xcassets
rm -rf "$SET"
mkdir -p "$SET/AppIcon.appiconset"
cp native/icon/icon.png "$SET/AppIcon.appiconset/icon.png"
echo '{ "images": [ { "idiom": "universal", "platform": "ios", "size": "1024x1024", "filename": "icon.png" } ], "info": { "version": 1, "author": "xcode" } }' \
    > "$SET/AppIcon.appiconset/Contents.json"
# (full paths: actool's work is done by a process that other builds share, in the folder of whichever began it)
xcrun actool "$PWD/$SET" --compile "$PWD/$APP" --platform $IOS_SDK --minimum-deployment-target 15.0 --app-icon AppIcon \
    --target-device iphone --target-device ipad --output-partial-info-plist "$PWD/$OUT/icon.plist" >/dev/null
/usr/libexec/PlistBuddy -c "Merge $OUT/icon.plist" "$APP/Info.plist" >/dev/null
rm -rf "$SET"
plutil -lint -s "$APP/Info.plist" "$APP/PrivacyInfo.xcprivacy"
SIGNED=1
if [ $BARE = 1 ]; then
    echo "packaged: $APP, without data"
    exit 0
elif [ $DEVICE = 0 ]; then
    codesign --force --sign - "$APP" 2>/dev/null || die "the app could not be signed"
elif [ -n "$IOS_SIGN" ] && [ -f "$IOS_PROFILE" ]; then
    cp "$IOS_PROFILE" "$APP/embedded.mobileprovision"
    security cms -D -i "$IOS_PROFILE" > "$OUT/profile.plist"
    /usr/libexec/PlistBuddy -x -c 'Print :Entitlements' "$OUT/profile.plist" > "$OUT/entitlements.plist"
    # (a wildcard profile's app id is TEAM.*: the signature names this app)
    TEAM=$(/usr/libexec/PlistBuddy -c 'Print :TeamIdentifier:0' "$OUT/profile.plist")
    /usr/libexec/PlistBuddy -c "Set :application-identifier $TEAM.$ID" "$OUT/entitlements.plist"
    codesign --force --sign "$IOS_SIGN" --entitlements "$OUT/entitlements.plist" "$APP"
else
    native/platform/host/ios/sign.sh "$APP" "$ID" || { [ $? = 3 ] || die "the app could not be signed"; SIGNED=0; }
fi
if [ $SIGNED = 0 ]; then
    [ $ARCHIVE = 0 ] || die "no certificate and profile for $ID on this Mac: give IOS_SIGN and IOS_PROFILE"
    echo "package_ios: not signed: a device takes it only once it is (IOS_SIGN, IOS_PROFILE)"
fi
if [ $ARCHIVE = 1 ]; then
    # (Xcode takes the team from the app's signature, and signs it again for the App Store when it is sent)
    codesign -dvv "$APP" 2> "$OUT/signature.txt"
    TEAM=$(sed -n 's/^TeamIdentifier=//p' "$OUT/signature.txt")
    WHO=$(sed -n 's/^Authority=//p' "$OUT/signature.txt" | head -1)
    case $TEAM in ''|'not set') echo "package_ios: the archive's signature names no team" >&2; exit 1 ;; esac
    grep -qx "Identifier=$ID" "$OUT/signature.txt" ||
        { echo "package_ios: the profile found is not for $ID: give IOS_SIGN and IOS_PROFILE" >&2; exit 1; }
    ARC="$OUT/Final Fantasy VII.xcarchive"
    rm -rf "$ARC"
    mkdir -p "$ARC/Products/Applications" "$ARC/dSYMs"
    ditto "$APP" "$ARC/Products/Applications/Final Fantasy VII.app"
    # (the functions' names, for crash reports. dsymutil speaks of what is missing in a
    # build without debug information)
    DSYM="$ARC/dSYMs/Final Fantasy VII.app.dSYM"
    xcrun dsymutil "$OUT/ff7" -o "$DSYM" 2> "$OUT/dsymutil.txt" || { cat "$OUT/dsymutil.txt" >&2; exit 1; }
    uuid() { xcrun dwarfdump --uuid "$1" | awk '{ print $2 }'; }
    [ -n "$(uuid "$DSYM")" ] && [ "$(uuid "$DSYM")" = "$(uuid "$APP/ff7")" ] ||
        { echo "package_ios: the symbols are not this build's" >&2; exit 1; }
    cat > "$ARC/Info.plist" <<EOF
<?xml version="1.0" encoding="UTF-8"?>
<!DOCTYPE plist PUBLIC "-//Apple//DTD PLIST 1.0//EN" "http://www.apple.com/DTDs/PropertyList-1.0.dtd">
<plist version="1.0">
<dict>
    <key>ApplicationProperties</key>
    <dict>
        <key>ApplicationPath</key><string>Applications/Final Fantasy VII.app</string>
        <key>Architectures</key><array><string>arm64</string></array>
        <key>CFBundleIdentifier</key><string>$ID</string>
        <key>CFBundleShortVersionString</key><string>${VERSION:-1.0}</string>
        <key>CFBundleVersion</key><string>${BUILD_NUMBER:-1}</string>
        <key>SigningIdentity</key><string>$WHO</string>
        <key>Team</key><string>$TEAM</string>
    </dict>
    <key>ArchiveVersion</key><integer>2</integer>
    <key>CreationDate</key><date>$(date -u +%Y-%m-%dT%H:%M:%SZ)</date>
    <key>Name</key><string>Final Fantasy VII</string>
    <key>SchemeName</key><string>Final Fantasy VII</string>
</dict>
</plist>
EOF
    plutil -lint "$ARC/Info.plist" >/dev/null
    echo "archived $ARC"
fi
echo "packaged: $APP ($(du -sh "$APP" | cut -f1 | tr -d ' '))"
