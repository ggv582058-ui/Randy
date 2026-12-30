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
m=sub_once(m,'#import "DMStyle.m"','#import "RSRoyalLayout37.h"\n#import "DMStyle.m"\n#import "RSRoyalUI.h"\n#import "RSRoyalScreens.h"')
m=sub_once(m,'@interface WQRootViewController : UITableViewController\n@end','@interface WQRootViewController : UITableViewController\n- (NSString *)rs_homeSignature;\n- (void)rs_installChrome;\n- (void)rs_removeChrome;\n- (void)rs_openProfile;\n- (void)rs_openLicense;\n- (void)rs_openDevice;\n- (void)rs_openEditions;\n- (void)rs_showLoginIfRequired;\n- (void)rs_startSessionWatch;\n@end')
m=sub_once(m,'@implementation WQRootViewController {','@implementation WQRootViewController {\n    UIView *_rsBottomNav;\n    UIView *_rsStatusCover;\n    UIView *_rsAtmosphere;\n    NSString *_rsHeaderSignature;\n    NSTimer *_rsSessionTimer;')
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
part=sub_once(part,'return (NSInteger)_browse.count;','return 0;')
part=sub_once(part,'self.tableView.tableFooterView = [self authorFooter];','self.tableView.tableFooterView = [UIView new];')
part=sub_once(part,'[self.navigationController setNavigationBarHidden:NO animated:animated];','[self rs_removeChrome];\n    [self.navigationController setNavigationBarHidden:NO animated:animated];')
part=sub_once(part,'[self presentPendingHealthFailure];\n    if (wq_startup_checked)', '[self rs_installChrome];\n    [self rs_startSessionWatch];\n    if(![_rsHeaderSignature isEqualToString:[self rs_homeSignature]])self.tableView.tableHeaderView=[self homeHeader];\n    __weak typeof(self) rsStartupSelf=self;\n    rs_license_request(nil,^{ typeof(self) me=rsStartupSelf; if(!me)return; [me rs_showLoginIfRequired]; if(rs_license_active()&&me.navigationController.topViewController==me){ me.tableView.tableHeaderView=[me homeHeader]; } });\n    [self presentPendingHealthFailure];\n    if (wq_startup_checked)')
part=part.replace('self.title = @"DMFILES";','self.title = @"RANDY MOD RS";',1)
# Reuse the existing home view unless a visible preference or license status changes.
part=sub_once(part, '    dm_style_table(self.tableView);\n    self.tableView.tableHeaderView = [self homeHeader];\n    [self rebuildLocations];', '    if(![_rsHeaderSignature isEqualToString:[self rs_homeSignature]]){dm_style_table(self.tableView);self.tableView.tableHeaderView=[self homeHeader];}\n    [self rebuildLocations];')
# The new login confirms the stored session before returning to the original home.

# Preserve source credits and upstream attribution in the footer. Remove only the original Telegram promotion.
part=sub_once(part,'        link(@"Telegram", @"paperplane.fill", @"https://t.me/didierxit7"),\n','')
m=before+part
# Shared decorative layer follows the app's existing navigation lifecycle.
m=sub_once(m, '    wq_pass_through_edge_effects(vc.view);', '    wq_pass_through_edge_effects(vc.view);\n    rs_attach_atmosphere(nav.view);')
# Original language selection retains its implementation and restart semantics.
lang_start=m.index('@implementation WQLanguageViewController')
lang_end=m.index('@end',lang_start)
lang=m[lang_start:lang_end]
lang=sub_once(lang, '- (NSInteger)numberOfSectionsInTableView:', """- (void)viewDidLoad
{
    [super viewDidLoad];
    self.title=rs_tr(@"Idiomas",@"Languages");self.navigationItem.largeTitleDisplayMode=UINavigationItemLargeTitleDisplayModeNever;
    dm_style_table(self.tableView);
    UIView *header=[[UIView alloc] initWithFrame:CGRectMake(0,0,MAX(self.tableView.bounds.size.width,320),120)];
    UIView *panel=rs_panel(@[rs_multiline(rs_tr(@"Elige tu idioma",@"Choose your language"),24,UIColor.whiteColor),rs_multiline(rs_tr(@"Toda la interfaz usa el idioma elegido al reiniciar. Los nombres de usuario, keys y publicaciones conservan su contenido original.",@"The entire interface uses your chosen language after restart. Usernames, keys and publications keep their original content."),13,rs_hex(0xA9D2ED))],dm_accent_color());
    panel.translatesAutoresizingMaskIntoConstraints=NO;[header addSubview:panel];
    [NSLayoutConstraint activateConstraints:@[[panel.topAnchor constraintEqualToAnchor:header.topAnchor constant:9],[panel.bottomAnchor constraintEqualToAnchor:header.bottomAnchor constant:-8],[panel.leadingAnchor constraintEqualToAnchor:header.leadingAnchor constant:18],[panel.trailingAnchor constraintEqualToAnchor:header.trailingAnchor constant:-18]]];
    CGSize fitted=[panel systemLayoutSizeFittingSize:CGSizeMake(header.frame.size.width-36,UILayoutFittingCompressedSize.height) withHorizontalFittingPriority:UILayoutPriorityRequired verticalFittingPriority:UILayoutPriorityFittingSizeLevel];
    CGRect hf=header.frame;hf.size.height=MAX(120,ceil(fitted.height+17));header.frame=hf;
    self.tableView.tableHeaderView=header;self.tableView.rowHeight=UITableViewAutomaticDimension;self.tableView.estimatedRowHeight=66;
}
- (NSString *)tableView:(UITableView *__unused)tableView titleForHeaderInSection:(NSInteger)section
{
    return section == 0 ? rs_tr(@"Preferencia del sistema",@"System preference") : rs_tr(@"Idiomas disponibles",@"Available languages");
}
- (NSInteger)numberOfSectionsInTableView:""")
lang=sub_once(lang,'    cell.contentConfiguration = c;', """    c.textProperties.font=[UIFont systemFontOfSize:17 weight:UIFontWeightSemibold];
    c.secondaryTextProperties.font=[UIFont systemFontOfSize:12 weight:UIFontWeightMedium];
    cell.tintColor=dm_accent_color();cell.contentConfiguration = c;dm_style_cell(cell);""")
m=m[:lang_start]+lang+m[lang_end:]
d=styling.read_text()
d=d.replace('0.04 green:0.52 blue:1.00','0.07 green:0.57 blue:1.00',1).replace('0.49 green:0.36 blue:1.00','0.60 green:0.35 blue:1.00',1).replace('1.00 green:0.62 blue:0.04','0.98 green:0.79 blue:0.38',1).replace('0.19 green:0.82 blue:0.35','0.08 green:0.86 blue:0.63',1).replace('0.25 green:0.78 blue:0.88','0.20 green:0.91 blue:1.00',1).replace('1.00 green:0.27 blue:0.23','0.98 green:0.20 blue:0.42',1)
# Add more accent colors (original eight indices remain stable).
d=sub_once(d,'            [UIColor colorWithRed:0.56 green:0.56 blue:0.58 alpha:1],   // grafito',"""            [UIColor colorWithRed:0.56 green:0.56 blue:0.58 alpha:1],   // grafito
            [UIColor colorWithRed:1.00 green:0.53 blue:0.14 alpha:1],
            [UIColor colorWithRed:0.72 green:0.63 blue:1.00 alpha:1],
            [UIColor colorWithRed:1.00 green:0.42 blue:0.39 alpha:1],
            [UIColor colorWithRed:0.50 green:1.00 blue:0.83 alpha:1],""")
# Original Appearance screen must not overflow when the palette grows to 12.
d=sub_once(d,'        UIStackView *stack = [[UIStackView alloc] initWithArrangedSubviews:buttons];\n        stack.axis = UILayoutConstraintAxisHorizontal;\n        stack.distribution = UIStackViewDistributionEqualSpacing;', """        NSMutableArray<UIStackView *> *rows=[NSMutableArray new];
        for(NSUInteger start=0;start<buttons.count;start+=6){
            UIStackView *row=[[UIStackView alloc] initWithArrangedSubviews:[buttons subarrayWithRange:NSMakeRange(start,MIN((NSUInteger)6,buttons.count-start))]];
            row.axis=UILayoutConstraintAxisHorizontal;row.distribution=UIStackViewDistributionEqualSpacing;[rows addObject:row];
        }
        UIStackView *stack=[[UIStackView alloc] initWithArrangedSubviews:rows];stack.axis=UILayoutConstraintAxisVertical;stack.spacing=12;""")
# Shared appearance on original Settings, Patches and other table screens.
d=sub_once(d,'@implementation DMGradientView\n','@implementation DMGradientView {\n    UIImageView *_rsBackdrop;\n}\n')
prefix, sep, rest = d.partition('@implementation DMHeroView')
assert sep
d=prefix
d=sub_once(d,'        [self dm_recolor];\n    }\n    return self;\n}\n- (void)dm_recolor\n{\n    UIColor *accent', '        _rsBackdrop=[[UIImageView alloc] initWithImage:[UIImage imageNamed:@"RSRoyalSubBG.jpg"]];\n        _rsBackdrop.frame=self.bounds; _rsBackdrop.autoresizingMask=UIViewAutoresizingFlexibleWidth|UIViewAutoresizingFlexibleHeight;\n        _rsBackdrop.contentMode=UIViewContentModeScaleAspectFill; _rsBackdrop.clipsToBounds=YES; _rsBackdrop.userInteractionEnabled=NO;\n        [self addSubview:_rsBackdrop]; [self dm_recolor];\n    }\n    return self;\n}\n- (void)dm_recolor\n{\n    _rsBackdrop.alpha=self.traitCollection.userInterfaceStyle==UIUserInterfaceStyleLight?.10:.66;\n    UIColor *accent')
d+=sep+rest
d=sub_once(d, '        c.backgroundConfiguration = bg;', '        if(c.traitCollection.userInterfaceStyle==UIUserInterfaceStyleDark){\n            bg.visualEffect=nil; bg.image=[UIImage imageNamed:@"RSRoyalSubBG.jpg"];\n            bg.imageContentMode=UIViewContentModeScaleAspectFill;\n            bg.backgroundColor=[UIColor colorWithRed:.025 green:.08 blue:.14 alpha:1];\n            bg.strokeColor=[dm_accent_color() colorWithAlphaComponent:.65];\n            bg.strokeWidth=1;bg.cornerRadius=17;\n        }\n        c.backgroundConfiguration = bg;')

b=build.read_text()
b=sub_once(b,'-framework JavaScriptCore','-framework JavaScriptCore -framework PhotosUI -framework ImageIO -framework AVKit -framework AVFoundation -framework WebKit -framework SafariServices')
b=sub_once(b,'cp Info.plist "$APP/Info.plist"','cp Info.plist "$APP/Info.plist"\ncp "$ROOT/RSRoyalHero.jpg" "$ROOT/RSRoyalSubBG.jpg" "$ROOT/RSRoyalWallpaper.jpg" "$ROOT/RSRoyalGlass.jpg" "$ROOT/RSRoyalIconSource.jpg" "$ROOT/RSImperialWallpaper.jpg" "$ROOT/RSImperialGem.jpg" "$APP/"\ncp "$ROOT"/RSBrand*.png "$APP/"\ncp "$ROOT/RSRoyalSource.json" "$APP/"')
info=root/'Info.plist'
p=plistlib.loads(info.read_bytes())
assert p['CFBundleIdentifier']=='cz.dmfiles.ios'
p['CFBundleDisplayName']='RANDY MOD RS'
p['CFBundleVersion']='161'
# Apply the common procedural backdrop instead of repeating the dragon wallpaper.
d=d.replace('UIImageView *_rsBackdrop;', 'RSRoyalBackdrop37 *_rsBackdrop;')
d=d.replace('_rsBackdrop=[[UIImageView alloc] initWithImage:[UIImage imageNamed:@"RSRoyalSubBG.jpg"]];','_rsBackdrop=[[RSRoyalBackdrop37 alloc] initWithFrame:self.bounds];')
d=d.replace('_rsBackdrop.alpha=self.traitCollection.userInterfaceStyle==UIUserInterfaceStyleLight?.10:.66;', '_rsBackdrop.alpha=1;')
d=d.replace('bg.image=[UIImage imageNamed:@"RSRoyalSubBG.jpg"];','bg.image=nil;')
shutil.copy2(kit/'RSRoyalLayout37.h',root/'RSRoyalLayout37.h')
shutil.copy2(kit/'RSRoyalLocale40.h',root/'RSRoyalLocale40.h')
shutil.copy2(kit/'RSRoyalFeather40.h',root/'RSRoyalFeather40.h')
shutil.copy2(kit/'RSRoyalSource.json',root/'RSRoyalSource.json')
for locale in (kit/'locales40').glob('*.lproj'):
    shutil.copy2(locale/'RSRoyal.strings',root/locale.name/'RSRoyal.strings')
# Apply only after all checks pass.
main.write_text(m);styling.write_text(d);build.write_text(b);info.write_bytes(plistlib.dumps(p,sort_keys=False))
shutil.copy2(kit/'RSRoyalUI.h',root/'RSRoyalUI.h')
shutil.copy2(kit/'RSRoyalScreens.h',root/'RSRoyalScreens.h')
shutil.copy2(kit/'RSRoyalSession44.h',root/'RSRoyalSession44.h')
shutil.copy2(kit/'RSRoyalCatalog.h',root/'RSRoyalCatalog.h')
for art in ('RSRoyalHero.jpg','RSRoyalSubBG.jpg','RSRoyalWallpaper.jpg','RSRoyalGlass.jpg','RSRoyalIconSource.jpg','RSImperialWallpaper.jpg','RSImperialGem.jpg'):
    shutil.copy2(kit/art,root/art)
for brand in kit.glob('RSBrand*.png'):
    shutil.copy2(brand,root/brand.name)
for name in ('AppIcon1024.png','AppIcon1024-dark.png','AppIcon1024-tinted.png'):
    shutil.copy2(kit/'AppIcon1024.png',root/'icons'/name)
print('Applied UI-only changes to WQFiles source. Build using macOS and verify on device.')

