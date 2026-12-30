#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
mkdir -p saul163-work saul163-output
python3 PersonalSaul163/verify.py source
unzip -q base-title/RANDY_MOD_RS_RoyalCrystal_R44_SAUL.ipa -d saul163-work
SAUL_APP="$PWD/saul163-work/Payload/WQFiles.app"
codesign --verify --deep --strict "$SAUL_APP"
codesign -d --entitlements :- "$SAUL_APP" > saul163-work/before.plist 2>/dev/null
/usr/libexec/PlistBuddy -c 'Set :CFBundleVersion 163' "$SAUL_APP/Info.plist"
/usr/libexec/PlistBuddy -c 'Set :CFBundleDisplayName SAÚL MOD RS' "$SAUL_APP/Info.plist"
plutil -convert binary1 "$SAUL_APP/Info.plist"
codesign --force --sign - --entitlements saul163-work/before.plist "$SAUL_APP"
codesign --verify --deep --strict "$SAUL_APP"
codesign -d --entitlements :- "$SAUL_APP" > saul163-work/after.plist 2>/dev/null
(
 cd saul163-work
 zip -qry -X ../saul163-output/SAUL_MOD_RS_R44_163.ipa Payload
)
python3 PersonalSaul163/verify.py final
