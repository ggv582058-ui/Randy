// Visual QA executable only. This file is never linked into the delivered IPA.
#import "RSRoyalLayout37.h"
@interface RS37PreviewController : UIViewController
@end
@implementation RS37PreviewController
- (void)viewDidLoad{
    [super viewDidLoad];self.view.backgroundColor=rs37_rgb(0x020D1B);self.overrideUserInterfaceStyle=UIUserInterfaceStyleDark;
    NSString *mode=NSProcessInfo.processInfo.arguments.lastObject;
    RSRoyalBackdrop37 *bg=[[RSRoyalBackdrop37 alloc]initWithFrame:self.view.bounds];bg.autoresizingMask=UIViewAutoresizingFlexibleWidth|UIViewAutoresizingFlexibleHeight;[self.view addSubview:bg];
    UIScrollView *scroll=[UIScrollView new];scroll.translatesAutoresizingMaskIntoConstraints=NO;scroll.contentInsetAdjustmentBehavior=UIScrollViewContentInsetAdjustmentNever;scroll.alwaysBounceVertical=YES;[self.view addSubview:scroll];
    UIStackView *body=rs37_stack(@[],YES,14);body.translatesAutoresizingMaskIntoConstraints=NO;[scroll addSubview:body];
    [NSLayoutConstraint activateConstraints:@[[scroll.topAnchor constraintEqualToAnchor:self.view.safeAreaLayoutGuide.topAnchor],[scroll.bottomAnchor constraintEqualToAnchor:self.view.bottomAnchor],[scroll.leadingAnchor constraintEqualToAnchor:self.view.leadingAnchor],[scroll.trailingAnchor constraintEqualToAnchor:self.view.trailingAnchor],[body.topAnchor constraintEqualToAnchor:scroll.contentLayoutGuide.topAnchor constant:8],[body.leadingAnchor constraintEqualToAnchor:scroll.contentLayoutGuide.leadingAnchor constant:18],[body.trailingAnchor constraintEqualToAnchor:scroll.contentLayoutGuide.trailingAnchor constant:-18],[body.bottomAnchor constraintEqualToAnchor:scroll.contentLayoutGuide.bottomAnchor constant:-36],[body.widthAnchor constraintEqualToAnchor:scroll.frameLayoutGuide.widthAnchor constant:-36]]];
    BOOL catalog=[mode isEqualToString:@"catalog"],ios=[mode isEqualToString:@"ios"];
    [body addArrangedSubview:rs37_banner(catalog?@"RS CATÁLOGO":ios?@"Información iOS":@"Perfil",@"RANDY MOD RS · ROYAL CRYSTAL")];
    [body addArrangedSubview:rs37_panel(@[rs37_text(@"RANDY MOD RS",22,rs37_rgb(0xFFE0A0)),rs37_badge(@"Licencia activa",@"checkmark.circle.fill",rs37_rgb(0x59F3B5))],nil)];
    if(!ios){
        UILabel *days=rs37_text(@"25 Días",40,rs37_rgb(0xFFD270)),*state=rs37_text(@"✓ Licencia activa",13,rs37_rgb(0x63F4B5)),*expiry=rs37_text(@"Vence: 21 ene 2027 · 8:51 p. m.",12,rs37_rgb(0xB6D9E8)),*renewal=rs37_text(@"Volver a ingresar key: 31 dic · 8:51 p. m.",12,rs37_rgb(0x9DDCF5));
        [body addArrangedSubview:rs37_license_panel(days,state,expiry,renewal,@"ESTADO DE LICENCIA")];
        NSMutableArray *tiles=[NSMutableArray new];for(NSString *n in @[@"03",@"06",@"10",@"05"]){UILabel *digit=rs37_text(n,27,rs37_rgb(0xBFF4FF));digit.textAlignment=NSTextAlignmentCenter;[tiles addObject:rs37_panel(@[digit],nil)];}UIStackView *clock=rs37_stack(tiles,NO,6);clock.distribution=UIStackViewDistributionFillEqually;
        [body addArrangedSubview:rs37_panel(@[rs37_section(@"PRÓXIMA RENOVACIÓN DE KEY",@"hourglass"),clock],nil)];
    }
    if(catalog){
        [body addArrangedSubview:rs37_section(@"ELIGE TU EDICIÓN",@"square.stack.3d.up")];
        for(NSString *edition in @[@"FREE FIRE",@"FREE FIRE MAX"])[body addArrangedSubview:rs37_panel(@[rs37_text(edition,24,rs37_rgb(0xFFE0A0)),rs37_text(@"Biblioteca independiente",13,rs37_rgb(0xB6D9E8)),rs37_badge(@"Abrir catálogo  ›",@"square.stack.3d.up",rs37_rgb(0x73DEFF))],nil)];
    }else{
        [body addArrangedSubview:rs37_section(@"INFORMACIÓN DEL DISPOSITIVO",@"cpu")];
        [body addArrangedSubview:rs37_device_panel(@"iPhone 16 Pro Max",@"27.0",@"A192BF30••••••••",@"RS MOD · R37")];
        if(ios)[body addArrangedSubview:rs37_panel(@[rs37_section(@"COMPATIBILIDAD iOS",@"shippingbox"),rs37_row(@"iOS 15 – 18",@"Cumple mínimo · sin prueba",@"clock"),rs37_row(@"iOS 26",@"Cumple mínimo · sin prueba",@"clock"),rs37_row(@"iOS 27",@"Detectado · Interfaz abierta",@"checkmark.circle.fill")],nil)];
    }
    for(NSString *title in @[@"Ver licencia",@"Canjear código o key",@"Idiomas / Languages"])[body addArrangedSubview:rs37_panel(@[rs37_text(title,14,rs37_rgb(0xFFE0A0))],nil)];
    __weak typeof(self) weakSelf=self;
    dispatch_after(dispatch_time(DISPATCH_TIME_NOW,(int64_t)(.7*NSEC_PER_SEC)),dispatch_get_main_queue(),^{if([mode hasPrefix:@"toast"])rs37_show_activation(weakSelf.view,[mode isEqualToString:@"toast-on"],@"Parche de prueba visual");});
    dispatch_after(dispatch_time(DISPATCH_TIME_NOW,(int64_t)(2*NSEC_PER_SEC)),dispatch_get_main_queue(),^{
        typeof(self) me=weakSelf;if(!me)return;[me.view layoutIfNeeded];NSMutableArray *bad=[NSMutableArray new],*queue=[NSMutableArray arrayWithObject:me.view];NSUInteger labels=0;
        while(queue.count){UIView *view=queue.lastObject;[queue removeLastObject];[queue addObjectsFromArray:view.subviews];if([view isKindOfClass:UILabel.class]&&!view.hidden){UILabel *l=(UILabel *)view;CGRect r=[view convertRect:view.bounds toView:me.view];labels++;if(r.size.width<1||CGRectGetMinX(r)<-1||CGRectGetMaxX(r)>me.view.bounds.size.width+1||view.hasAmbiguousLayout)[bad addObject:l.text?:@"label"];}}
        NSDictionary *report=@{@"mode":mode?:@"profile",@"labels":@(labels),@"invalidLabels":bad,@"width":@(me.view.bounds.size.width)};NSData *data=[NSJSONSerialization dataWithJSONObject:report options:NSJSONWritingPrettyPrinted error:nil];NSString *dir=NSSearchPathForDirectoriesInDomains(NSDocumentDirectory,NSUserDomainMask,YES).firstObject;[data writeToFile:[dir stringByAppendingPathComponent:@"layout-QA.json"] atomically:YES];
    });
}
@end
@interface RS37PreviewApp : UIResponder <UIApplicationDelegate>
@property(nonatomic,strong) UIWindow *window;
@end
@implementation RS37PreviewApp
- (BOOL)application:(UIApplication *)app didFinishLaunchingWithOptions:(NSDictionary *)options{(void)app;(void)options;self.window=[[UIWindow alloc]initWithFrame:UIScreen.mainScreen.bounds];self.window.rootViewController=[RS37PreviewController new];[self.window makeKeyAndVisible];return YES;}
@end
int main(int argc,char **argv){@autoreleasepool{return UIApplicationMain(argc,argv,nil,NSStringFromClass(RS37PreviewApp.class));}}
