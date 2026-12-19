#!/usr/bin/env python3
"""Prevent unrequested catalog admin actions from being reenabled."""
from pathlib import Path
cat=Path("RoyalCrystal/RSRoyalCatalog.h").read_text()
home=Path("RoyalCrystal/RSRoyalHome.inc").read_text()
ui=Path("RoyalCrystal/RSRoyalUI.h").read_text()
assert 'plus.enabled=NO;organize.enabled=NO;' in cat
assert 'online.enabled=NO;online.alpha=.66;' in cat
assert 'contextMenuConfigurationForRowAtIndexPath:(NSIndexPath *)indexPath point:(CGPoint)point' in cat
assert '[tableView deselectRowAtIndexPath:indexPath animated:NO];' in cat
assert 'rs_cloud_json(@"/v1/royal-announcement",NO,' in home
assert 'button.configuration=cfg;' in home
assert 'if(rain)for(NSInteger i=0;i<(low?14:38);i++)' in ui
assert 'if(snow)for(NSInteger i=0;i<(low?14:35);i++)' in ui
print("PASS: disabled catalog controls, live announcement and weather settings")
