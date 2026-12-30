#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")"
QA_APP="$RUNNER_TEMP/RoyalVisualQA.app"
mkdir -p "$QA_APP" ../visual-qa
SDK_QA=$(xcrun --sdk iphonesimulator --show-sdk-path)
QA_ARCH=$(uname -m)
case "$QA_ARCH" in arm64|x86_64) ;; *) echo "Unsupported simulator host: $QA_ARCH" >&2; exit 1 ;; esac
xcrun --sdk iphonesimulator clang -fobjc-arc -fmodules -Wall -Wextra -Werror -Wno-unused-function -target "${QA_ARCH}-apple-ios17.0-simulator" -isysroot "$SDK_QA" -framework UIKit -framework Foundation -framework QuartzCore RSRoyalPreview37.m -o "$QA_APP/RoyalVisualQA"
cp RSRoyalHero.jpg RSRoyalGlass.jpg RSRoyalSource.json "$QA_APP/"
python3 - "$QA_APP" <<'LPROJ'
import sys,zipfile
from pathlib import Path
import shutil
localized=Path('locales40')
if localized.exists() and len(list(localized.glob('*.lproj/RSRoyal.strings')))==44:
    for catalog in localized.glob('*.lproj/RSRoyal.strings'):
        dest=Path(sys.argv[1])/catalog.parent.name;dest.mkdir(exist_ok=True);shutil.copy2(catalog,dest/catalog.name)
else:
    with zipfile.ZipFile('RSRoyalLanguages40.zip') as z:
        for entry in z.infolist():
            if entry.filename.endswith('/RSRoyal.strings'):z.extract(entry,Path(sys.argv[1]))
LPROJ
python3 - "$QA_APP/Info.plist" <<'PY'
import plistlib,sys
with open(sys.argv[1],'wb') as f:plistlib.dump(dict(CFBundleIdentifier='com.randy.RoyalVisualQA',CFBundleExecutable='RoyalVisualQA',CFBundleName='RoyalVisualQA',CFBundleVersion='1',CFBundleShortVersionString='1.0',MinimumOSVersion='17.0',CFBundleSupportedPlatforms=['iPhoneSimulator'],LSRequiresIPhoneOS=True,UIDeviceFamily=[1],UILaunchScreen={},UIUserInterfaceStyle='Dark',UISupportedInterfaceOrientations=['UIInterfaceOrientationPortrait']),f)
PY
codesign --force --sign - "$QA_APP"
xcrun simctl list devices available -j > ../visual-qa/devices.json
python3 - ../visual-qa/devices.json > ../visual-qa/selected.txt <<'PY'
import json,sys
devices=[d for values in json.load(open(sys.argv[1]))['devices'].values() for d in values if d.get('isAvailable') and 'iPhone' in d['name']]
assert devices,'No available iPhone simulator'
large=next((d for d in devices if 'Pro Max' in d['name']),devices[0])
small=next((d for d in devices if 'SE' in d['name']),next((d for d in devices if 'Pro Max' not in d['name'] and 'Plus' not in d['name']),devices[-1]))
print(large['udid']);print(small['udid'])
PY
QA_LARGE=$(sed -n '1p' ../visual-qa/selected.txt)
QA_SMALL=$(sed -n '2p' ../visual-qa/selected.txt)
for QA_SIZE in large compact; do
  if [ "$QA_SIZE" = large ]; then QA_DEVICE="$QA_LARGE"; else QA_DEVICE="$QA_SMALL"; fi
  xcrun simctl boot "$QA_DEVICE" || true
  xcrun simctl bootstatus "$QA_DEVICE" -b
  xcrun simctl status_bar "$QA_DEVICE" override --time '9:41' --batteryState charged --batteryLevel 100
  xcrun simctl install "$QA_DEVICE" "$QA_APP"
  for QA_MODE in home ios profile profile-admin news storm-gold storm-off scroll; do
    QA_DATA=$(xcrun simctl get_app_container "$QA_DEVICE" com.randy.RoyalVisualQA data)
    rm -f "$QA_DATA/Documents/layout-QA.json"
    xcrun simctl launch --terminate-running-process --console "$QA_DEVICE" com.randy.RoyalVisualQA "$QA_MODE" > "../visual-qa/R40_${QA_SIZE}_${QA_MODE}.log" 2>&1 &
    QA_CONSOLE_PID=$!
    for QA_WAIT in $(seq 1 180); do
      if [ -f "$QA_DATA/Documents/layout-QA.json" ]; then break; fi
      sleep 1
    done
    if [ ! -f "$QA_DATA/Documents/layout-QA.json" ]; then
      cat "../visual-qa/R40_${QA_SIZE}_${QA_MODE}.log"
      exit 1
    fi
    xcrun simctl io "$QA_DEVICE" screenshot "../visual-qa/R40_${QA_SIZE}_${QA_MODE}.png"
    cp "$QA_DATA/Documents/layout-QA.json" "../visual-qa/R40_${QA_SIZE}_${QA_MODE}.json"
    python3 - "../visual-qa/R40_${QA_SIZE}_${QA_MODE}.json" "$QA_MODE" <<'PY'
import json,sys
data=json.load(open(sys.argv[1]));assert data['mode']==sys.argv[2],data
assert data['labels']>10,data
assert not data['invalidLabels'],data
assert data['profileRules'],data
assert data['catalanLookupOK'],data
assert data['weatherCountsOK'],data
if data['mode']=='scroll':assert data['scrollOffset']>0,data
assert data['paletteButtonUpdated'],data
assert data['stableOnRepeatedLayout'],data
assert data['backgroundClearsLayers'],data
assert data['animatedFogLayers']>0 if data['mode']!='storm-off' else data['animatedFogLayers']==0,data
print('PASS shared UIKit layout',data['mode'],data['width'],data['labels'])
PY
    xcrun simctl terminate "$QA_DEVICE" com.randy.RoyalVisualQA
    wait "$QA_CONSOLE_PID" || true
  done
  xcrun simctl shutdown "$QA_DEVICE"
done
printf '%s\n' 'Native R38 shared UIKit and actual weather-component previews with fixed sample data. Checks cover palette, mist/rain/lightning layer counts, stable layout, all effects off and background cleanup. Full application licensing and patch operations are not exercised.' > ../visual-qa/README.txt
