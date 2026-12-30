#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
mkdir -p saul-output saul-work
BASE_IPA="$PWD/base-ipa/RANDY_MOD_RS_RoyalCrystal_R44_DUO_LUXE.ipa"
SAUL_ROOT="$PWD/saul-work"
SAUL_APP="$SAUL_ROOT/Payload/WQFiles.app"
export BASE_IPA SAUL_APP
python3 PersonalSaul/verify.py base
unzip -q "$BASE_IPA" -d "$SAUL_ROOT"
codesign --verify --deep --strict "$SAUL_APP"
codesign -d --entitlements :- "$SAUL_APP" > "$SAUL_ROOT/original-entitlements.plist" 2>/dev/null
xcrun swift PersonalSaul/images.swift "$PWD/PersonalSaul/Saul.jpg" "$SAUL_APP"

SAUL_CATALOG="$SAUL_ROOT/Icons.xcassets"
mkdir -p "$SAUL_CATALOG/AppIcon.appiconset"
for name in AppIcon1024.png AppIcon1024-dark.png AppIcon1024-tinted.png; do
  cp "$SAUL_APP/SaulIcon1024.png" "$SAUL_CATALOG/AppIcon.appiconset/$name"
done
rm "$SAUL_APP/SaulIcon1024.png"
python3 PersonalSaul/verify.py catalog "$SAUL_CATALOG"
xcrun actool "$SAUL_CATALOG" --compile "$SAUL_APP" --platform iphoneos \
  --minimum-deployment-target 15.0 --target-device iphone --target-device ipad \
  --app-icon AppIcon --output-partial-info-plist "$SAUL_ROOT/icon-info.plist" \
  --errors --warnings --output-format human-readable-text
python3 PersonalSaul/verify.py metadata "$SAUL_ROOT/icon-info.plist"
codesign --force --sign - --entitlements "$SAUL_ROOT/original-entitlements.plist" "$SAUL_APP"
codesign --verify --deep --strict "$SAUL_APP"
codesign -d --entitlements :- "$SAUL_APP" > "$SAUL_ROOT/final-entitlements.plist" 2>/dev/null
python3 PersonalSaul/verify.py compare
cp "$SAUL_APP/RSRoyalIconSource.jpg" saul-output/SAUL-icon-preview.jpg
cp "$SAUL_APP/RSImperialWallpaper.jpg" saul-output/SAUL-login-art-preview.jpg
cd "$SAUL_ROOT"
zip -qry -X ../saul-output/RANDY_MOD_RS_RoyalCrystal_R44_SAUL.ipa Payload
cd ..
unzip -tq saul-output/RANDY_MOD_RS_RoyalCrystal_R44_SAUL.ipa
python3 PersonalSaul/verify.py final
