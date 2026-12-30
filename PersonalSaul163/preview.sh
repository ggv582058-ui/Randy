#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
QA_APP="$RUNNER_TEMP/SaulTitlePreview.app"
mkdir -p "$QA_APP"
SDK_QA=$(xcrun --sdk iphonesimulator --show-sdk-path)
QA_ARCH=$(uname -m)
xcrun --sdk iphonesimulator clang -fobjc-arc -fmodules -Wall -Wextra -Werror -Wno-unused-function -target "$QA_ARCH-apple-ios17.0-simulator" -isysroot "$SDK_QA" -I RoyalCrystal -framework UIKit -framework Foundation -framework QuartzCore PersonalSaul163/preview.m -o "$QA_APP/SaulTitlePreview"
cp saul163-work/Payload/WQFiles.app/RSRoyalHero.jpg saul163-work/Payload/WQFiles.app/RSRoyalGlass.jpg saul163-work/Payload/WQFiles.app/RSRoyalSource.json "$QA_APP/"
python3 - "$QA_APP/Info.plist" <<'PY'
import plistlib,sys
with open(sys.argv[1],'wb') as f:
 plistlib.dump(dict(CFBundleIdentifier='com.saul.TitlePreview',CFBundleExecutable='SaulTitlePreview',CFBundleName='SaulTitlePreview',CFBundleVersion='163',CFBundleShortVersionString='1.0',MinimumOSVersion='17.0',CFBundleSupportedPlatforms=['iPhoneSimulator'],LSRequiresIPhoneOS=True,UIDeviceFamily=[1],UILaunchScreen={},UIUserInterfaceStyle='Dark'),f)
PY
codesign --force --sign - "$QA_APP"
xcrun simctl list devices available -j > saul163-work/devices.json
QA_DEVICE=$(python3 - <<'PY'
import json
d=[d for v in json.load(open('saul163-work/devices.json'))['devices'].values() for d in v if d.get('isAvailable') and 'iPhone' in d['name']]
assert d
print(d[0]['udid'])
PY
)
trap 'xcrun simctl shutdown "$QA_DEVICE" >/dev/null 2>&1 || true' EXIT
xcrun simctl boot "$QA_DEVICE" || true
xcrun simctl bootstatus "$QA_DEVICE" -b
xcrun simctl install "$QA_DEVICE" "$QA_APP"
QA_DATA=$(xcrun simctl get_app_container "$QA_DEVICE" com.saul.TitlePreview data)
xcrun simctl launch --terminate-running-process "$QA_DEVICE" com.saul.TitlePreview
for QA_WAIT in $(seq 1 90); do
 if [ -f "$QA_DATA/Documents/home-title.json" ]; then break; fi
 sleep 1
done
test -f "$QA_DATA/Documents/home-title.json"
cp "$QA_DATA/Documents/home-title.json" "$QA_DATA/Documents/SAUL-home-375.png" "$QA_DATA/Documents/SAUL-home-440.png" saul163-output/
python3 - <<'PY'
import json
p=json.load(open('saul163-output/home-title.json'))
assert len(p)==2
assert all(x['title']=='SAÚL MOD RS' and x['visible'] and not x['old_title_present'] for x in p)
print('PASS actual home hero visible title at widths 375 and 440:',p)
PY
