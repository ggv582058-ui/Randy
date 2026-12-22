/* Independent RS profile, license and edition-selector UI. Original file tools are untouched. */
#import <Security/Security.h>
#import <ImageIO/ImageIO.h>
#import <CommonCrypto/CommonDigest.h>

static NSString *rs_tr(NSString *es, NSString *en) {
    NSString *code=[NSUserDefaults.standardUserDefaults stringForKey:WQLanguageDefaultsKey] ?: @"es";
    return [code.lowercaseString hasPrefix:@"es"] ? es : en;
}
static UILabel *rs_multiline(NSString *text, CGFloat size, UIColor *color){
    UILabel *l=rs_label(text,size,UIFontWeightMedium);l.numberOfLines=0;l.adjustsFontSizeToFitWidth=NO;l.textColor=color;return l;
}
static UIView *rs_spacer(CGFloat height){
    UIView *v=[UIView new];[v.heightAnchor constraintEqualToConstant:height].active=YES;return v;
}
static UILabel *rs_heading(NSString *text){
    return rs_multiline(text,28,UIColor.whiteColor);
}
static UIButton *rs_action(NSString *title,NSString *subtitle,NSString *symbol,UIColor *color,void(^action)(void)){
    UIButton *b=rs_card(title,subtitle,symbol,color,NO,action);[b.heightAnchor constraintEqualToConstant:65].active=YES;return b;
}
static UIImageView *rs_logo_view(CGFloat size){
    UIImageView *v=[[UIImageView alloc] initWithImage:[UIImage imageNamed:@"RSRoyalIconSource.jpg"]];
    v.contentMode=UIViewContentModeScaleAspectFill;v.clipsToBounds=YES;v.layer.cornerRadius=size*.24;v.layer.borderColor=rs_gold().CGColor;v.layer.borderWidth=1;
    [v.widthAnchor constraintEqualToConstant:size].active=YES;[v.heightAnchor constraintEqualToConstant:size].active=YES;return v;
}

@interface RSRoyalScreen : UIViewController
@property(nonatomic,strong) UIStackView *body;
@property(nonatomic,copy) void (^onAppear)(void);
- (instancetype)initWithTitle:(NSString *)title;
@end
@implementation RSRoyalScreen
- (instancetype)initWithTitle:(NSString *)title {
    if((self=[super init])){self.title=title;self.navigationItem.largeTitleDisplayMode=UINavigationItemLargeTitleDisplayModeNever;}
    return self;
}
- (void)viewDidLoad {
    [super viewDidLoad];
    self.view.backgroundColor=rs_hex(0x040E1B);
    UIImageView *bg=[[UIImageView alloc] initWithImage:[UIImage imageNamed:@"RSRoyalSubBG.jpg"]];
    bg.frame=self.view.bounds;bg.autoresizingMask=UIViewAutoresizingFlexibleWidth|UIViewAutoresizingFlexibleHeight;bg.contentMode=UIViewContentModeScaleAspectFill;bg.alpha=rs_enabled(@"RSRoyalBackground",YES)?.85:0;bg.hidden=!rs_enabled(@"RSRoyalBackground",YES);[self.view addSubview:bg];
    UIScrollView *scroll=[UIScrollView new];scroll.translatesAutoresizingMaskIntoConstraints=NO;scroll.alwaysBounceVertical=YES;scroll.keyboardDismissMode=UIScrollViewKeyboardDismissModeInteractive;[self.view addSubview:scroll];
    UIStackView *stack=rs_stack(@[],YES,13);stack.translatesAutoresizingMaskIntoConstraints=NO;[scroll addSubview:stack];self.body=stack;
    UILayoutGuide *safe=self.view.safeAreaLayoutGuide;
    [NSLayoutConstraint activateConstraints:@[
        [scroll.topAnchor constraintEqualToAnchor:safe.topAnchor],[scroll.bottomAnchor constraintEqualToAnchor:safe.bottomAnchor],
        [scroll.leadingAnchor constraintEqualToAnchor:safe.leadingAnchor],[scroll.trailingAnchor constraintEqualToAnchor:safe.trailingAnchor],
        [stack.topAnchor constraintEqualToAnchor:scroll.contentLayoutGuide.topAnchor constant:18],[stack.bottomAnchor constraintEqualToAnchor:scroll.contentLayoutGuide.bottomAnchor constant:-24],
        [stack.leadingAnchor constraintEqualToAnchor:scroll.contentLayoutGuide.leadingAnchor constant:18],[stack.trailingAnchor constraintEqualToAnchor:scroll.contentLayoutGuide.trailingAnchor constant:-18],
        [stack.widthAnchor constraintEqualToAnchor:scroll.frameLayoutGuide.widthAnchor constant:-36]
    ]];
}
- (void)viewWillAppear:(BOOL)animated { [super viewWillAppear:animated];if(self.onAppear)self.onAppear(); }
@end

// All license credentials and the random installation identifier stay in Keychain.
// No administrative tokens, embedded keys, or bypasses.
static NSMutableDictionary *rs_secure_query(NSString *account){
    return [@{(__bridge id)kSecClass:(__bridge id)kSecClassGenericPassword,(__bridge id)kSecAttrService:@"rs.royal.license.v1",(__bridge id)kSecAttrAccount:account} mutableCopy];
}
static NSString *rs_secure_get(NSString *account){
    NSMutableDictionary *q=rs_secure_query(account);q[(__bridge id)kSecReturnData]=@YES;q[(__bridge id)kSecMatchLimit]=(__bridge id)kSecMatchLimitOne;
    CFTypeRef result=NULL;OSStatus status=SecItemCopyMatching((__bridge CFDictionaryRef)q,&result);
    NSData *data=CFBridgingRelease(result);
    return status==errSecSuccess && data ? [[NSString alloc] initWithData:data encoding:NSUTF8StringEncoding] : nil;
}
static BOOL rs_secure_set(NSString *account,NSString *value){
    NSMutableDictionary *q=rs_secure_query(account);
    NSData *data=[value dataUsingEncoding:NSUTF8StringEncoding];
    if(!data){OSStatus status=SecItemDelete((__bridge CFDictionaryRef)q);return status==errSecSuccess||status==errSecItemNotFound;}
    NSDictionary *attrs=@{(__bridge id)kSecValueData:data};
    OSStatus status=SecItemUpdate((__bridge CFDictionaryRef)q,(__bridge CFDictionaryRef)attrs);
    if(status==errSecItemNotFound){
        [q addEntriesFromDictionary:attrs];q[(__bridge id)kSecAttrAccessible]=(__bridge id)kSecAttrAccessibleAfterFirstUnlockThisDeviceOnly;
        status=SecItemAdd((__bridge CFDictionaryRef)q,NULL);
    }
    return status==errSecSuccess;
}
static NSString *rs_installation_id(void){
    NSString *stored=rs_secure_get(@"installation");
    if(stored.length)return stored;
    NSString *fresh=NSUUID.UUID.UUIDString;
    return rs_secure_set(@"installation",fresh)?fresh:nil;
}
static NSString *rs_license_status = nil;
static NSTimeInterval rs_license_expiry=0;
static BOOL rs_license_verified=NO;
static BOOL rs_license_busy=NO;
static NSTimeInterval rs_license_session_expiry=0;
static BOOL rs_owner_verified=NO;
static NSString *rs_owner_name=nil;
static NSMutableArray *rs_license_waiters;
static NSString *rs_redeem_feedback;
static BOOL rs_redeem_ok;
static NSTimeInterval rs_last_session_check=0;
static void rs_clear_cached_license(void){
    for(NSString *key in @[@"session",@"sessionDeadline",@"licenseExpiry",@"licenseRole",@"licenseDisplayName"])(void)rs_secure_set(key,nil);
}
static BOOL rs_restore_cached_license(void){
    if(rs_license_verified)return YES;
    NSTimeInterval now=NSDate.date.timeIntervalSince1970;
    NSString *token=rs_secure_get(@"session");
    NSTimeInterval deadline=rs_secure_get(@"sessionDeadline").doubleValue;
    if(!token.length||deadline<=now){if(token.length||deadline>0)rs_clear_cached_license();return NO;}
    NSTimeInterval expiry=rs_secure_get(@"licenseExpiry").doubleValue;
    // R20 stored the signed session deadline but not the license expiry. Keep
    // that valid session open while the first silent server refresh fills it.
    if(expiry<=now)expiry=deadline;
    rs_license_verified=YES;rs_license_session_expiry=deadline;rs_license_expiry=expiry;
    NSString *role=rs_secure_get(@"licenseRole");NSString *name=rs_secure_get(@"licenseDisplayName");
    rs_owner_verified=[role isEqualToString:@"owner"]&&name.length;rs_owner_name=rs_owner_verified?name:nil;
    rs_license_status=rs_tr(@"Licencia activa",@"License active");
    return YES;
}
static BOOL rs_license_active(void){
    if(!rs_license_verified)(void)rs_restore_cached_license();
    NSTimeInterval now=NSDate.date.timeIntervalSince1970;
    return rs_license_verified && rs_license_expiry>now && rs_license_session_expiry>now;
}
static NSString *rs_license_days(void){
    if(!rs_license_active())return @"—";
    if(rs_license_expiry>=4102444800.0)return rs_tr(@"Sin vencimiento",@"No expiration");
    NSInteger days=(NSInteger)ceil((rs_license_expiry-NSDate.date.timeIntervalSince1970)/86400.0);
    return [NSString stringWithFormat:@"%ld",(long)MAX(days,0)];
}
static NSString *rs_license_summary(void){
    if(rs_license_busy)return rs_tr(@"Verificando…",@"Verifying…");
    if(rs_license_active()){
        NSString *days=rs_license_days();
        return rs_license_expiry>=4102444800.0?days:[NSString stringWithFormat:rs_tr(@"%@ días restantes",@"%@ days left"),days];
    }
    if(rs_license_verified)return rs_tr(@"Sesión vencida. Introduce tu key.",@"Session expired. Enter your key.");
    return rs_license_status?:rs_tr(@"Sin verificar",@"Not verified");
}
static NSString *rs_next_login(void){
    if(!rs_license_active())return rs_tr(@"Inicia sesión para ver la próxima validación.",@"Sign in to view your next validation.");
    NSDateFormatter *f=[NSDateFormatter new];f.dateStyle=NSDateFormatterMediumStyle;f.timeStyle=NSDateFormatterShortStyle;
    NSTimeInterval remaining=MAX(0,rs_license_session_expiry-NSDate.date.timeIntervalSince1970);
    NSInteger days=(NSInteger)floor(remaining/86400.0);NSInteger hours=(NSInteger)floor(fmod(remaining,86400.0)/3600.0);
    NSString *countdown=days>0?[NSString stringWithFormat:rs_tr(@"%ld d %ld h",@"%ld d %ld h"),(long)days,(long)hours]:[NSString stringWithFormat:rs_tr(@"%ld h",@"%ld h"),(long)hours];
    return [NSString stringWithFormat:rs_tr(@"Reingresar key en %@ · %@",@"Re-enter key in %@ · %@"),countdown,[f stringFromDate:[NSDate dateWithTimeIntervalSince1970:rs_license_session_expiry]]];
}
static NSString *rs_home_license_summary(void){
    if(!rs_license_active())return rs_tr(@"Ver estado",@"View status");
    NSTimeInterval remaining=MAX(0,rs_license_session_expiry-NSDate.date.timeIntervalSince1970);
    NSInteger days=(NSInteger)floor(remaining/86400.0);NSInteger hours=(NSInteger)floor(fmod(remaining,86400.0)/3600.0);
    NSString *reauth=days>0?[NSString stringWithFormat:rs_tr(@"Key %ldd %ldh",@"Key %ldd %ldh"),(long)days,(long)hours]:[NSString stringWithFormat:rs_tr(@"Key %ldh",@"Key %ldh"),(long)hours];
    NSString *daysText=rs_license_summary();
    NSScanner *scan=[NSScanner scannerWithString:daysText];NSInteger licenseDays=0;
    if([scan scanInteger:&licenseDays])return [NSString stringWithFormat:rs_tr(@"%ldd restantes · %@",@"%ldd left · %@"),(long)licenseDays,reauth];
    return [NSString stringWithFormat:@"%@ · %@",daysText,reauth];
}
static BOOL rs_is_owner(void){return rs_license_active()&&rs_owner_verified&&rs_owner_name.length;}
static UIView *rs_owner_badge(void){
    // Self-sizing native badge, no nested stack constraints in critical views.
    UIImageView *seal=[[UIImageView alloc]initWithImage:[UIImage systemImageNamed:@"checkmark.seal.fill" withConfiguration:[UIImageSymbolConfiguration configurationWithPointSize:20 weight:UIImageSymbolWeightSemibold]]];
    seal.tintColor=rs_hex(0x20ACFF);
    [seal.widthAnchor constraintEqualToConstant:23].active=YES;
    UILabel *name=rs_multiline(rs_owner_name?:@"Randy Mod RS",14,UIColor.whiteColor);
    name.font=[UIFont systemFontOfSize:14 weight:UIFontWeightBold];
    UILabel *rank=rs_multiline(@"OWNER · RS",10,rs_hex(0x71DAFF));
    UIStackView *labels=rs_stack(@[name,rank],YES,1);
    UIStackView *contents=rs_stack(@[seal,labels],NO,9);
    contents.alignment=UIStackViewAlignmentCenter;
    contents.translatesAutoresizingMaskIntoConstraints=NO;
    UIView *badge=[UIView new];
    badge.backgroundColor=rs_hex(0x072C52);
    badge.layer.cornerRadius=13;
    badge.layer.borderWidth=1.1;
    badge.layer.borderColor=rs_hex(0x38BEFF).CGColor;
    [badge addSubview:contents];
    [NSLayoutConstraint activateConstraints:@[
        [contents.leadingAnchor constraintEqualToAnchor:badge.leadingAnchor constant:12],
        [contents.trailingAnchor constraintEqualToAnchor:badge.trailingAnchor constant:-12],
        [contents.topAnchor constraintEqualToAnchor:badge.topAnchor constant:8],
        [contents.bottomAnchor constraintEqualToAnchor:badge.bottomAnchor constant:-8]
    ]];
    badge.hidden=!rs_is_owner();
    return badge;
}
static NSString *rs_license_error(NSString *code){
    NSString *c=code.lowercaseString;
    if([c isEqualToString:@"same_key"])return rs_tr(@"Esta es tu key activa. No se puede sumar a sí misma.",@"This is your current key. It cannot redeem itself.");
    if([c isEqualToString:@"already_redeemed"])return rs_tr(@"Esta key ya fue canjeada.",@"This key was already redeemed.");
    if([c isEqualToString:@"lifetime_redemption_unsupported"])return rs_tr(@"Las licencias sin vencimiento requieren soporte.",@"Contact support for lifetime licenses.");
    if([c containsString:@"device"])return rs_tr(@"Key asociada a otro dispositivo. Consulta a soporte.",@"Key is linked to another device. Contact support.");
    if([c containsString:@"expired"])return rs_tr(@"La licencia ha vencido.",@"The license has expired.");
    if([c containsString:@"revoked"]||[c containsString:@"blocked"])return rs_tr(@"Licencia bloqueada por el servidor.",@"License blocked by server.");
    if([c isEqualToString:@"invalid_session"])return rs_tr(@"Sesión caducada. Introduce tu key.",@"Session expired. Enter your key.");
    if([c containsString:@"reset"])return rs_tr(@"Sesión reiniciada. Vuelve a activar con tu key.",@"Session reset. Activate again with your key.");
    if([c containsString:@"maintenance"])return rs_tr(@"Servidor en mantenimiento.",@"Server under maintenance.");
    if([c containsString:@"rate"])return rs_tr(@"Demasiados intentos. Espera un momento.",@"Too many attempts. Try again later.");
    return rs_tr(@"No se pudo validar la licencia.",@"Could not verify license.");
}
static void rs_license_request(NSString *key, void(^finished)(void)){
    if(rs_license_busy){if(finished){if(!rs_license_waiters)rs_license_waiters=[NSMutableArray new];[rs_license_waiters addObject:[finished copy]];}return;}
    BOOL activate=key.length>0;NSString *token=rs_secure_get(@"session");
    BOOL redeem=activate&&token.length&&rs_license_active();
    if(activate){rs_redeem_feedback=nil;rs_redeem_ok=NO;}
    if(!activate&&!token.length){rs_license_verified=NO;rs_license_status=rs_tr(@"Sin activar",@"Not activated");if(finished)finished();return;}
    NSString *identifier=activate?rs_installation_id():nil;
    if(activate&&!identifier.length){rs_license_status=rs_tr(@"No se pudo guardar la identidad segura.",@"Could not save secure identity.");if(finished)finished();return;}
    NSURL *url=[NSURL URLWithString:redeem?@"https://randy-control-panel.onrender.com/v1/redeem":(activate?@"https://randy-control-panel.onrender.com/v1/activate":@"https://randy-control-panel.onrender.com/v1/session")];
    NSMutableURLRequest *request=[NSMutableURLRequest requestWithURL:url cachePolicy:NSURLRequestReloadIgnoringLocalCacheData timeoutInterval:20];
    if(activate){
        request.HTTPMethod=@"POST";[request setValue:@"application/json" forHTTPHeaderField:@"Content-Type"];
        NSDictionary *body=@{@"key":key,@"device_id":identifier,@"model":UIDevice.currentDevice.model,@"os_version":UIDevice.currentDevice.systemVersion,@"app_name":@"RANDY MOD RS",@"app_version":@"Royal Crystal R22"};
        request.HTTPBody=[NSJSONSerialization dataWithJSONObject:body options:0 error:NULL];
        if(redeem)[request setValue:[@"Bearer " stringByAppendingString:token] forHTTPHeaderField:@"Authorization"];
    }else{[request setValue:[@"Bearer " stringByAppendingString:token] forHTTPHeaderField:@"Authorization"];}
    rs_license_busy=YES;rs_license_status=rs_tr(@"Verificando…",@"Verifying…");
    NSURLSession *session=[NSURLSession sessionWithConfiguration:NSURLSessionConfiguration.ephemeralSessionConfiguration];
    [[session dataTaskWithRequest:request completionHandler:^(NSData *data,NSURLResponse *response,NSError *error){
        NSInteger code=[response isKindOfClass:NSHTTPURLResponse.class]?((NSHTTPURLResponse *)response).statusCode:0;
        id obj=data?[NSJSONSerialization JSONObjectWithData:data options:0 error:NULL]:nil;
        NSDictionary *json=[obj isKindOfClass:NSDictionary.class]?obj:@{};
        dispatch_async(dispatch_get_main_queue(), ^{
            rs_license_busy=NO;
            BOOL valid=!error&&code==200&&[json[@"active"] respondsToSelector:@selector(boolValue)]&&[json[@"active"] boolValue]&&[json[@"expires_at"] isKindOfClass:NSNumber.class]&&[json[@"expires_at"] doubleValue]>NSDate.date.timeIntervalSince1970;
            if(valid){
                NSString *newToken=[json[@"token"] isKindOfClass:NSString.class]?json[@"token"]:nil;
                if(activate&&!redeem&&(!newToken.length||!rs_secure_set(@"session",newToken))){
                    rs_license_verified=NO;rs_license_expiry=0;rs_license_status=rs_tr(@"No se pudo guardar la sesión.",@"Could not save session.");
                }else{rs_license_verified=YES;rs_owner_verified=[json[@"role"] isEqual:@"owner"]&&[json[@"verified"] boolValue]&&[json[@"display_name"] isKindOfClass:NSString.class];rs_owner_name=rs_owner_verified?[json[@"display_name"] copy]:nil;rs_license_expiry=[json[@"expires_at"] doubleValue];rs_license_session_expiry=[json[@"session_expires_at"] isKindOfClass:NSNumber.class]?MIN(rs_license_expiry,[json[@"session_expires_at"] doubleValue]):rs_license_expiry;rs_license_status=rs_tr(@"Licencia activa",@"License active");rs_last_session_check=NSDate.date.timeIntervalSince1970;(void)rs_secure_set(@"sessionDeadline",[NSString stringWithFormat:@"%.0f",rs_license_session_expiry]);(void)rs_secure_set(@"licenseExpiry",[NSString stringWithFormat:@"%.0f",rs_license_expiry]);(void)rs_secure_set(@"licenseRole",rs_owner_verified?@"owner":@"member");(void)rs_secure_set(@"licenseDisplayName",rs_owner_name);if(redeem){rs_redeem_ok=YES;NSInteger seconds=[json[@"added_seconds"] integerValue];rs_redeem_feedback=[json[@"already_redeemed"] boolValue]?rs_tr(@"Esta key ya se sumó. No se duplicaron los días.",@"This key was already added. Days were not duplicated."):[NSString stringWithFormat:rs_tr(@"Canje exitoso · %@ días restantes",@"Redeemed · %@ days remaining"),rs_license_days()];(void)seconds;}}
            }else if(redeem){
                NSString *problem=[json[@"error"] isKindOfClass:NSString.class]?json[@"error"]:@"";
                rs_redeem_feedback=error||code>=500?rs_tr(@"No se pudo confirmar el canje. Reintenta; no se duplicarán los días.",@"Could not confirm redemption. Retry safely; days will not be duplicated."):rs_license_error(problem);
                // Preserve the existing session on invalid/rejected keys. The
                // server separately verifies the current license on resume.
                if(!error&&code==401){rs_license_verified=NO;rs_license_expiry=0;rs_license_session_expiry=0;rs_license_status=rs_license_error(problem);rs_clear_cached_license();}
            }else{
                NSString *problem=[json[@"error"] isKindOfClass:NSString.class]?json[@"error"]:@"";
                BOOL rejected=!error&&(code==401||code==403);
                if(!activate&&!rejected&&(error||code>=500)&&rs_restore_cached_license()){
                    rs_license_status=rs_tr(@"Licencia activa · verificación pendiente",@"License active · verification pending");
                }else{
                    rs_license_verified=NO;rs_license_expiry=0;rs_license_session_expiry=0;
                    if(!activate&&rejected)rs_clear_cached_license();
                    rs_license_status=error||code>=500?rs_tr(@"Servidor no disponible. Reintenta.",@"Server unavailable. Try again."):rs_license_error(problem);
                }
            }
            NSArray *waiting=[rs_license_waiters copy];[rs_license_waiters removeAllObjects];
            if(finished)finished();
            for(void (^callback)(void) in waiting)callback();
        });
        [session finishTasksAndInvalidate];
    }] resume];
}

// Dark sapphire login. The original artwork is blended into the backdrop;
// all text, controls and status remain native, crisp and accessible.
@interface RSRoyalLoginArt : UIImageView
@end
@implementation RSRoyalLoginArt
- (void)layoutSubviews {
    [super layoutSubviews];if(CGRectIsEmpty(self.bounds))return;
    CAGradientLayer *fade=[CAGradientLayer layer];fade.frame=self.bounds;fade.colors=@[(id)UIColor.clearColor.CGColor,(id)UIColor.blackColor.CGColor,(id)UIColor.blackColor.CGColor,(id)UIColor.clearColor.CGColor];fade.locations=@[@0,@.065,@.72,@1];
    CAGradientLayer *sides=[CAGradientLayer layer];sides.frame=self.bounds;sides.startPoint=CGPointMake(0,.5);sides.endPoint=CGPointMake(1,.5);sides.colors=@[(id)UIColor.clearColor.CGColor,(id)UIColor.blackColor.CGColor,(id)UIColor.blackColor.CGColor,(id)UIColor.clearColor.CGColor];sides.locations=@[@0,@.075,@.925,@1];fade.mask=sides;self.layer.mask=fade;
}
@end
@interface RSRoyalLoginGlass : UIView
@end
@implementation RSRoyalLoginGlass {
    CAGradientLayer *_finish;
}
- (instancetype)initWithFrame:(CGRect)frame {
    if((self=[super initWithFrame:frame])){
        self.backgroundColor=rs_hex(0x071A2A);self.layer.cornerRadius=24;self.layer.cornerCurve=kCACornerCurveContinuous;self.clipsToBounds=YES;self.layer.borderWidth=1;self.layer.borderColor=rs_gold().CGColor;self.layer.borderWidth=1.6;
        UIImageView *glass=[[UIImageView alloc]initWithImage:rs_crystal_surface(rs_hex(0x2EA9FA),NO,2)];glass.frame=self.bounds;glass.autoresizingMask=UIViewAutoresizingFlexibleWidth|UIViewAutoresizingFlexibleHeight;glass.contentMode=UIViewContentModeScaleToFill;glass.alpha=.66;glass.userInteractionEnabled=NO;[self insertSubview:glass atIndex:0];
        _finish=[CAGradientLayer layer];_finish.colors=@[(id)rs_hex(0x183B57).CGColor,(id)rs_hex(0x071E32).CGColor,(id)rs_hex(0x061421).CGColor];_finish.locations=@[@0,@.36,@1];_finish.startPoint=CGPointMake(0,0);_finish.endPoint=CGPointMake(1,1);[self.layer insertSublayer:_finish atIndex:0];
    }return self;
}
- (void)layoutSubviews{[super layoutSubviews];_finish.frame=self.bounds;}
@end
static UIView *rs_login_glass(NSArray<UIView *> *views){
    RSRoyalLoginGlass *panel=[RSRoyalLoginGlass new];
    UIStackView *stack=rs_stack(views,YES,10);stack.translatesAutoresizingMaskIntoConstraints=NO;[panel addSubview:stack];
    [NSLayoutConstraint activateConstraints:@[[stack.topAnchor constraintEqualToAnchor:panel.topAnchor constant:14],[stack.bottomAnchor constraintEqualToAnchor:panel.bottomAnchor constant:-14],[stack.leadingAnchor constraintEqualToAnchor:panel.leadingAnchor constant:18],[stack.trailingAnchor constraintEqualToAnchor:panel.trailingAnchor constant:-18]]];return panel;
}
static UIButton *rs_imperial_gem(NSString *title,NSString *icon,void (^action)(void)){
    UIButton *b=rs_card(title,@"",icon,rs_hex(0x168DFF),YES,action);
    UIButtonConfiguration *cfg=b.configuration;UIBackgroundConfiguration *bg=cfg.background;bg.image=[UIImage imageNamed:@"RSImperialGem.jpg"];bg.strokeWidth=0;bg.cornerRadius=12;bg.backgroundColor=rs_hex(0x031021);cfg.background=bg;cfg.contentInsets=NSDirectionalEdgeInsetsMake(9,25,9,42);b.configuration=cfg;return b;
}
static UIButton *rs_login_primary(NSString *title,void (^action)(void)){
    return rs_imperial_gem(title,@"lock.fill",action);
}
static void rs_open_public_link(NSString *url){
    NSURL *u=[NSURL URLWithString:url];if(u)[UIApplication.sharedApplication openURL:u options:@{} completionHandler:nil];
}
static UIStackView *rs_imperial_socials(void){
    UIStackView *links=rs_stack(@[
        rs_social(@"TikTok",@"music.note",@"https://www.tiktok.com/@randy_zt",rs_hex(0x70EFFF)),
        rs_social(@"Instagram",@"camera.fill",@"https://www.instagram.com/rs_92.15",rs_hex(0xFF83C2)),
        rs_social(@"Discord",@"bubble.left.and.bubble.right.fill",@"https://discord.gg/SKCSUEyqD",rs_hex(0xB6B2FF)),
        rs_social(@"WhatsApp",@"phone.bubble.left.fill",@"https://chat.whatsapp.com/I9cqOEkPxs1K5VWt5bG8cd?s=cl&p=i&iam=2",rs_hex(0x51F29B)),
        rs_social(@"Telegram",@"paperplane.fill",@"https://t.me/Randy_zt1",rs_hex(0x57D9FF))
    ],NO,4);links.distribution=UIStackViewDistributionFillEqually;[links.heightAnchor constraintEqualToConstant:55].active=YES;return links;
}
static UILabel *rs_imperial_title(NSString *title,CGFloat size){
    UILabel *l=rs_label(title,size,UIFontWeightHeavy);l.font=[UIFont fontWithName:@"Georgia-Bold" size:size]?:l.font;l.textColor=rs_gold();return l;
}
static UIView *rs_imperial_divider(void){
    UIView *left=[UIView new],*right=[UIView new];left.backgroundColor=[rs_gold() colorWithAlphaComponent:.55];right.backgroundColor=left.backgroundColor;
    UIImageView *diamond=[[UIImageView alloc]initWithImage:[UIImage systemImageNamed:@"diamond.fill"]];diamond.tintColor=rs_hex(0x71DAFF);diamond.contentMode=UIViewContentModeScaleAspectFit;
    [diamond.widthAnchor constraintEqualToConstant:13].active=YES;[diamond.heightAnchor constraintEqualToConstant:13].active=YES;
    [left.heightAnchor constraintEqualToConstant:1].active=YES;[right.heightAnchor constraintEqualToConstant:1].active=YES;
    // Never activate constraints joining separate unattached views.
    // UIKit throws NSGenericException on iOS 27 if there is no common ancestor.
    UIStackView *row=rs_stack(@[left,diamond,right],NO,9);
    row.alignment=UIStackViewAlignmentCenter;
    [left.widthAnchor constraintEqualToAnchor:right.widthAnchor].active=YES;
    return row;
}
static UILabel *rs_imperial_expiry_label(void){
    UILabel *l=rs_multiline(@"",12,rs_hex(0xABD5EC));return l;
}
static NSString *rs_expiry_text(void){
    if(!rs_license_active())return rs_license_summary();
    if(rs_license_expiry>=4102444800.0)return rs_tr(@"Sin vencimiento",@"No expiration");
    NSDateFormatter *f=[NSDateFormatter new];f.locale=[NSLocale currentLocale];f.dateStyle=NSDateFormatterMediumStyle;
    return [NSString stringWithFormat:rs_tr(@"Vence: %@",@"Expires: %@"),[f stringFromDate:[NSDate dateWithTimeIntervalSince1970:rs_license_expiry]]];
}
/* Read-only branding and notice delivery. Requests never carry panel credentials. */
static NSString *const rs_cloud_origin=@"https://randy-control-panel.onrender.com";
static void rs_cloud_json(NSString *path,BOOL licensed,void(^done)(NSDictionary *result)){
    NSURL *url=[NSURL URLWithString:[rs_cloud_origin stringByAppendingString:path]];if(!url){done(nil);return;}
    NSMutableURLRequest *req=[NSMutableURLRequest requestWithURL:url cachePolicy:NSURLRequestReloadIgnoringLocalCacheData timeoutInterval:15];
    if(licensed){NSString *token=rs_secure_get(@"session");if(!rs_license_active()||!token.length){done(nil);return;}[req setValue:[@"Bearer " stringByAppendingString:token] forHTTPHeaderField:@"Authorization"];}
    [[NSURLSession.sharedSession dataTaskWithRequest:req completionHandler:^(NSData *data,NSURLResponse *response,NSError *error){
        NSDictionary *out=nil;
        if(!error&&data.length<=3*1024*1024&&[(NSHTTPURLResponse *)response statusCode]==200){id obj=[NSJSONSerialization JSONObjectWithData:data options:0 error:nil];if([obj isKindOfClass:NSDictionary.class])out=obj;}
        dispatch_async(dispatch_get_main_queue(),^{done(out);});
    }] resume];
}
static UIImage *rs_cloud_image(id value,CGFloat size){
    if(![value isKindOfClass:NSString.class]||[value length]>550000)return nil;
    NSRange comma=[value rangeOfString:@","];if(comma.location==NSNotFound)return nil;
    NSData *data=[[NSData alloc]initWithBase64EncodedString:[value substringFromIndex:comma.location+1] options:0];if(!data.length||data.length>400*1024)return nil;
    CGImageSourceRef src=CGImageSourceCreateWithData((__bridge CFDataRef)data,NULL);if(!src)return nil;
    NSDictionary *options=@{(__bridge NSString *)kCGImageSourceCreateThumbnailFromImageAlways:@YES,(__bridge NSString *)kCGImageSourceThumbnailMaxPixelSize:@(size),(__bridge NSString *)kCGImageSourceCreateThumbnailWithTransform:@YES};
    CGImageRef thumb=CGImageSourceCreateThumbnailAtIndex(src,0,(__bridge CFDictionaryRef)options);CFRelease(src);
    if(!thumb)return nil;UIImage *im=[UIImage imageWithCGImage:thumb];CGImageRelease(thumb);return im;
}
static void rs_cloud_art(NSString *key,UIImageView *view,UILabel *caption){
    __weak UIImageView *weakView=view;__weak UILabel *weakCaption=caption;
    rs_cloud_json([@"/v1/royal-artwork?key=" stringByAppendingString:key],NO,^(NSDictionary *r){
        NSDictionary *art=[r[@"artwork"] isKindOfClass:NSDictionary.class]?r[@"artwork"]:nil;
        if(!art)return;
        if([art[@"caption"] isKindOfClass:NSString.class]&&weakCaption){weakCaption.text=art[@"caption"];weakCaption.hidden=weakCaption.text.length==0;}
        id raw=art[@"photo"];dispatch_async(dispatch_get_global_queue(QOS_CLASS_UTILITY,0),^{UIImage *im=rs_cloud_image(raw,550);if(im)dispatch_async(dispatch_get_main_queue(),^{weakView.image=im;});});
    });
}
static void rs_open_news(UIViewController *host){
    if(!host)return;
    RSRoyalScreen *screen=[[RSRoyalScreen alloc]initWithTitle:rs_tr(@"Novedades RS",@"RS News")];(void)screen.view;
    UILabel *status=rs_multiline(rs_tr(@"Consultando anuncios…",@"Loading announcements…"),14,rs_hex(0xA6CFEB));[screen.body addArrangedSubview:rs_login_glass(@[status])];
    __weak RSRoyalScreen *weakScreen=screen;
    void (^refresh)(void)=^{rs_cloud_json(@"/v1/royal-announcement",NO,^(NSDictionary *result){
        RSRoyalScreen *me=weakScreen;if(!me)return;
        for(UIView *child in [me.body.arrangedSubviews copy]){[me.body removeArrangedSubview:child];[child removeFromSuperview];}
        NSDictionary *item=[result[@"announcement"] isKindOfClass:NSDictionary.class]?result[@"announcement"]:nil;
        if(!item){[me.body addArrangedSubview:rs_login_glass(@[rs_multiline(result?rs_tr(@"No hay comunicados publicados.",@"No announcements published."):rs_tr(@"No se pudieron cargar los anuncios.",@"Unable to load announcements."),15,rs_hex(0xC0D9EA))])];return;}
        NSMutableArray *parts=[NSMutableArray arrayWithObjects:rs_imperial_title(item[@"title"]?:@"RS",25),rs_imperial_divider(),rs_multiline(item[@"body"]?:@"",15,UIColor.whiteColor),nil];
        NSArray *images=[item[@"images"] isKindOfClass:NSArray.class]?item[@"images"]:@[];
        for(id raw in images){UIImageView *image=[UIImageView new];image.contentMode=UIViewContentModeScaleAspectFit;image.clipsToBounds=YES;image.layer.cornerRadius=12;image.backgroundColor=rs_hex(0x071B2B);[image.heightAnchor constraintEqualToConstant:210].active=YES;[parts addObject:image];dispatch_async(dispatch_get_global_queue(QOS_CLASS_UTILITY,0),^{UIImage *im=rs_cloud_image(raw,1100);if(im)dispatch_async(dispatch_get_main_queue(),^{image.image=im;});});}
        [me.body addArrangedSubview:rs_login_glass(parts)];
    });};
    screen.onAppear=refresh;
    if(host.navigationController&&![host isKindOfClass:NSClassFromString(@"RSRoyalLoginController")]){[host.navigationController pushViewController:screen animated:YES];}
    else{UINavigationController *nav=[[UINavigationController alloc]initWithRootViewController:screen];UIButton *close=[UIButton buttonWithConfiguration:[UIButtonConfiguration plainButtonConfiguration] primaryAction:[UIAction actionWithHandler:^(UIAction *a){(void)a;[weakScreen dismissViewControllerAnimated:YES completion:nil];}]];[close setTitle:rs_tr(@"Cerrar",@"Close") forState:UIControlStateNormal];screen.navigationItem.rightBarButtonItem=[[UIBarButtonItem alloc]initWithCustomView:close];[host presentViewController:nav animated:YES completion:nil];}
}
@interface RSRoyalRemoteCatalog : RSRoyalScreen
- (instancetype)initWithProfile:(NSString *)profile;
@end
@implementation RSRoyalRemoteCatalog {
    NSString *_profile;
}
- (instancetype)initWithProfile:(NSString *)profile{if((self=[super initWithTitle:rs_tr(@"Biblioteca online",@"Online library")]))_profile=[profile copy];return self;}
- (void)viewDidLoad{
    [super viewDidLoad];__weak typeof(self) weakSelf=self;
    [self.body addArrangedSubview:rs_imperial_title([_profile isEqual:@"max"]?@"FREE FIRE MAX":@"FREE FIRE",26)];
    [self.body addArrangedSubview:rs_multiline(rs_tr(@"Archivos publicados por RS. Descarga y guarda una copia en Archivos.",@"Files published by RS. Download and save a copy to Files."),13,rs_hex(0xBBD8E9))];
    UIStackView *list=rs_stack(@[rs_multiline(rs_tr(@"Cargando…",@"Loading…"),14,UIColor.whiteColor)],YES,10);
    [self.body addArrangedSubview:list];
    rs_cloud_json([@"/v1/catalog?profile=" stringByAppendingString:_profile],YES,^(NSDictionary *r){
        if(!weakSelf)return;
        for(UIView *v in [list.arrangedSubviews copy]){[list removeArrangedSubview:v];[v removeFromSuperview];}
        NSArray *items=[r[@"items"] isKindOfClass:NSArray.class]?r[@"items"]:@[];
        if(!items.count){[list addArrangedSubview:rs_panel(@[rs_multiline(r?rs_tr(@"No hay archivos publicados.",@"No files published."):rs_tr(@"No se pudo conectar. Comprueba tu sesión.",@"Unable to connect. Check your session."),14,UIColor.whiteColor)],dm_accent_color())];return;}
        for(NSDictionary *item in items){
            NSString *key=item[@"id"];if(![key isKindOfClass:NSString.class]||![[NSUUID alloc]initWithUUIDString:key])continue;
            UIImageView *photo=rs_logo_view(60);UILabel *caption=rs_multiline(@"",12,rs_hex(0x9FDFFF));caption.hidden=YES;
            UILabel *name=rs_multiline(item[@"name"]?:@"RS",17,UIColor.whiteColor);
            UILabel *desc=rs_multiline(item[@"description"]?:@"",13,rs_hex(0xBCD1E3));desc.hidden=!desc.text.length;
            UIStackView *head=rs_stack(@[photo,rs_stack(@[name,desc,caption],YES,5)],NO,12);head.alignment=UIStackViewAlignmentCenter;
            rs_cloud_art(key,photo,caption);
            UILabel *message=rs_multiline(@"",12,rs_hex(0x92DFFF));message.hidden=YES;
            UIButton *download=rs_action(rs_tr(@"Guardar archivo",@"Save file"),[NSString stringWithFormat:@"%.2f MB",[item[@"byte_size"] doubleValue]/1048576],@"arrow.down.circle.fill",dm_accent_color(),^{[weakSelf rs_download:item message:message];});
            [list addArrangedSubview:rs_login_glass(@[head,rs_imperial_divider(),download,message])];
        }
    });
}
- (void)rs_download:(NSDictionary *)item message:(UILabel *)message{
    NSString *token=rs_secure_get(@"session"),*key=item[@"id"],*sha=item[@"sha256"];
    if(!rs_license_active()||!token.length||![[NSUUID alloc]initWithUUIDString:key]||![sha isKindOfClass:NSString.class]||sha.length!=64)return;
    if([message.text isEqual:@"Descargando…"])return;
    message.hidden=NO;message.text=@"Descargando…";
    NSURL *url=[NSURL URLWithString:[NSString stringWithFormat:@"%@/v1/catalog/%@/download",rs_cloud_origin,key]];
    NSMutableURLRequest *req=[NSMutableURLRequest requestWithURL:url cachePolicy:NSURLRequestReloadIgnoringLocalCacheData timeoutInterval:60];
    [req setValue:[@"Bearer " stringByAppendingString:token] forHTTPHeaderField:@"Authorization"];
    __weak typeof(self) weakSelf=self;
    [[NSURLSession.sharedSession downloadTaskWithRequest:req completionHandler:^(NSURL *file,NSURLResponse *response,NSError *error){
        NSURL *saved=nil;
        if(!error&&[(NSHTTPURLResponse *)response statusCode]==200&&file){
            NSNumber *size=nil;[file getResourceValue:&size forKey:NSURLFileSizeKey error:nil];if(size.unsignedLongLongValue>0&&size.unsignedLongLongValue<=32*1024*1024){
                NSData *data=[NSData dataWithContentsOfURL:file options:NSDataReadingMappedIfSafe error:nil];unsigned char digest[CC_SHA256_DIGEST_LENGTH];CC_SHA256(data.bytes,(CC_LONG)data.length,digest);
                NSMutableString *hex=[NSMutableString new];for(int i=0;i<CC_SHA256_DIGEST_LENGTH;i++)[hex appendFormat:@"%02x",digest[i]];
                if(data.length&&[hex isEqualToString:sha]){
                    NSURL *folder=[[[NSFileManager defaultManager] URLsForDirectory:NSCachesDirectory inDomains:NSUserDomainMask] firstObject];folder=[folder URLByAppendingPathComponent:@"RSRemoteFiles" isDirectory:YES];
                    [[NSFileManager defaultManager] createDirectoryAtURL:folder withIntermediateDirectories:YES attributes:nil error:nil];
                    NSURL *dest=[folder URLByAppendingPathComponent:[key stringByAppendingPathExtension:@"3105"]];if([data writeToURL:dest options:NSDataWritingAtomic error:nil])saved=dest;
                }
            }
        }
        dispatch_async(dispatch_get_main_queue(),^{typeof(self) me=weakSelf;message.text=saved?rs_tr(@"Archivo verificado. Elige dónde guardarlo.",@"File verified. Choose where to save it."):rs_tr(@"No se pudo descargar o verificar el archivo.",@"Unable to download or verify file.");if(saved&&me&&me.view.window){UIActivityViewController *share=[[UIActivityViewController alloc]initWithActivityItems:@[saved] applicationActivities:nil];share.popoverPresentationController.sourceView=message;share.popoverPresentationController.sourceRect=message.bounds;[me presentViewController:share animated:YES completion:nil];}});
    }] resume];
}
@end
@interface RSRoyalLoginController : RSRoyalScreen
@end
@implementation RSRoyalLoginController {
    UITextField *_loginKey;
    UILabel *_loginStatus;
    UIButton *_loginSubmit;
    UIButton *_loginRetry;
    UIButton *_loginEye;
    UIActivityIndicatorView *_loginSpinner;
    BOOL _loginStarted;
    BOOL _loginClosing;
}
- (instancetype)init {
    if((self=[super initWithTitle:rs_tr(@"Acceso RS",@"RS access")])){
        self.modalPresentationStyle=UIModalPresentationFullScreen;self.modalInPresentation=YES;
    }return self;
}
- (void)viewDidLoad {
    [super viewDidLoad];self.overrideUserInterfaceStyle=UIUserInterfaceStyleDark;
    UIColor *accent=rs_hex(0x6FCEFF);__weak typeof(self) weakSelf=self;
    // Real full-screen art, while every label and action stays native.
    UIImageView *wall=[[UIImageView alloc]initWithImage:[UIImage imageNamed:@"RSImperialWallpaper.jpg"]];wall.frame=self.view.bounds;wall.autoresizingMask=UIViewAutoresizingFlexibleWidth|UIViewAutoresizingFlexibleHeight;wall.contentMode=UIViewContentModeScaleAspectFill;wall.userInteractionEnabled=NO;
    [self.view insertSubview:wall atIndex:1];self.body.spacing=10;
    UIButton *news=rs_card(rs_tr(@"Novedades",@"News"),@"",@"megaphone.fill",rs_gold(),NO,^{
        rs_open_news(weakSelf);
    });
    UIButton *lang=rs_card(rs_tr(@"ES",@"EN"),@"",@"globe",rs_gold(),NO,^{
        UIAlertController *a=[UIAlertController alertControllerWithTitle:rs_tr(@"Idioma",@"Language") message:rs_tr(@"Elige el idioma de la interfaz RS. Se aplicará al volver a abrir la app.",@"Choose the RS interface language. Reopen the app to apply.") preferredStyle:UIAlertControllerStyleAlert];
        for(NSString *code in @[@"es",@"en"]){[a addAction:[UIAlertAction actionWithTitle:[code isEqualToString:@"es"]?@"Español":@"English" style:UIAlertActionStyleDefault handler:^(UIAlertAction *x){(void)x;[NSUserDefaults.standardUserDefaults setObject:code forKey:WQLanguageDefaultsKey];}]];}
        [a addAction:[UIAlertAction actionWithTitle:rs_tr(@"Cancelar",@"Cancel") style:UIAlertActionStyleCancel handler:nil]];[weakSelf presentViewController:a animated:YES completion:nil];
    });
    [lang.widthAnchor constraintEqualToConstant:90].active=YES;[news.heightAnchor constraintEqualToConstant:40].active=YES;
    UIStackView *toolbar=rs_stack(@[news,[UIView new],lang],NO,8);[news setContentHuggingPriority:UILayoutPriorityRequired forAxis:UILayoutConstraintAxisHorizontal];[self.body addArrangedSubview:toolbar];
    UIView *hero=[UIView new];[hero.heightAnchor constraintEqualToAnchor:hero.widthAnchor multiplier:.70].active=YES;[self.body addArrangedSubview:hero];
    UILabel *brand=rs_imperial_title(@"RANDY MOD RS",30);brand.textAlignment=NSTextAlignmentCenter;
    UILabel *sub=rs_label(rs_tr(@"Acceso con licencia",@"Licensed access"),19,UIFontWeightSemibold);sub.textAlignment=NSTextAlignmentCenter;sub.font=[UIFont fontWithName:@"Georgia" size:19]?:sub.font;
    [self.body addArrangedSubview:rs_stack(@[brand,rs_imperial_divider(),sub],YES,5)];
    UIImageView *lock=[[UIImageView alloc]initWithImage:[UIImage systemImageNamed:@"lock.shield" withConfiguration:[UIImageSymbolConfiguration configurationWithPointSize:24 weight:UIImageSymbolWeightSemibold]]];lock.tintColor=rs_gold();lock.contentMode=UIViewContentModeScaleAspectFit;lock.backgroundColor=[rs_hex(0xD3AC6C) colorWithAlphaComponent:.09];lock.layer.cornerRadius=13;lock.layer.borderColor=[rs_gold() colorWithAlphaComponent:.43].CGColor;lock.layer.borderWidth=.8;[lock.widthAnchor constraintEqualToConstant:44].active=YES;[lock.heightAnchor constraintEqualToConstant:44].active=YES;
    UILabel *head=rs_label(rs_tr(@"Acceso seguro",@"Secure access"),18,UIFontWeightBold);
    UILabel *headSub=rs_multiline(rs_tr(@"Ingresa tu licencia para continuar.",@"Enter your license to continue."),13,rs_hex(0xB3CBDD));
    (void)headSub;UIStackView *top=rs_stack(@[lock,head],NO,10);top.alignment=UIStackViewAlignmentCenter;
    UILabel *fieldLabel=rs_label(rs_tr(@"KEY DE ACCESO",@"ACCESS KEY"),11,UIFontWeightSemibold);fieldLabel.textColor=rs_hex(0xB6D6EE);
    UIView *fieldFrame=[UIView new];fieldFrame.backgroundColor=rs_hex(0x071525);fieldFrame.layer.cornerRadius=15;fieldFrame.layer.borderWidth=.95;fieldFrame.layer.borderColor=[accent colorWithAlphaComponent:.6].CGColor;[fieldFrame.heightAnchor constraintEqualToConstant:59].active=YES;
    UIImageView *keyIcon=[[UIImageView alloc]initWithImage:[UIImage systemImageNamed:@"key.horizontal" withConfiguration:[UIImageSymbolConfiguration configurationWithPointSize:18 weight:UIImageSymbolWeightMedium]]];keyIcon.tintColor=rs_gold();keyIcon.contentMode=UIViewContentModeScaleAspectFit;[keyIcon.widthAnchor constraintEqualToConstant:22].active=YES;
    _loginKey=[UITextField new];_loginKey.secureTextEntry=YES;_loginKey.autocorrectionType=UITextAutocorrectionTypeNo;_loginKey.autocapitalizationType=UITextAutocapitalizationTypeNone;_loginKey.spellCheckingType=UITextSpellCheckingTypeNo;_loginKey.textColor=UIColor.whiteColor;_loginKey.font=[UIFont systemFontOfSize:15 weight:UIFontWeightMedium];_loginKey.attributedPlaceholder=[[NSAttributedString alloc]initWithString:rs_tr(@"Introduce tu key",@"Enter your key") attributes:@{NSForegroundColorAttributeName:rs_hex(0x9FBDD3)}];_loginKey.returnKeyType=UIReturnKeyGo;_loginKey.accessibilityLabel=fieldLabel.text;_loginKey.clearButtonMode=UITextFieldViewModeNever;
    [_loginKey addTarget:self action:@selector(rs_loginSubmit) forControlEvents:UIControlEventEditingDidEndOnExit];
    [_loginKey addTarget:self action:@selector(rs_loginInputChanged) forControlEvents:UIControlEventEditingChanged];
    _loginEye=[UIButton buttonWithType:UIButtonTypeSystem];[_loginEye setImage:[UIImage systemImageNamed:@"eye"] forState:UIControlStateNormal];_loginEye.tintColor=accent;_loginEye.accessibilityLabel=rs_tr(@"Mostrar key",@"Show key");[_loginEye.widthAnchor constraintEqualToConstant:44].active=YES;[_loginEye.heightAnchor constraintEqualToConstant:44].active=YES;
    [_loginEye addAction:[UIAction actionWithHandler:^(UIAction *a){(void)a;typeof(self) me=weakSelf;if(!me)return;NSString *value=me->_loginKey.text;me->_loginKey.secureTextEntry=!me->_loginKey.secureTextEntry;me->_loginKey.text=value;[me->_loginEye setImage:[UIImage systemImageNamed:me->_loginKey.secureTextEntry?@"eye":@"eye.slash"] forState:UIControlStateNormal];me->_loginEye.accessibilityLabel=me->_loginKey.secureTextEntry?rs_tr(@"Mostrar key",@"Show key"):rs_tr(@"Ocultar key",@"Hide key");}] forControlEvents:UIControlEventTouchUpInside];
    UIButton *paste=[UIButton buttonWithType:UIButtonTypeSystem];[paste setImage:[UIImage systemImageNamed:@"doc.on.clipboard"] forState:UIControlStateNormal];paste.tintColor=rs_gold();paste.accessibilityLabel=rs_tr(@"Pegar key",@"Paste key");[paste.widthAnchor constraintEqualToConstant:44].active=YES;[paste.heightAnchor constraintEqualToConstant:44].active=YES;
    [paste addAction:[UIAction actionWithHandler:^(UIAction *a){(void)a;typeof(self) me=weakSelf;if(!me||rs_license_busy)return;NSString *value=UIPasteboard.generalPasteboard.string;if(value){me->_loginKey.text=[value stringByTrimmingCharactersInSet:NSCharacterSet.whitespaceAndNewlineCharacterSet];[me rs_loginInputChanged];}}] forControlEvents:UIControlEventTouchUpInside];
    UIStackView *fieldStack=rs_stack(@[keyIcon,_loginKey,_loginEye,paste],NO,3);fieldStack.alignment=UIStackViewAlignmentCenter;fieldStack.translatesAutoresizingMaskIntoConstraints=NO;[fieldFrame addSubview:fieldStack];
    [NSLayoutConstraint activateConstraints:@[[fieldStack.leadingAnchor constraintEqualToAnchor:fieldFrame.leadingAnchor constant:13],[fieldStack.trailingAnchor constraintEqualToAnchor:fieldFrame.trailingAnchor constant:-4],[fieldStack.topAnchor constraintEqualToAnchor:fieldFrame.topAnchor],[fieldStack.bottomAnchor constraintEqualToAnchor:fieldFrame.bottomAnchor]]];
    UIView *field=fieldFrame;
    _loginSubmit=rs_login_primary(rs_tr(@"Validar licencia",@"Validate license"),^{[weakSelf rs_loginSubmit];});[_loginSubmit.heightAnchor constraintEqualToConstant:58].active=YES;
    _loginStatus=rs_multiline(@"",13,rs_hex(0xB5D9F0));
    _loginSpinner=[[UIActivityIndicatorView alloc]initWithActivityIndicatorStyle:UIActivityIndicatorViewStyleMedium];_loginSpinner.color=accent;_loginSpinner.hidesWhenStopped=YES;
    UIStackView *statusRow=rs_stack(@[_loginStatus,_loginSpinner],NO,7);statusRow.alignment=UIStackViewAlignmentCenter;statusRow.hidden=YES;
    _loginRetry=rs_card(rs_tr(@"Reintentar sesión",@"Retry session"),@"",@"arrow.clockwise",accent,NO,^{[weakSelf rs_loginRestore];});[_loginRetry.heightAnchor constraintEqualToConstant:43].active=YES;_loginRetry.hidden=YES;
    UIImageView *check=[[UIImageView alloc]initWithImage:[UIImage systemImageNamed:@"clock.badge.checkmark"]?:[UIImage systemImageNamed:@"clock"]];check.tintColor=rs_hex(0xB3DAF4);check.contentMode=UIViewContentModeScaleAspectFit;[check.widthAnchor constraintEqualToConstant:17].active=YES;
    UILabel *limit=rs_multiline(rs_tr(@"Renovación de sesión: máximo 10 días",@"Session renewal: up to 10 days"),12,rs_hex(0xB5D1E5));UIStackView *sessionRow=rs_stack(@[check,limit],NO,6);sessionRow.alignment=UIStackViewAlignmentCenter;
    [self.body addArrangedSubview:rs_login_glass(@[top,field,_loginSubmit,statusRow,_loginRetry,sessionRow])];
    UIButton *support=rs_card(rs_tr(@"Soporte",@"Support"),@"",@"paperplane.fill",accent,NO,^{rs_open_public_link(@"https://t.me/Randy_zt1");});
    UIButton *obtain=rs_card(rs_tr(@"Obtener key",@"Get key"),@"",@"key.fill",rs_gold(),NO,^{rs_open_public_link(@"https://t.me/Randy_zt1");});
    UIStackView *actions=rs_stack(@[support,obtain],NO,9);actions.distribution=UIStackViewDistributionFillEqually;[actions.heightAnchor constraintEqualToConstant:48].active=YES;
    [self.body addArrangedSubview:actions];[self.body addArrangedSubview:rs_imperial_socials()];
    [self rs_loginInputChanged];
    [NSNotificationCenter.defaultCenter addObserver:self selector:@selector(rs_loginKeyboard:) name:UIKeyboardWillChangeFrameNotification object:nil];
}
- (void)dealloc{[NSNotificationCenter.defaultCenter removeObserver:self];}
- (void)viewDidAppear:(BOOL)animated{
    [super viewDidAppear:animated];rs_attach_atmosphere(self.view);
    if(!_loginStarted){_loginStarted=YES;
        NSString *deadline=rs_secure_get(@"sessionDeadline");
        if(deadline.length&&deadline.doubleValue<=NSDate.date.timeIntervalSince1970){rs_clear_cached_license();_loginStatus.superview.hidden=NO;_loginStatus.text=rs_tr(@"Tu sesión venció. Vuelve a iniciar sesión.",@"Your session expired. Sign in again.");}
        if(rs_secure_get(@"session").length)[self rs_loginRestore];
    }
}
- (void)rs_loginInputChanged {
    NSString *key=[_loginKey.text stringByTrimmingCharactersInSet:NSCharacterSet.whitespaceAndNewlineCharacterSet];
    _loginSubmit.enabled=!rs_license_busy&&!_loginClosing&&key.length>0&&key.length<=64;
    if(!rs_license_busy){_loginStatus.superview.hidden=key.length<=64;_loginStatus.text=key.length>64?rs_tr(@"La key supera 64 caracteres.",@"The key exceeds 64 characters."):@"";_loginStatus.textColor=rs_hex(0xE5BE99);}
}
- (void)rs_loginKeyboard:(NSNotification *)notification{
    UIScrollView *scroll=(UIScrollView *)self.body.superview;if(![scroll isKindOfClass:UIScrollView.class])return;
    CGRect screenRect=[notification.userInfo[UIKeyboardFrameEndUserInfoKey] CGRectValue];CGRect local=[self.view convertRect:screenRect fromView:nil];CGFloat overlap=MAX(0,CGRectGetMaxY(self.view.bounds)-CGRectGetMinY(local)-self.view.safeAreaInsets.bottom);
    UIEdgeInsets insets=scroll.contentInset;insets.bottom=overlap;scroll.contentInset=insets;scroll.verticalScrollIndicatorInsets=insets;
    if(overlap>0&&_loginKey.isFirstResponder)[scroll scrollRectToVisible:[_loginKey convertRect:CGRectInset(_loginKey.bounds,-8,-85) toView:scroll] animated:YES];
}
- (void)rs_loginDraw {
    BOOL busy=rs_license_busy;_loginStatus.superview.hidden=NO;
    _loginKey.enabled=!busy;_loginEye.enabled=!busy;_loginRetry.enabled=!busy;
    NSString *key=[_loginKey.text stringByTrimmingCharactersInSet:NSCharacterSet.whitespaceAndNewlineCharacterSet];_loginSubmit.enabled=!busy&&!_loginClosing&&key.length>0&&key.length<=64;
    _loginRetry.hidden=busy||rs_secure_get(@"session").length==0;
    if(busy){[_loginSpinner startAnimating];_loginStatus.text=rs_tr(@"Verificando licencia…",@"Verifying license…");_loginStatus.textColor=rs_hex(0xB5D9F0);return;}
    [_loginSpinner stopAnimating];
    if(rs_license_active()){
        _loginStatus.text=rs_tr(@"Licencia verificada. Bienvenido.",@"License verified. Welcome.");_loginStatus.textColor=rs_hex(0x62E7B6);
        _loginKey.text=@"";if(!_loginClosing){_loginClosing=YES;[self dismissViewControllerAnimated:YES completion:nil];}return;
    }
    _loginStatus.text=rs_license_summary();_loginStatus.textColor=rs_hex(0xF2CA99);
}
- (void)rs_loginRestore {
    if(!rs_secure_get(@"session").length){_loginStatus.text=rs_tr(@"Introduce una key válida.",@"Enter a valid key.");return;}
    __weak typeof(self) weakSelf=self;rs_license_request(nil,^{[weakSelf rs_loginDraw];});[self rs_loginDraw];
}
- (void)rs_loginSubmit {
    if(rs_license_busy||_loginClosing)return;
    NSString *key=[_loginKey.text stringByTrimmingCharactersInSet:NSCharacterSet.whitespaceAndNewlineCharacterSet];
    if(!key.length||key.length>64){[self rs_loginInputChanged];return;}
    [_loginKey resignFirstResponder];__weak typeof(self) weakSelf=self;rs_license_request(key,^{[weakSelf rs_loginDraw];});[self rs_loginDraw];
}
@end

@interface RSRoyalLicenseController : RSRoyalScreen
@end
@implementation RSRoyalLicenseController {
    UILabel *_days;
    UILabel *_status;
    UILabel *_expiration;
    UILabel *_renewal;
    UIView *_ownerBadge;
    UILabel *_redeemMessage;
    UITextField *_field;
    UIButton *_submit;
}
- (instancetype)init{return [super initWithTitle:rs_tr(@"Mi licencia",@"My license")];}
- (void)viewDidLoad {
    [super viewDidLoad];UIColor *accent=dm_accent_color();__weak typeof(self) weakSelf=self;
    UILabel *heading=rs_imperial_title(rs_tr(@"Tu licencia RS",@"Your RS license"),27);
    [self.body addArrangedSubview:heading];
    UILabel *caption=rs_multiline(rs_tr(@"DÍAS RESTANTES",@"DAYS LEFT"),12,rs_hex(0x93D8FF));
    _days=rs_label(@"—",48,UIFontWeightHeavy);_days.textColor=rs_gold();
    _status=rs_multiline(@"",15,UIColor.whiteColor);_expiration=rs_multiline(@"",13,rs_hex(0xADC8DD));
    _renewal=rs_multiline(@"",13,rs_hex(0x6EE5FF));_ownerBadge=rs_owner_badge();
    UIImageView *brand=rs_logo_view(68);rs_cloud_art(@"brand",brand,nil);
    UILabel *brandName=rs_imperial_title(@"RANDY MOD RS",22);
    UILabel *brandSub=rs_multiline(rs_tr(@"Estado de licencia y renovación",@"License status and renewal"),12,rs_hex(0xA9D9F1));
    UIStackView *brandRow=rs_stack(@[brand,rs_stack(@[brandName,brandSub],YES,4)],NO,12);brandRow.alignment=UIStackViewAlignmentCenter;
    UIImageView *shield=[[UIImageView alloc]initWithImage:[UIImage systemImageNamed:@"checkmark.shield.fill" withConfiguration:[UIImageSymbolConfiguration configurationWithPointSize:46 weight:UIImageSymbolWeightSemibold]]];shield.tintColor=rs_gold();shield.contentMode=UIViewContentModeScaleAspectFit;[shield.widthAnchor constraintEqualToConstant:58].active=YES;
    UIStackView *statusRow=rs_stack(@[rs_stack(@[caption,_days,_status,_expiration],YES,3),shield],NO,12);statusRow.alignment=UIStackViewAlignmentCenter;
    UILabel *renewTitle=rs_label(rs_tr(@"PRÓXIMA RENOVACIÓN DE KEY",@"NEXT KEY RENEWAL"),12,UIFontWeightHeavy);renewTitle.textColor=rs_gold();
    UIView *card=rs_login_glass(@[brandRow,rs_imperial_divider(),statusRow,renewTitle,_renewal,_ownerBadge]);card.layer.borderWidth=1.7;card.layer.borderColor=rs_gold().CGColor;[self.body addArrangedSubview:card];
    UILabel *redeem=rs_heading(rs_tr(@"Canjear key",@"Redeem key"));[self.body addArrangedSubview:redeem];
    _field=[UITextField new];_field.placeholder=rs_tr(@"Introduce tu código de licencia",@"Enter your license code");_field.secureTextEntry=YES;_field.autocapitalizationType=UITextAutocapitalizationTypeNone;_field.autocorrectionType=UITextAutocorrectionTypeNo;_field.textColor=UIColor.whiteColor;_field.backgroundColor=rs_hex(0x061929);_field.layer.cornerRadius=12;_field.layer.borderColor=accent.CGColor;_field.layer.borderWidth=.7;
    UIView *pad=[[UIView alloc] initWithFrame:CGRectMake(0,0,12,1)];_field.leftView=pad;_field.leftViewMode=UITextFieldViewModeAlways;[_field.heightAnchor constraintEqualToConstant:52].active=YES;
    _submit=rs_action(rs_tr(@"Sumar días",@"Add days"),rs_tr(@"Conserva tu licencia actual",@"Keep your current license"),@"key.fill",rs_gold(),^{[weakSelf rs_redeem];});
    UILabel *hint=rs_multiline(rs_tr(@"Los días disponibles de otra key se suman una sola vez. Conserva tu key actual para volver a iniciar sesión.",@"Remaining time from another key is added once. Keep your current key to sign in again."),13,rs_hex(0xA5BBD0));
    _redeemMessage=rs_multiline(@"",14,rs_gold());_redeemMessage.hidden=YES;
    [self.body addArrangedSubview:rs_login_glass(@[_field,_submit,hint,_redeemMessage])];
    [self.body addArrangedSubview:rs_action(rs_tr(@"Actualizar estado",@"Refresh status"),rs_tr(@"Consultar al servidor",@"Check with server"),@"arrow.clockwise",accent,^{[weakSelf rs_refresh];})];
    [self.body addArrangedSubview:rs_action(rs_tr(@"Cambiar key / cerrar sesión",@"Change key / sign out"),rs_tr(@"No elimina tu licencia",@"Does not delete your license"),@"rectangle.portrait.and.arrow.right",accent,^{
        typeof(self) me=weakSelf;if(!me||rs_license_busy)return;
        UIAlertController *a=[UIAlertController alertControllerWithTitle:rs_tr(@"Cerrar sesión",@"Sign out") message:rs_tr(@"Conserva tu key actual. Podrás iniciar sesión con otra licencia.",@"Keep your current key. You can sign in with another license.") preferredStyle:UIAlertControllerStyleAlert];
        [a addAction:[UIAlertAction actionWithTitle:rs_tr(@"Cancelar",@"Cancel") style:UIAlertActionStyleCancel handler:nil]];
        [a addAction:[UIAlertAction actionWithTitle:rs_tr(@"Cerrar sesión",@"Sign out") style:UIAlertActionStyleDestructive handler:^(UIAlertAction *x){(void)x;rs_license_verified=NO;rs_license_expiry=0;rs_license_session_expiry=0;rs_owner_verified=NO;rs_owner_name=nil;rs_clear_cached_license();[weakSelf.navigationController popToRootViewControllerAnimated:NO];}]];
        [me presentViewController:a animated:YES completion:nil];
    })];
    [self rs_draw];
}
- (void)viewDidAppear:(BOOL)animated{[super viewDidAppear:animated];[self rs_refresh];}
- (void)rs_draw {
    _days.text=rs_license_days();_status.text=rs_license_summary();_submit.enabled=!rs_license_busy&&!rs_is_owner();_renewal.text=rs_next_login();_ownerBadge.hidden=!rs_is_owner();
    if(rs_license_verified&&rs_license_expiry<4102444800.0){
        NSDateFormatter *formatter=[NSDateFormatter new];formatter.dateStyle=NSDateFormatterMediumStyle;formatter.timeStyle=NSDateFormatterShortStyle;
        _expiration.text=[NSString stringWithFormat:rs_tr(@"Vence: %@",@"Expires: %@"),[formatter stringFromDate:[NSDate dateWithTimeIntervalSince1970:rs_license_expiry]]];
    }else _expiration.text=rs_license_verified?rs_tr(@"Verificada por RS",@"Verified by RS"):rs_tr(@"Pendiente de validación",@"Awaiting verification");
}
- (void)rs_refresh{
    __weak typeof(self) weakSelf=self;
    rs_license_request(nil,^{[weakSelf rs_draw];});[self rs_draw];
}
- (void)rs_redeem{
    if(rs_license_busy)return;
    NSString *code=[_field.text stringByTrimmingCharactersInSet:NSCharacterSet.whitespaceAndNewlineCharacterSet];
    if(!code.length||code.length>64){_status.text=rs_tr(@"Introduce una key válida (máx. 64 caracteres).",@"Enter a valid key (max 64 characters).");return;}
    if(!rs_license_active()){_redeemMessage.hidden=NO;_redeemMessage.text=rs_tr(@"Inicia sesión con tu key actual antes de sumar días.",@"Sign in with your current key before adding days.");return;}
    [_field resignFirstResponder];_redeemMessage.hidden=NO;_redeemMessage.text=rs_tr(@"Canjeando…",@"Redeeming…");__weak typeof(self) weakSelf=self;rs_license_request(code,^{typeof(self) me=weakSelf;if(!me)return;if(rs_redeem_ok)me->_field.text=@"";me->_redeemMessage.hidden=NO;me->_redeemMessage.text=rs_redeem_feedback?:rs_license_summary();me->_redeemMessage.textColor=rs_redeem_ok?rs_hex(0x69E5B5):rs_gold();[me rs_draw];});[self rs_draw];
}
@end

static RSRoyalScreen *rs_device_screen(NSString *device){
    RSRoyalScreen *screen=[[RSRoyalScreen alloc] initWithTitle:rs_tr(@"Versiones iOS",@"iOS information")];
    (void)screen.view;UIColor *accent=dm_accent_color();
    NSString *version=UIDevice.currentDevice.systemVersion;
    NSString *name=[[device componentsSeparatedByString:@" ("] firstObject]?:UIDevice.currentDevice.model;
    NSString *idfv=UIDevice.currentDevice.identifierForVendor.UUIDString?:rs_tr(@"No disponible",@"Unavailable");
    NSString *ipe=NSBundle.mainBundle.infoDictionary[@"CFBundleShortVersionString"]?:@"—";
    UILabel *top=rs_multiline(rs_tr(@"SISTEMA DETECTADO",@"DETECTED SYSTEM"),12,rs_hex(0x94D7FF));
    UILabel *big=rs_label([@"iOS " stringByAppendingString:version],43,UIFontWeightHeavy);
    big.textColor=rs_hex(0xBCEEFF);
    big.layer.shadowColor=rs_hex(0x3DB8FF).CGColor;big.layer.shadowOpacity=.55;big.layer.shadowRadius=10;
    UILabel *model=rs_multiline(name,19,rs_gold());UIImageView *phone=[[UIImageView alloc] initWithImage:[UIImage systemImageNamed:@"iphone.gen3" withConfiguration:[UIImageSymbolConfiguration configurationWithPointSize:55 weight:UIImageSymbolWeightLight]]];phone.tintColor=rs_hex(0x6BE8FF);phone.contentMode=UIViewContentModeScaleAspectFit;[phone.widthAnchor constraintEqualToConstant:68].active=YES;
    UIStackView *info=rs_stack(@[top,big,model],YES,5);
    UIView *deviceCard=rs_login_glass(@[rs_stack(@[info,phone],NO,16),rs_imperial_divider(),rs_multiline(rs_tr(@"CRYSTAL SYSTEM · Dispositivo detectado",@"CRYSTAL SYSTEM · Device detected"),12,rs_hex(0x82DBFF))]);
    deviceCard.layer.borderWidth=1.65;deviceCard.layer.borderColor=rs_hex(0x58C8FF).CGColor;
    [screen.body addArrangedSubview:deviceCard];
    [screen.body addArrangedSubview:rs_heading(rs_tr(@"Información del dispositivo",@"Device information"))];
    NSString *min=NSBundle.mainBundle.infoDictionary[@"MinimumOSVersion"]?:@"—";
    UILabel *hardware=rs_multiline([NSString stringWithFormat:rs_tr(@"Modelo: %@",@"Model: %@"),device],14,UIColor.whiteColor);
    UILabel *iosLine=rs_multiline([NSString stringWithFormat:rs_tr(@"Versión de iOS: %@",@"iOS version: %@"),version],14,UIColor.whiteColor);
    UILabel *udid=rs_multiline([NSString stringWithFormat:rs_tr(@"UDID (App): %@",@"UDID (App): %@"),idfv],12,rs_hex(0xB6DDF1));
    udid.lineBreakMode=NSLineBreakByTruncatingMiddle;
    UILabel *ipeLine=rs_multiline([NSString stringWithFormat:rs_tr(@"IPE (Actual): RANDY MOD RS v%@",@"IPE (Current): RANDY MOD RS v%@"),ipe],13,rs_hex(0x7FE6FF));
    UILabel *minimum=rs_multiline([NSString stringWithFormat:rs_tr(@"Versión mínima de instalación: iOS %@",@"Minimum installation version: iOS %@"),min],13,rs_gold());
    UILabel *build=rs_multiline(rs_tr(@"El UDID mostrado es el identificador de la app para este dispositivo; iOS no expone el UDID de hardware a una app normal.",@"The shown UDID is the app identifier for this device; iOS does not expose the hardware UDID to a normal app."),11,rs_hex(0xA7BBCF));
    UIView *detailsCard=rs_login_glass(@[hardware,iosLine,udid,ipeLine,rs_imperial_divider(),minimum,build]);detailsCard.layer.borderWidth=1.35;detailsCard.layer.borderColor=rs_gold().CGColor;
    [screen.body addArrangedSubview:detailsCard];
    [screen.body addArrangedSubview:rs_heading(rs_tr(@"Compatibilidad iOS",@"iOS compatibility"))];
    UILabel *range=rs_multiline([NSString stringWithFormat:rs_tr(@"Requisito declarado: iOS %@ o posterior",@"Declared requirement: iOS %@ or later"),min],15,rs_gold());
    NSMutableArray <UIView *> *rows=[NSMutableArray arrayWithObject:range];
    NSArray *versions=@[rs_tr(@"Anterior a iOS 15",@"Earlier than iOS 15"),@"iOS 15 – 18",@"iOS 26",@"iOS 27",rs_tr(@"Versiones posteriores",@"Later versions")];
    NSArray *states=@[rs_tr(@"No cumple el mínimo",@"Below minimum"),rs_tr(@"Cumple mínimo · sin prueba",@"Meets minimum · untested"),rs_tr(@"Cumple mínimo · sin prueba",@"Meets minimum · untested"),rs_tr(@"Cumple mínimo · sin prueba",@"Meets minimum · untested"),rs_tr(@"Por verificar",@"Pending verification")];
    NSInteger major=UIDevice.currentDevice.systemVersion.integerValue;
    NSUInteger detected=major>=15&&major<=18?1:(major==26?2:(major==27?3:(major>27?4:NSNotFound)));
    for(NSUInteger i=0;i<versions.count;i++){
        BOOL current=i==detected;UIColor *tone=i==0?rs_hex(0xFF8A9B):(current?rs_hex(0x62F5BE):rs_hex(0xFFD58A));
        NSString *state=current?rs_tr(@"Detectado · Interfaz abierta",@"Detected · UI running"):states[i];
        UILabel *versionLabel=rs_multiline(versions[i],14,UIColor.whiteColor);versionLabel.font=[UIFont systemFontOfSize:14 weight:UIFontWeightSemibold];
        UILabel *statusLabel=rs_multiline(state,12,tone);statusLabel.textAlignment=NSTextAlignmentRight;
        UIImageView *symbol=[[UIImageView alloc] initWithImage:[UIImage systemImageNamed:i==0?@"xmark.circle.fill":current?@"checkmark.circle.fill":@"clock"]];
        symbol.tintColor=tone;symbol.contentMode=UIViewContentModeScaleAspectFit;[symbol.widthAnchor constraintEqualToConstant:18].active=YES;
        UIStackView *row=rs_stack(@[symbol,versionLabel,statusLabel],NO,8);row.alignment=UIStackViewAlignmentCenter;
        [versionLabel.widthAnchor constraintGreaterThanOrEqualToConstant:102].active=YES;
        [row.heightAnchor constraintGreaterThanOrEqualToConstant:43].active=YES;
        if(current)row.accessibilityLabel=[NSString stringWithFormat:@"%@ %@",versions[i],state];
        UIView *line=[UIView new];line.backgroundColor=[rs_hex(0x87BCD8) colorWithAlphaComponent:.22];[line.heightAnchor constraintEqualToConstant:.6].active=YES;
        [rows addObject:line];[rows addObject:row];
    }
    [rows addObject:rs_multiline(rs_tr(@"La detección del sistema no certifica las demás funciones. No se declara soporte completo sin pruebas por versión y dispositivo.",@"System detection does not certify other functions. Full support requires tests for each OS version and device."),12,rs_hex(0xB3CDDE))];
    UIView *support=rs_login_glass(rows);
    support.layer.borderWidth=1.4;support.layer.borderColor=rs_gold().CGColor;
    [screen.body addArrangedSubview:support];

    return screen;
}

#import "RSRoyalCatalog.h"

static UIView *rs_edition_card(NSString *title,NSString *subtitle,NSString *symbol,UIColor *accent,BOOL chosen,void(^open)(void)){
    (void)symbol;(void)accent;BOOL max=[title isEqualToString:@"FREE FIRE MAX"];
    UIColor *tone=max?rs_gold():rs_hex(0x57C8FF);
    // Distinct sapphire and champagne-gold edition cards with branded art.
    UIView *art=[UIView new];art.backgroundColor=rs_hex(0x051725);art.layer.cornerRadius=15;art.layer.borderColor=tone.CGColor;art.layer.borderWidth=1.2;art.clipsToBounds=YES;
    [art.widthAnchor constraintEqualToConstant:110].active=YES;[art.heightAnchor constraintEqualToConstant:104].active=YES;
    UIImageView *photo=[[UIImageView alloc] initWithImage:[UIImage imageNamed:max?@"RSRoyalHero.jpg":@"RSRoyalIconSource.jpg"]];
    photo.translatesAutoresizingMaskIntoConstraints=NO;photo.contentMode=UIViewContentModeScaleAspectFit;photo.backgroundColor=rs_hex(0x031421);[art addSubview:photo];
    UILabel *badge=rs_label(max?@"MAX":@"NORMAL",11,UIFontWeightHeavy);badge.textColor=max?rs_hex(0x1C170E):UIColor.whiteColor;badge.textAlignment=NSTextAlignmentCenter;badge.backgroundColor=max?rs_gold():rs_hex(0x1067B6);
    badge.translatesAutoresizingMaskIntoConstraints=NO;[art addSubview:badge];
    [NSLayoutConstraint activateConstraints:@[[photo.topAnchor constraintEqualToAnchor:art.topAnchor],[photo.leadingAnchor constraintEqualToAnchor:art.leadingAnchor],[photo.trailingAnchor constraintEqualToAnchor:art.trailingAnchor],[photo.bottomAnchor constraintEqualToAnchor:art.bottomAnchor],[badge.leadingAnchor constraintEqualToAnchor:art.leadingAnchor],[badge.trailingAnchor constraintEqualToAnchor:art.trailingAnchor],[badge.bottomAnchor constraintEqualToAnchor:art.bottomAnchor],[badge.heightAnchor constraintEqualToConstant:21]]];
    UILabel *label=rs_label(title,24,UIFontWeightHeavy);label.font=[UIFont fontWithName:@"Georgia-Bold" size:24]?:label.font;label.numberOfLines=2;label.adjustsFontSizeToFitWidth=YES;label.textColor=UIColor.whiteColor;
    UILabel *desc=rs_multiline(subtitle,13,tone);desc.tag=max?662:661;
    UILabel *status=rs_label(chosen?rs_tr(@"Último catálogo abierto",@"Last opened catalog"):rs_tr(@"Biblioteca independiente",@"Independent library"),11,UIFontWeightSemibold);status.textColor=rs_hex(0xB1CFE3);status.numberOfLines=2;
    UILabel *custom=rs_multiline(rs_tr(@"Imagen administrada desde la web",@"Image managed from the web"),11,rs_hex(0xCEEFFF));custom.hidden=NO;rs_cloud_art(max?@"max":@"normal",photo,custom);
    UIStackView *head=rs_stack(@[rs_stack(@[label,desc,status,custom],YES,6),art],NO,12);head.alignment=UIStackViewAlignmentCenter;
    [art setContentCompressionResistancePriority:UILayoutPriorityRequired forAxis:UILayoutConstraintAxisHorizontal];
    
    UIButton *action=rs_imperial_gem(rs_tr(@"Abrir catálogo",@"Open catalog"),@"square.stack.3d.up",open);
    // Both editions must open their own catalogs. The MAX action was
    // disabled in R16 and unintentionally remained that way through R19.
    action.enabled=YES;
    action.accessibilityLabel=max?rs_tr(@"Abrir Free Fire MAX",@"Open Free Fire MAX"):rs_tr(@"Abrir Free Fire Normal",@"Open Free Fire Normal");
    [action.heightAnchor constraintEqualToConstant:54].active=YES;
    UIView *panel=rs_login_glass(@[head,rs_imperial_divider(),action]);panel.layer.borderColor=[tone colorWithAlphaComponent:.95].CGColor;panel.layer.borderWidth=1.6;
    return panel;
}
static RSRoyalScreen *rs_editions_screen(void(^open)(NSString *edition),void(^license)(void),void(^organize)(void)){
    (void)organize;
    RSRoyalScreen *s=[[RSRoyalScreen alloc] initWithTitle:rs_tr(@"Catálogo RS",@"RS catalog")];(void)s.view;
    UIColor *accent=dm_accent_color();UIImageView *logo=rs_logo_view(76);rs_cloud_art(@"brand",logo,nil);
    UILabel *title=rs_imperial_title(@"RANDY MOD RS",24);UILabel *status=rs_multiline(rs_license_summary(),14,rs_hex(0x67DEFF));
    UIStackView *head=rs_stack(@[logo,rs_stack(@[title,status],YES,6)],NO,14);head.alignment=UIStackViewAlignmentCenter;
    [s.body addArrangedSubview:rs_login_glass(@[head,rs_imperial_divider(),rs_owner_badge()])];UIButton *licenseButton=rs_action(rs_tr(@"Mi licencia",@"My license"),rs_license_summary(),@"key.fill",rs_gold(),license);[s.body addArrangedSubview:licenseButton];
    [s.body addArrangedSubview:rs_spacer(5)];[s.body addArrangedSubview:rs_imperial_title(rs_tr(@"Elige tu edición",@"Choose your edition"),26)];
    NSString *current=[NSUserDefaults.standardUserDefaults stringForKey:@"RSRoyalEdition"]?:@"";
    [s.body addArrangedSubview:rs_edition_card(@"FREE FIRE",rs_tr(@"Edición estándar",@"Standard edition"),@"flame.fill",accent,[current isEqualToString:@"FREE FIRE"],^{if(open)open(@"FREE FIRE");})];
    [s.body addArrangedSubview:rs_edition_card(@"FREE FIRE MAX",rs_tr(@"Edición MAX",@"MAX edition"),@"flame.circle.fill",rs_gold(),[current isEqualToString:@"FREE FIRE MAX"],^{if(open)open(@"FREE FIRE MAX");})];
    UIButton *organizer=rs_action(rs_tr(@"Organizar catálogos",@"Organize catalogs"),@"",@"folder.fill",accent,nil);
    organizer.enabled=NO;
    organizer.accessibilityLabel=rs_tr(@"Organizar catálogos deshabilitado",@"Organize catalogs disabled");
    [s.body addArrangedSubview:organizer];
    __weak RSRoyalScreen *weakScreen=s;
    s.onAppear=^{
        RSRoyalScreen *screen=weakScreen;if(!screen)return;status.text=rs_license_summary();UIButtonConfiguration *lcfg=licenseButton.configuration;lcfg.subtitle=rs_license_summary();licenseButton.configuration=lcfg;
        UILabel *normal=(UILabel *)[screen.body viewWithTag:661];UILabel *max=(UILabel *)[screen.body viewWithTag:662];
        NSUInteger n=0,m=0,u=0;
        for(WQPatchItem *item in [[WQPatchManager sharedManager] allPatches]){NSString *edition=rs_collection_for(item);if([edition isEqualToString:@"FREE FIRE"])n++;else if([edition isEqualToString:@"FREE FIRE MAX"])m++;else u++;}
        normal.text=[NSString stringWithFormat:rs_tr(@"Edición estándar · %lu %@",@"Standard edition · %lu %@"),(unsigned long)n,n==1?rs_tr(@"archivo",@"file"):rs_tr(@"archivos",@"files")];
        max.text=[NSString stringWithFormat:rs_tr(@"Edición MAX · %lu %@",@"MAX edition · %lu %@"),(unsigned long)m,m==1?rs_tr(@"archivo",@"file"):rs_tr(@"archivos",@"files")];
        UIButtonConfiguration *cfg=organizer.configuration;cfg.subtitle=[NSString stringWithFormat:rs_tr(@"%lu sin asignar",@"%lu unassigned"),(unsigned long)u];organizer.configuration=cfg;
    };
    return s;
}

