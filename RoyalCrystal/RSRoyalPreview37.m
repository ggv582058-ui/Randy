// Visual QA executable only. This file is never linked into the delivered IPA.
#import "RSRoyalLayout37.h"
static NSUInteger qaAccent38;
static UIColor *dm_accent_color(void){return qaAccent38?rs37_rgb(0xF5C45E):rs37_rgb(0x168DFF);}
static NSUInteger dm_accent_index(void){return qaAccent38;}
static NSString *WQLocalized(NSString *text){return text;}
static void dm_style_table(UITableView *view){view.backgroundColor=rs37_rgb(0x020D1B);}
static void dm_style_cell(UITableViewCell *cell){cell.backgroundColor=UIColor.clearColor;}
static UIImage *dm_badge_image(NSString *symbol,UIColor *color){return [[UIImage systemImageNamed:symbol]imageWithTintColor:color renderingMode:UIImageRenderingModeAlwaysOriginal];}
#import "RSRoyalUI.h"
@interface RS37PreviewController : UIViewController
@end
@implementation RS37PreviewController
- (void)viewDidLoad{
    [super viewDidLoad];self.view.backgroundColor=rs37_rgb(0x020D1B);self.overrideUserInterfaceStyle=UIUserInterfaceStyleDark;
    NSString *mode=NSProcessInfo.processInfo.arguments.lastObject;
    [NSUserDefaults.standardUserDefaults setObject:[mode isEqualToString:@"profile"]?@"ca":@"es" forKey:@"WQLanguage"];
    qaAccent38=[mode isEqualToString:@"storm-gold"]?3:0;
    rs_weather_defaults();
    for(NSString *key in @[@"RSRoyalSnow",@"RSRoyalRain",@"RSRoyalLightning",@"RSRoyalFog"])rs_set_effect(key,![mode isEqualToString:@"storm-off"]);
    rs38_apply_accent(dm_accent_color());
    RSRoyalBackdrop37 *bg=[[RSRoyalBackdrop37 alloc]initWithFrame:self.view.bounds];bg.autoresizingMask=UIViewAutoresizingFlexibleWidth|UIViewAutoresizingFlexibleHeight;[self.view addSubview:bg];
    UIScrollView *scroll=[UIScrollView new];scroll.translatesAutoresizingMaskIntoConstraints=NO;scroll.contentInsetAdjustmentBehavior=UIScrollViewContentInsetAdjustmentNever;scroll.alwaysBounceVertical=YES;[self.view addSubview:scroll];
    UIStackView *body=rs37_stack(@[],YES,14);body.translatesAutoresizingMaskIntoConstraints=NO;[scroll addSubview:body];
    [NSLayoutConstraint activateConstraints:@[[scroll.topAnchor constraintEqualToAnchor:self.view.safeAreaLayoutGuide.topAnchor],[scroll.bottomAnchor constraintEqualToAnchor:self.view.bottomAnchor],[scroll.leadingAnchor constraintEqualToAnchor:self.view.leadingAnchor],[scroll.trailingAnchor constraintEqualToAnchor:self.view.trailingAnchor],[body.topAnchor constraintEqualToAnchor:scroll.contentLayoutGuide.topAnchor constant:8],[body.leadingAnchor constraintEqualToAnchor:scroll.contentLayoutGuide.leadingAnchor constant:18],[body.trailingAnchor constraintEqualToAnchor:scroll.contentLayoutGuide.trailingAnchor constant:-18],[body.bottomAnchor constraintEqualToAnchor:scroll.contentLayoutGuide.bottomAnchor constant:-36],[body.widthAnchor constraintEqualToAnchor:scroll.frameLayoutGuide.widthAnchor constant:-36]]];
    BOOL catalog=[mode isEqualToString:@"catalog"],ios=[mode isEqualToString:@"ios"];self.title=ios?@"Información iOS":@"Royal Crystal";UINavigationBarAppearance *nav=[UINavigationBarAppearance new];[nav configureWithTransparentBackground];nav.backgroundColor=UIColor.clearColor;nav.shadowColor=UIColor.clearColor;nav.titleTextAttributes=@{NSForegroundColorAttributeName:rs37_rgb(0xFFE0A0)};self.navigationItem.standardAppearance=nav;self.navigationItem.scrollEdgeAppearance=nav;
    [body addArrangedSubview:[mode isEqualToString:@"home"]?rs37_banner(@"RANDY MOD RS",@"iPhone 16 Pro Max · iOS 27.0"):rs39_page_heading(ios?@"Información iOS":@"Perfil",@"crown.fill")];
    if([mode isEqualToString:@"news"]){
        [body addArrangedSubview:rs42_gold_panel(@[rs44_news_heading(@"Royal Crystal",rs40_translate(@"Consultar las publicaciones más recientes",@"Check the latest publications"),@"30 dic 2026"),rs37_badge(rs40_translate(@"VIDEO DEL ANUNCIO",@"ANNOUNCEMENT VIDEO"),@"play.rectangle.fill",rs37_rgb(0x75DFFF))])];
        [body addArrangedSubview:rs37_panel(@[rs44_news_heading(@"RS · ROYAL COLLECTION",rs40_translate(@"Tu membresía incluye acceso a la colección Oro",@"Your membership includes access to the Gold collection"),@"")],nil)];
    }
    if(ios)[body addArrangedSubview:rs39_system_card(@"iPhone 16 Pro Max",@"27.0")];
    [body addArrangedSubview:rs37_panel(@[rs37_text(@"RANDY MOD RS",22,rs37_rgb(0xFFE0A0)),rs37_badge(@"Licencia activa",@"checkmark.circle.fill",rs37_rgb(0x59F3B5))],nil)];
    UILabel *checkName=nil;UIImageView *checkSeal=nil;
    if([mode hasPrefix:@"profile"]){
        UILabel *user=rs37_text(@"Randy ✨",23,rs37_rgb(0xFFE0A0));
        checkName=user;checkSeal=rs37_icon(@"checkmark.seal.fill",20,rs37_rgb(0x35CFFF));
        UIImageView *portrait=[[UIImageView alloc]initWithImage:[UIImage imageNamed:@"RSRoyalHero.jpg"]];portrait.contentMode=UIViewContentModeScaleAspectFill;portrait.clipsToBounds=YES;[portrait.widthAnchor constraintEqualToConstant:96].active=YES;[portrait.heightAnchor constraintEqualToConstant:96].active=YES;
        UIButton *edit=rs_card(@"Personalizar nombre",@"Tu identidad Royal Crystal",@"pencil",dm_accent_color(),NO,nil);[edit.heightAnchor constraintEqualToConstant:76].active=YES;
        UIButton *photo=rs_card(@"Elegir foto",@"Personaliza tu membresía",@"camera.fill",dm_accent_color(),NO,nil);[photo.heightAnchor constraintEqualToConstant:76].active=YES;
        [body addArrangedSubview:rs43_membership_card(portrait,user,checkSeal,[mode isEqualToString:@"profile-admin"]?@"admin":@"vip",@[edit,photo])];
        UIStackView *roles=rs37_stack(@[rs42_key_tier(@"member",NO),rs42_key_tier(@"vip",![mode isEqualToString:@"profile-admin"]),rs42_key_tier(@"admin",[mode isEqualToString:@"profile-admin"])],NO,9);roles.distribution=UIStackViewDistributionFillEqually;[body addArrangedSubview:roles];
        [body addArrangedSubview:rs37_panel(@[rs37_text(@"Copiar mi key",14,rs37_rgb(0xFFE0A0)),rs37_text(@"•••• •••• 1234",13,rs37_rgb(0x90E8FF))],nil)];
    }
    if([mode isEqualToString:@"profile"])[body addArrangedSubview:rs42_gold_panel(@[rs37_section(@"EXCLUSIVOS ORO",@"crown.fill"),rs37_text(@"Colección VIP / Admin",16,rs37_rgb(0xFFE0A0))])];
    if(!ios){
        NSDateFormatter *date=[NSDateFormatter new];date.locale=rs40_locale();date.dateStyle=NSDateFormatterMediumStyle;date.timeStyle=NSDateFormatterShortStyle;
        NSString *example=[date stringFromDate:[NSDate dateWithTimeIntervalSince1970:1800568260]];
        UILabel *days=rs37_text([@"25" stringByAppendingString:rs40_translate(@" Días",@" Days")],40,rs37_rgb(0xFFD270)),*state=rs37_text(@"✓ Licencia activa",13,rs37_rgb(0x63F4B5)),*expiry=rs37_text([NSString stringWithFormat:rs40_translate(@"Vence: %@",@"Expires: %@"),example],12,rs37_rgb(0xB6D9E8)),*renewal=rs37_text([NSString stringWithFormat:rs40_translate(@"Volver a ingresar key: %@",@"Re-enter key: %@"),example],12,rs37_rgb(0x9DDCF5));
        [body addArrangedSubview:rs37_license_panel(days,state,expiry,renewal,@"ESTADO DE LICENCIA")];
        NSMutableArray *tiles=[NSMutableArray new];for(NSString *n in @[@"03",@"06",@"10",@"05"]){UILabel *digit=rs37_text(n,27,rs37_rgb(0xBFF4FF));digit.textAlignment=NSTextAlignmentCenter;[tiles addObject:rs37_panel(@[digit],nil)];}UIStackView *clock=rs37_stack(tiles,NO,6);clock.distribution=UIStackViewDistributionFillEqually;
        [body addArrangedSubview:rs37_panel(@[rs37_section(@"PRÓXIMA RENOVACIÓN DE KEY",@"hourglass"),clock],nil)];
    }
    if(catalog){
        [body addArrangedSubview:rs37_section(@"ELIGE TU EDICIÓN",@"square.stack.3d.up")];
        for(NSString *edition in @[@"FREE FIRE",@"FREE FIRE MAX"])[body addArrangedSubview:rs37_panel(@[rs37_text(edition,24,rs37_rgb(0xFFE0A0)),rs37_text(@"Biblioteca independiente",13,rs37_rgb(0xB6D9E8)),rs37_badge(@"Abrir catálogo  ›",@"square.stack.3d.up",rs37_rgb(0x73DEFF))],nil)];
    }else{
        [body addArrangedSubview:rs37_section(@"INFORMACIÓN DEL DISPOSITIVO",@"cpu")];
        [body addArrangedSubview:rs37_device_panel(@"iPhone 16 Pro Max",@"27.0",@"A192BF30••••••••",@"RS MOD · R40")];
        if(ios)[body addArrangedSubview:rs37_panel(@[rs37_section(@"COMPATIBILIDAD iOS",@"shippingbox"),rs37_row(@"iOS 15 – 18",@"Cumple mínimo · sin prueba",@"clock"),rs37_row(@"iOS 26",@"Cumple mínimo · sin prueba",@"clock"),rs37_row(@"iOS 27",@"Detectado · Interfaz abierta",@"checkmark.circle.fill")],nil)];
    }
    for(NSString *title in @[@"Ver licencia",@"Canjear código o key",@"Idiomas / Languages"])[body addArrangedSubview:rs37_panel(@[rs37_text(title,14,rs37_rgb(0xFFE0A0))],nil)];
    UIButton *paletteButton=rs_card(@"Control de apariencia",@"Prueba de color en vivo",@"paintpalette",dm_accent_color(),NO,nil);[paletteButton.heightAnchor constraintEqualToConstant:60].active=YES;[body addArrangedSubview:paletteButton];
    rs_attach_atmosphere(self.view);
    __weak typeof(self) weakSelf=self;
    dispatch_after(dispatch_time(DISPATCH_TIME_NOW,(int64_t)(.7*NSEC_PER_SEC)),dispatch_get_main_queue(),^{if([mode isEqualToString:@"scroll"]){[scroll layoutIfNeeded];scroll.contentOffset=CGPointMake(0,MIN(300,MAX(0,scroll.contentSize.height-scroll.bounds.size.height)));}if([mode hasPrefix:@"toast"])rs37_show_activation(weakSelf.view,[mode isEqualToString:@"toast-on"],@"Parche de prueba visual");});
    dispatch_after(dispatch_time(DISPATCH_TIME_NOW,(int64_t)(2*NSEC_PER_SEC)),dispatch_get_main_queue(),^{
        typeof(self) me=weakSelf;if(!me)return;[me.view layoutIfNeeded];NSMutableArray *bad=[NSMutableArray new],*queue=[NSMutableArray arrayWithObject:me.view];NSUInteger labels=0;
        while(queue.count){UIView *view=queue.lastObject;[queue removeLastObject];[queue addObjectsFromArray:view.subviews];if([view isKindOfClass:UILabel.class]&&!view.hidden){UILabel *l=(UILabel *)view;CGRect r=[view convertRect:view.bounds toView:me.view];labels++;if(r.size.width<1||CGRectGetMinX(r)<-1||CGRectGetMaxX(r)>me.view.bounds.size.width+1||view.hasAmbiguousLayout)[bad addObject:l.text?:@"label"];}}
        RSRoyalAtmosphere *fx=(RSRoyalAtmosphere *)[me.view viewWithTag:0x52535758];
        CALayer *first=fx.layer.sublayers.firstObject;[fx rs_sync];BOOL catalanLookupOK=![mode isEqualToString:@"profile"]||![rs40_translate(@"Tu nombre de usuario",@"Your username") isEqualToString:@"Your username"];
        BOOL adjacent=!checkName||(fabs(CGRectGetMinX(checkSeal.frame)-CGRectGetMaxX(checkName.frame)-6)<.6);
        BOOL profileRules=adjacent&&[rs40_clean_name(@"  Randy\n ") isEqualToString:@"Randy"]&&[rs40_clean_name(@"123456789012345678901234567890") isEqualToString:@"123456789012345678901234"]&&[rs40_role(@"admin") isEqualToString:@"ADMIN"]&&![rs40_role(@"standard") isEqualToString:@"ADMIN"]&&![rs40_role(@"vip") isEqualToString:@"ADMIN"];
        BOOL stable=first==fx.layer.sublayers.firstObject;
        [fx rs_environment:[NSNotification notificationWithName:UIApplicationDidEnterBackgroundNotification object:nil]];BOOL cleared=fx.layer.sublayers.count==0;
        [fx rs_environment:[NSNotification notificationWithName:UIApplicationWillEnterForegroundNotification object:nil]];
        NSMutableDictionary *counts=[NSMutableDictionary new];NSMutableArray *layers=[NSMutableArray arrayWithObject:fx.layer];NSUInteger movingFog=0;
        while(layers.count){CALayer *layer=layers.lastObject;[layers removeLastObject];[layers addObjectsFromArray:layer.sublayers?:@[]];if([layer.name hasPrefix:@"RS38"]){counts[layer.name]=@([counts[layer.name]unsignedIntegerValue]+1);if([layer.name isEqualToString:@"RS38Fog"]&&[layer animationForKey:@"RS38MistDrift"])movingFog++;}}
        UIColor *alternate=qaAccent38?rs37_rgb(0x168DFF):rs37_rgb(0xF5C45E);rs38_apply_accent(alternate);BOOL paletteUpdated=CGColorEqualToColor(paletteButton.configuration.background.strokeColor.CGColor,rs38_metal(alternate).CGColor);rs38_apply_accent(dm_accent_color());
        BOOL enabled=![mode isEqualToString:@"storm-off"],low=NSProcessInfo.processInfo.lowPowerModeEnabled;
        BOOL countsOK=[counts[@"RS38Fog"]unsignedIntegerValue]==(enabled?(low?4:8):0)&&[counts[@"RS38Rain"]unsignedIntegerValue]==(enabled?(low?14:28):0)&&[counts[@"RS38Lightning"]unsignedIntegerValue]==(enabled?(low?2:4):0)&&[counts[@"RS38Snow"]unsignedIntegerValue]==(enabled?(low?7:12):0);
        NSDictionary *report=@{@"mode":mode?:@"profile",@"profileRules":@(profileRules),@"catalanLookupOK":@(catalanLookupOK),@"labels":@(labels),@"invalidLabels":bad,@"width":@(me.view.bounds.size.width),@"weatherCounts":counts,@"weatherCountsOK":@(countsOK),@"stableOnRepeatedLayout":@(stable),@"backgroundClearsLayers":@(cleared),@"animatedFogLayers":@(movingFog),@"scrollOffset":@(scroll.contentOffset.y),@"selectedPalette":@(qaAccent38),@"paletteButtonUpdated":@(paletteUpdated)};NSData *data=[NSJSONSerialization dataWithJSONObject:report options:NSJSONWritingPrettyPrinted error:nil];NSString *dir=NSSearchPathForDirectoriesInDomains(NSDocumentDirectory,NSUserDomainMask,YES).firstObject;[data writeToFile:[dir stringByAppendingPathComponent:@"layout-QA.json"] atomically:YES];
    });
}
@end
@interface RS37PreviewApp : UIResponder <UIApplicationDelegate>
@property(nonatomic,strong) UIWindow *window;
@end
@implementation RS37PreviewApp
- (BOOL)application:(UIApplication *)app didFinishLaunchingWithOptions:(NSDictionary *)options{(void)app;(void)options;self.window=[[UIWindow alloc]initWithFrame:UIScreen.mainScreen.bounds];self.window.rootViewController=[[UINavigationController alloc]initWithRootViewController:[RS37PreviewController new]];[self.window makeKeyAndVisible];return YES;}
@end
int main(int argc,char **argv){@autoreleasepool{return UIApplicationMain(argc,argv,nil,NSStringFromClass(RS37PreviewApp.class));}}
