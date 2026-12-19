#!/bin/bash
set -euo pipefail
kit="${1:-RoyalCrystal}"
out="$PWD/smoke-output"
mkdir -p "$out"
python3 RoyalCrystalDiagnostic/generate_ui_smoke.py "$kit" "$out"
app="$out/RSSmoke.app"
mkdir -p "$app"
sdk=$(xcrun --sdk iphonesimulator --show-sdk-path)
xcrun --sdk iphonesimulator clang -fobjc-arc -fmodules -arch x86_64 -mios-simulator-version-min=15.0 -isysroot "$sdk" -I "$out" -framework UIKit -framework QuartzCore -framework Security -framework ImageIO -Wno-unused-function RoyalCrystalDiagnostic/ui_smoke.m -o "$app/RSSmoke"
python3 - "$app" <<'PY'
import plistlib,sys
from pathlib import Path
p=Path(sys.argv[1])
(p/'Info.plist').write_bytes(plistlib.dumps(dict(CFBundleIdentifier='com.randymod.ui-smoke',CFBundleExecutable='RSSmoke',CFBundleName='RSSmoke',CFBundlePackageType='APPL',CFBundleVersion='1',CFBundleShortVersionString='1.0',MinimumOSVersion='15.0',UILaunchScreen={},UIDeviceFamily=[1,2])))
PY
cp "$kit"/*.jpg "$kit"/RSBrand*.png "$app/"
codesign -f -s - "$app"
xcrun simctl list devices available -j > "$out/devices.json"
device=$(python3 - "$out/devices.json" <<'PY'
import json,sys
devices=json.load(open(sys.argv[1]))['devices']
print(next(d['udid'] for runtime,group in reversed(list(devices.items())) if 'iOS' in runtime for d in group if 'iPhone' in d['name'] and d.get('isAvailable')))
PY
)
echo "Simulator: $device"
xcrun simctl boot "$device" || true
xcrun simctl bootstatus "$device" -b
xcrun simctl install "$device" "$app"
xcrun simctl launch --terminate-running-process "$device" com.randymod.ui-smoke
container=$(xcrun simctl get_app_container "$device" com.randymod.ui-smoke data)
for ((i=0;i<60;i++)); do
  if [ -f "$container/Documents/result.txt" ]; then
    cp "$container/Documents/result.txt" "$out/result.txt"
    if grep -q '^PASS ' "$out/result.txt"; then cat "$out/result.txt"; exit 0; fi
    if grep -q '^FAIL ' "$out/result.txt"; then cat "$out/result.txt"; exit 1; fi
  fi
  sleep 2
done
cat "$out/result.txt" || true
exit 1
