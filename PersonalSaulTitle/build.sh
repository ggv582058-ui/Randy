#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
python3 PersonalSaulTitle/verify.py prepare
mkdir -p saul-title-work saul-title-output
unzip -q base-ipa/RANDY_MOD_RS_RoyalCrystal_R44_SAUL.ipa -d saul-title-work
SAUL_APP="$PWD/saul-title-work/Payload/WQFiles.app"
codesign --verify --deep --strict "$SAUL_APP"
codesign -d --entitlements :- "$SAUL_APP" > saul-title-work/before-entitlements.plist 2>/dev/null
sips -z 1024 1024 -s format png RoyalCrystal/RSRoyalIconSource.jpg --out RoyalCrystal/AppIcon1024.png >/dev/null
python3 RoyalCrystal/apply_royal.py upstream
git -C upstream diff --exit-code -- WQPatch3105.m WQPatch3105.h WQAccess.m WQAccess.h WQHotdog.m WQHotdog.h WQCore.m WQCore.h
(
  cd upstream
  WQ_SKIP_PREFLIGHT=1 WQFILES_FINAL_IPA=SAUL-title-compiled.ipa bash build.sh
)
python3 PersonalSaulTitle/verify.py compiled
unzip -q upstream/SAUL-title-compiled.ipa 'Payload/WQFiles.app/WQFiles' -d saul-title-work/recompiled
cp saul-title-work/recompiled/Payload/WQFiles.app/WQFiles "$SAUL_APP/WQFiles"
codesign --force --sign - --entitlements saul-title-work/before-entitlements.plist "$SAUL_APP"
codesign --verify --deep --strict "$SAUL_APP"
codesign -d --entitlements :- "$SAUL_APP" > saul-title-work/after-entitlements.plist 2>/dev/null
(
  cd saul-title-work
  zip -qry -X ../saul-title-output/RANDY_MOD_RS_RoyalCrystal_R44_SAUL.ipa Payload
)
unzip -tq saul-title-output/RANDY_MOD_RS_RoyalCrystal_R44_SAUL.ipa
python3 PersonalSaulTitle/verify.py final
