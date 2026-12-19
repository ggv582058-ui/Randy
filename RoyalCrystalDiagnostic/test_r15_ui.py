#!/usr/bin/env python3
from pathlib import Path
app=Path("RoyalCrystal/RSRoyalCatalog.h").read_text()
home=Path("RoyalCrystal/RSRoyalHome.inc").read_text()
screens=Path("RoyalCrystal/RSRoyalScreens.h").read_text()
ui=Path("RoyalCrystal/RSRoyalUI.h").read_text()
assert 'plus.enabled=NO;organize.enabled=NO;' in app
assert 'contextMenuConfigurationForRowAtIndexPath:(NSIndexPath *)indexPath point:(CGPoint)point' in app
assert 'Patch Studio · Online' in app and 'online.enabled=YES;' in app
assert 'rs_refreshCloudMetadata' in app and 'rs_cloud_art(published[@"id"],image,nil)' in app
assert 'noteButton.enabled=NO' in app and 'rs_editPhoto:item anchor:' not in app
assert 'checkmark.seal.fill' in app
assert 'rs_cloud_json(@"/v1/royal-announcement",NO,' in home
assert 'rs_owner_badge' in screens
assert 'gear.enabled=NO;' in ui
assert 'RSMist' in ui
print('PASS: R15 owner badge, cloud photos, remote descriptions, no photo editing, catalog disabled controls and FX')
