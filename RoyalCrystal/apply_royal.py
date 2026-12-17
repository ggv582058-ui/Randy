#!/usr/bin/env python3
"""Apply RS visual changes to the exact WQFiles revision. Does not touch patch/access engines."""
from pathlib import Path
import sys, shutil, plistlib
root=Path(sys.argv[1]).resolve()
kit=Path(__file__).resolve().parent
main=root/'main.m'; styling=root/'DMStyle.m'; build=root/'build.sh'
def sub_once(s, a, b):
    assert s.count(a)==1, f'Expected exactly one match: {a[:120]}'
    return s.replace(a,b,1)
m=main.read_text()
assert '@implementation WQRootViewController {' in m
m=sub_once(m,'#import "DMStyle.m"','#import "DMStyle.m"\n#import "RSRoyalUI.h"')
m=sub_once(m,'@implementation WQRootViewController {','@implementation WQRootViewController {\n    BOOL _rsAdvancedVisible;')
start=m.index('- (UIView *)homeHeader', m.index('@implementation WQRootViewController'))
end=m.index('// The cards and the rows open the same screens.',start)
m=m[:start]+(kit/'RSRoyalHome.inc').read_text()+m[end:]
# Move the removed home cards to the expandable existing tools list.
i=m.index('@implementation WQRootViewController')
before=m[:i]; part=m[i:]
part=sub_once(part,'NSMutableArray *explore = [NSMutableArray new];','''NSMutableArray *explore = [NSMutableArray new];
    [explore addObject:wq_row(@"appdata", @"App Data", @"square.grid.2x2.fill", UIColor.systemBlueColor)];
    [explore addObject:wq_row(@"apps", @"Apps", @"app.fill", UIColor.systemGreenColor)];
    [explore addObject:wq_row(@"cache", @"Cache Cleaner", @"sparkles", UIColor.systemOrangeColor)];''')
part=sub_once(part,'return (NSInteger)_browse.count;','return _rsAdvancedVisible ? (NSInteger)_browse.count : 0;')
part=part.replace('self.title = @"DMFILES";','self.title = @"RANDY MOD RS";',1)
# Preserve source credits and upstream attribution in the footer. Remove only the original Telegram promotion.
part=sub_once(part,'        link(@"Telegram", @"paperplane.fill", @"https://t.me/didierxit7"),\n','')
m=before+part
d=styling.read_text()
d=d.replace('0.04 green:0.52 blue:1.00','0.05 green:0.46 blue:1.00',1).replace('0.49 green:0.36 blue:1.00','0.56 green:0.31 blue:0.98',1).replace('1.00 green:0.62 blue:0.04','1.00 green:0.82 blue:0.47',1).replace('0.19 green:0.82 blue:0.35','0.13 green:0.90 blue:0.65',1).replace('0.25 green:0.78 blue:0.88','0.25 green:0.90 blue:1.00',1).replace('1.00 green:0.27 blue:0.23','0.94 green:0.17 blue:0.37',1)
b=build.read_text()
b=sub_once(b,'cp Info.plist "$APP/Info.plist"','cp Info.plist "$APP/Info.plist"\ncp "$ROOT/RSRoyalHero.jpg" "$APP/RSRoyalHero.jpg"')
info=root/'Info.plist'
p=plistlib.loads(info.read_bytes())
assert p['CFBundleIdentifier']=='cz.dmfiles.ios'
p['CFBundleDisplayName']='RANDY MOD RS'
# Apply only after all checks pass.
main.write_text(m);styling.write_text(d);build.write_text(b);info.write_bytes(plistlib.dumps(p,sort_keys=False))
shutil.copy2(kit/'RSRoyalUI.h',root/'RSRoyalUI.h')
shutil.copy2(kit/'RSRoyalHero.jpg',root/'RSRoyalHero.jpg')
for name in ('AppIcon1024.png','AppIcon1024-dark.png','AppIcon1024-tinted.png'):
    shutil.copy2(kit/'AppIcon1024.png',root/'icons'/name)
print('Applied UI-only changes to WQFiles source. Build using macOS and verify on device.')
