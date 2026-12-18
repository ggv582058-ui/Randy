/* Independent RS profile, license and edition-selector UI. Original file tools are untouched. */
#import <Security/Security.h>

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
    bg.frame=self.view.bounds;bg.autoresizingMask=UIViewAutoresizingFlexibleWidth|UIViewAutoresizingFlexibleHeight;bg.contentMode=UIViewContentModeScaleAspectFill;bg.alpha=.85;[self.view addSubview:bg];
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
static NSMutableArray *rs_license_waiters;
static BOOL rs_license_active(void){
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
static NSString *rs_license_error(NSString *code){
    NSString *c=code.lowercaseString;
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
    if(!activate&&!token.length){rs_license_verified=NO;rs_license_status=rs_tr(@"Sin activar",@"Not activated");if(finished)finished();return;}
    NSString *identifier=activate?rs_installation_id():nil;
    if(activate&&!identifier.length){rs_license_status=rs_tr(@"No se pudo guardar la identidad segura.",@"Could not save secure identity.");if(finished)finished();return;}
    NSURL *url=[NSURL URLWithString:activate?@"https://randy-control-panel.onrender.com/v1/activate":@"https://randy-control-panel.onrender.com/v1/session"];
    NSMutableURLRequest *request=[NSMutableURLRequest requestWithURL:url cachePolicy:NSURLRequestReloadIgnoringLocalCacheData timeoutInterval:20];
    if(activate){
        request.HTTPMethod=@"POST";[request setValue:@"application/json" forHTTPHeaderField:@"Content-Type"];
        NSDictionary *body=@{@"key":key,@"device_id":identifier,@"model":UIDevice.currentDevice.model,@"os_version":UIDevice.currentDevice.systemVersion,@"app_name":@"RANDY MOD RS",@"app_version":@"Royal Crystal R9"};
        request.HTTPBody=[NSJSONSerialization dataWithJSONObject:body options:0 error:NULL];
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
                if(activate&&(!newToken.length||!rs_secure_set(@"session",newToken))){
                    rs_license_verified=NO;rs_license_expiry=0;rs_license_status=rs_tr(@"No se pudo guardar la sesión.",@"Could not save session.");
                }else{rs_license_verified=YES;rs_license_expiry=[json[@"expires_at"] doubleValue];rs_license_session_expiry=[json[@"session_expires_at"] isKindOfClass:NSNumber.class]?MIN(rs_license_expiry,[json[@"session_expires_at"] doubleValue]):rs_license_expiry;rs_license_status=rs_tr(@"Licencia activa",@"License active");(void)rs_secure_set(@"sessionDeadline",[NSString stringWithFormat:@"%.0f",rs_license_session_expiry]);}
            }else{
                rs_license_verified=NO;
                rs_license_expiry=0;rs_license_session_expiry=0;
                if(!error&&(code==401||code==403)&&!activate){(void)rs_secure_set(@"session",nil);(void)rs_secure_set(@"sessionDeadline",nil);}
                NSString *problem=[json[@"error"] isKindOfClass:NSString.class]?json[@"error"]:@"";
                rs_license_status=error||code>=500?rs_tr(@"Servidor no disponible. Reintenta.",@"Server unavailable. Try again."):rs_license_error(problem);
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
        self.backgroundColor=rs_hex(0x071A2A);self.layer.cornerRadius=24;self.layer.cornerCurve=kCACornerCurveContinuous;self.clipsToBounds=YES;self.layer.borderWidth=1;self.layer.borderColor=[rs_hex(0x8BB3D8) colorWithAlphaComponent:.7].CGColor;
        _finish=[CAGradientLayer layer];_finish.colors=@[(id)rs_hex(0x183B57).CGColor,(id)rs_hex(0x071E32).CGColor,(id)rs_hex(0x061421).CGColor];_finish.locations=@[@0,@.36,@1];_finish.startPoint=CGPointMake(0,0);_finish.endPoint=CGPointMake(1,1);[self.layer insertSublayer:_finish atIndex:0];
    }return self;
}
- (void)layoutSubviews{[super layoutSubviews];_finish.frame=self.bounds;}
@end
static UIView *rs_login_glass(NSArray<UIView *> *views){
    RSRoyalLoginGlass *panel=[RSRoyalLoginGlass new];
    UIStackView *stack=rs_stack(views,YES,14);stack.translatesAutoresizingMaskIntoConstraints=NO;[panel addSubview:stack];
    [NSLayoutConstraint activateConstraints:@[[stack.topAnchor constraintEqualToAnchor:panel.topAnchor constant:19],[stack.bottomAnchor constraintEqualToAnchor:panel.bottomAnchor constant:-19],[stack.leadingAnchor constraintEqualToAnchor:panel.leadingAnchor constant:18],[stack.trailingAnchor constraintEqualToAnchor:panel.trailingAnchor constant:-18]]];return panel;
}
static UIButton *rs_login_primary(NSString *title,void (^action)(void)){
    UIButtonConfiguration *cfg=[UIButtonConfiguration filledButtonConfiguration];cfg.title=title;cfg.image=[UIImage systemImageNamed:@"arrow.right" withConfiguration:[UIImageSymbolConfiguration configurationWithPointSize:17 weight:UIImageSymbolWeightSemibold]];cfg.imagePlacement=NSDirectionalRectEdgeTrailing;cfg.imagePadding=12;
    cfg.baseBackgroundColor=rs_hex(0x1479C9);cfg.baseForegroundColor=UIColor.whiteColor;cfg.cornerStyle=UIButtonConfigurationCornerStyleMedium;
    cfg.titleTextAttributesTransformer=^NSDictionary *(NSDictionary *incoming){NSMutableDictionary *a=[incoming mutableCopy];a[NSFontAttributeName]=[UIFont systemFontOfSize:18 weight:UIFontWeightBold];return a;};
    UIBackgroundConfiguration *bg=cfg.background;bg.backgroundColor=rs_hex(0x1169AE);bg.strokeColor=rs_hex(0x95DEFA);bg.strokeWidth=1;bg.cornerRadius=15;
    UIGraphicsImageRendererFormat *format=[UIGraphicsImageRendererFormat defaultFormat];format.scale=1;
    UIGraphicsImageRenderer *renderer=[[UIGraphicsImageRenderer alloc]initWithSize:CGSizeMake(440,68) format:format];
    bg.image=[renderer imageWithActions:^(UIGraphicsImageRendererContext *context){CGContextRef c=context.CGContext;CGColorSpaceRef space=CGColorSpaceCreateDeviceRGB();NSArray *colors=@[(id)rs_hex(0x247DCD).CGColor,(id)rs_hex(0x0D519D).CGColor,(id)rs_hex(0x08305E).CGColor];CGFloat stops[]={0,.49,1};CGGradientRef g=CGGradientCreateWithColors(space,(__bridge CFArrayRef)colors,stops);CGContextDrawLinearGradient(c,g,CGPointMake(0,0),CGPointMake(440,68),0);CGGradientRelease(g);CGColorSpaceRelease(space);}];bg.imageContentMode=UIViewContentModeScaleToFill;cfg.background=bg;
    return [UIButton buttonWithConfiguration:cfg primaryAction:[UIAction actionWithHandler:^(UIAction *a){(void)a;if(action)action();}]];
}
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
    // Full-bleed hero with no rectangular thumbnail edge or duplicated title.
    UIView *hero=[UIView new];
    RSRoyalLoginArt *art=[[RSRoyalLoginArt alloc]initWithImage:[UIImage imageNamed:@"RSRoyalHero.jpg"]];art.translatesAutoresizingMaskIntoConstraints=NO;art.contentMode=UIViewContentModeScaleAspectFill;art.clipsToBounds=YES;[hero addSubview:art];
    UILabel *brand=rs_label(@"RANDY MOD RS",31,UIFontWeightHeavy);brand.font=[UIFont fontWithName:@"Georgia-Bold" size:30]?:brand.font;brand.textColor=rs_hex(0xF5DEAD);brand.textAlignment=NSTextAlignmentCenter;
    UILabel *sub=rs_label(rs_tr(@"Royal Crystal · Acceso privado",@"Royal Crystal · Private access"),13,UIFontWeightMedium);sub.textColor=rs_hex(0xD2E9FB);sub.textAlignment=NSTextAlignmentCenter;
    UIStackView *name=rs_stack(@[brand,sub],YES,5);name.translatesAutoresizingMaskIntoConstraints=NO;[hero addSubview:name];
    [NSLayoutConstraint activateConstraints:@[[hero.heightAnchor constraintEqualToAnchor:hero.widthAnchor multiplier:.89],[art.topAnchor constraintEqualToAnchor:hero.topAnchor constant:-25],[art.bottomAnchor constraintEqualToAnchor:hero.bottomAnchor constant:-15],[art.leadingAnchor constraintEqualToAnchor:hero.leadingAnchor constant:-24],[art.trailingAnchor constraintEqualToAnchor:hero.trailingAnchor constant:24],[name.leadingAnchor constraintEqualToAnchor:hero.leadingAnchor],[name.trailingAnchor constraintEqualToAnchor:hero.trailingAnchor],[name.bottomAnchor constraintEqualToAnchor:hero.bottomAnchor constant:-2]]];
    [self.body addArrangedSubview:hero];
    UIImageView *lock=[[UIImageView alloc]initWithImage:[UIImage systemImageNamed:@"lock.shield" withConfiguration:[UIImageSymbolConfiguration configurationWithPointSize:24 weight:UIImageSymbolWeightSemibold]]];lock.tintColor=rs_gold();lock.contentMode=UIViewContentModeScaleAspectFit;lock.backgroundColor=[rs_hex(0xD3AC6C) colorWithAlphaComponent:.09];lock.layer.cornerRadius=13;lock.layer.borderColor=[rs_gold() colorWithAlphaComponent:.43].CGColor;lock.layer.borderWidth=.8;[lock.widthAnchor constraintEqualToConstant:44].active=YES;[lock.heightAnchor constraintEqualToConstant:44].active=YES;
    UILabel *head=rs_label(rs_tr(@"Bienvenido",@"Welcome"),23,UIFontWeightBold);
    UILabel *headSub=rs_multiline(rs_tr(@"Ingresa tu licencia para continuar.",@"Enter your license to continue."),13,rs_hex(0xB3CBDD));
    UIStackView *top=rs_stack(@[lock,rs_stack(@[head,headSub],YES,4)],NO,10);top.alignment=UIStackViewAlignmentCenter;
    UILabel *fieldLabel=rs_label(rs_tr(@"KEY DE ACCESO",@"ACCESS KEY"),11,UIFontWeightSemibold);fieldLabel.textColor=rs_hex(0xB6D6EE);
    UIView *fieldFrame=[UIView new];fieldFrame.backgroundColor=rs_hex(0x071525);fieldFrame.layer.cornerRadius=15;fieldFrame.layer.borderWidth=.95;fieldFrame.layer.borderColor=[accent colorWithAlphaComponent:.6].CGColor;[fieldFrame.heightAnchor constraintEqualToConstant:59].active=YES;
    UIImageView *keyIcon=[[UIImageView alloc]initWithImage:[UIImage systemImageNamed:@"key.horizontal" withConfiguration:[UIImageSymbolConfiguration configurationWithPointSize:18 weight:UIImageSymbolWeightMedium]]];keyIcon.tintColor=rs_gold();keyIcon.contentMode=UIViewContentModeScaleAspectFit;[keyIcon.widthAnchor constraintEqualToConstant:22].active=YES;
    _loginKey=[UITextField new];_loginKey.secureTextEntry=YES;_loginKey.autocorrectionType=UITextAutocorrectionTypeNo;_loginKey.autocapitalizationType=UITextAutocapitalizationTypeNone;_loginKey.spellCheckingType=UITextSpellCheckingTypeNo;_loginKey.textColor=UIColor.whiteColor;_loginKey.font=[UIFont systemFontOfSize:15 weight:UIFontWeightMedium];_loginKey.attributedPlaceholder=[[NSAttributedString alloc]initWithString:rs_tr(@"Introduce tu key",@"Enter your key") attributes:@{NSForegroundColorAttributeName:rs_hex(0x9FBDD3)}];_loginKey.returnKeyType=UIReturnKeyGo;_loginKey.accessibilityLabel=fieldLabel.text;_loginKey.clearButtonMode=UITextFieldViewModeNever;
    [_loginKey addTarget:self action:@selector(rs_loginSubmit) forControlEvents:UIControlEventEditingDidEndOnExit];
    [_loginKey addTarget:self action:@selector(rs_loginInputChanged) forControlEvents:UIControlEventEditingChanged];
    _loginEye=[UIButton buttonWithType:UIButtonTypeSystem];[_loginEye setImage:[UIImage systemImageNamed:@"eye"] forState:UIControlStateNormal];_loginEye.tintColor=accent;_loginEye.accessibilityLabel=rs_tr(@"Mostrar key",@"Show key");[_loginEye.widthAnchor constraintEqualToConstant:44].active=YES;[_loginEye.heightAnchor constraintEqualToConstant:44].active=YES;
    [_loginEye addAction:[UIAction actionWithHandler:^(UIAction *a){(void)a;typeof(self) me=weakSelf;if(!me)return;NSString *value=me->_loginKey.text;me->_loginKey.secureTextEntry=!me->_loginKey.secureTextEntry;me->_loginKey.text=value;[me->_loginEye setImage:[UIImage systemImageNamed:me->_loginKey.secureTextEntry?@"eye":@"eye.slash"] forState:UIControlStateNormal];me->_loginEye.accessibilityLabel=me->_loginKey.secureTextEntry?rs_tr(@"Mostrar key",@"Show key"):rs_tr(@"Ocultar key",@"Hide key");}] forControlEvents:UIControlEventTouchUpInside];
    UIStackView *fieldStack=rs_stack(@[keyIcon,_loginKey,_loginEye],NO,9);fieldStack.alignment=UIStackViewAlignmentCenter;fieldStack.translatesAutoresizingMaskIntoConstraints=NO;[fieldFrame addSubview:fieldStack];
    [NSLayoutConstraint activateConstraints:@[[fieldStack.leadingAnchor constraintEqualToAnchor:fieldFrame.leadingAnchor constant:13],[fieldStack.trailingAnchor constraintEqualToAnchor:fieldFrame.trailingAnchor constant:-4],[fieldStack.topAnchor constraintEqualToAnchor:fieldFrame.topAnchor],[fieldStack.bottomAnchor constraintEqualToAnchor:fieldFrame.bottomAnchor]]];
    UIStackView *field=rs_stack(@[fieldLabel,fieldFrame],YES,7);
    _loginSubmit=rs_login_primary(rs_tr(@"Iniciar sesión",@"Sign in"),^{[weakSelf rs_loginSubmit];});[_loginSubmit.heightAnchor constraintEqualToConstant:58].active=YES;
    _loginStatus=rs_multiline(@"",13,rs_hex(0xB5D9F0));
    _loginSpinner=[[UIActivityIndicatorView alloc]initWithActivityIndicatorStyle:UIActivityIndicatorViewStyleMedium];_loginSpinner.color=accent;_loginSpinner.hidesWhenStopped=YES;
    UIStackView *statusRow=rs_stack(@[_loginStatus,_loginSpinner],NO,7);statusRow.alignment=UIStackViewAlignmentCenter;
    _loginRetry=rs_card(rs_tr(@"Reintentar sesión",@"Retry session"),@"",@"arrow.clockwise",accent,NO,^{[weakSelf rs_loginRestore];});[_loginRetry.heightAnchor constraintEqualToConstant:43].active=YES;_loginRetry.hidden=YES;
    UIImageView *check=[[UIImageView alloc]initWithImage:[UIImage systemImageNamed:@"clock.badge.checkmark"]?:[UIImage systemImageNamed:@"clock"]];check.tintColor=rs_hex(0xB3DAF4);check.contentMode=UIViewContentModeScaleAspectFit;[check.widthAnchor constraintEqualToConstant:17].active=YES;
    UILabel *limit=rs_multiline(rs_tr(@"Se solicitará tu key al vencer la sesión (máximo 10 días).",@"Your key is required when the session expires (up to 10 days)."),12,rs_hex(0xB5D1E5));UIStackView *sessionRow=rs_stack(@[check,limit],NO,6);sessionRow.alignment=UIStackViewAlignmentCenter;
    [self.body addArrangedSubview:rs_login_glass(@[top,field,_loginSubmit,statusRow,_loginRetry,sessionRow])];
    UIButtonConfiguration *supportCfg=[UIButtonConfiguration plainButtonConfiguration];supportCfg.title=rs_tr(@"¿Necesitas ayuda?  ·  Soporte RS",@"Need help?  ·  RS support");supportCfg.image=[UIImage systemImageNamed:@"paperplane.fill"];supportCfg.imagePadding=7;supportCfg.baseForegroundColor=accent;supportCfg.titleTextAttributesTransformer=^NSDictionary *(NSDictionary *incoming){NSMutableDictionary *a=[incoming mutableCopy];a[NSFontAttributeName]=[UIFont systemFontOfSize:14 weight:UIFontWeightSemibold];return a;};
    UIButton *support=[UIButton buttonWithConfiguration:supportCfg primaryAction:[UIAction actionWithHandler:^(UIAction *action){(void)action;NSURL *u=[NSURL URLWithString:@"https://t.me/Randy_zt1"];if(u)[UIApplication.sharedApplication openURL:u options:@{} completionHandler:nil];}]];[support.heightAnchor constraintEqualToConstant:47].active=YES;[self.body addArrangedSubview:support];
    [self rs_loginInputChanged];
    [NSNotificationCenter.defaultCenter addObserver:self selector:@selector(rs_loginKeyboard:) name:UIKeyboardWillChangeFrameNotification object:nil];
}
- (void)dealloc{[NSNotificationCenter.defaultCenter removeObserver:self];}
- (void)viewDidAppear:(BOOL)animated{
    [super viewDidAppear:animated];rs_attach_atmosphere(self.view);
    if(!_loginStarted){_loginStarted=YES;
        NSString *deadline=rs_secure_get(@"sessionDeadline");
        if(deadline.length&&deadline.doubleValue<=NSDate.date.timeIntervalSince1970){(void)rs_secure_set(@"session",nil);(void)rs_secure_set(@"sessionDeadline",nil);_loginStatus.text=rs_tr(@"Tu sesión venció. Vuelve a iniciar sesión.",@"Your session expired. Sign in again.");}
        if(rs_secure_get(@"session").length)[self rs_loginRestore];
    }
}
- (void)rs_loginInputChanged {
    NSString *key=[_loginKey.text stringByTrimmingCharactersInSet:NSCharacterSet.whitespaceAndNewlineCharacterSet];
    _loginSubmit.enabled=!rs_license_busy&&!_loginClosing&&key.length>0&&key.length<=64;
    if(!rs_license_busy){_loginStatus.text=key.length>64?rs_tr(@"La key supera 64 caracteres.",@"The key exceeds 64 characters."):@"";_loginStatus.textColor=rs_hex(0xE5BE99);}
}
- (void)rs_loginKeyboard:(NSNotification *)notification{
    UIScrollView *scroll=(UIScrollView *)self.body.superview;if(![scroll isKindOfClass:UIScrollView.class])return;
    CGRect screenRect=[notification.userInfo[UIKeyboardFrameEndUserInfoKey] CGRectValue];CGRect local=[self.view convertRect:screenRect fromView:nil];CGFloat overlap=MAX(0,CGRectGetMaxY(self.view.bounds)-CGRectGetMinY(local)-self.view.safeAreaInsets.bottom);
    UIEdgeInsets insets=scroll.contentInset;insets.bottom=overlap;scroll.contentInset=insets;scroll.verticalScrollIndicatorInsets=insets;
    if(overlap>0&&_loginKey.isFirstResponder)[scroll scrollRectToVisible:[_loginKey convertRect:CGRectInset(_loginKey.bounds,-8,-85) toView:scroll] animated:YES];
}
- (void)rs_loginDraw {
    BOOL busy=rs_license_busy;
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
    UITextField *_field;
    UIButton *_submit;
}
- (instancetype)init{return [super initWithTitle:rs_tr(@"Mi licencia",@"My license")];}
- (void)viewDidLoad {
    [super viewDidLoad];UIColor *accent=dm_accent_color();__weak typeof(self) weakSelf=self;
    UILabel *heading=rs_heading(rs_tr(@"Tu licencia RS",@"Your RS license"));
    [self.body addArrangedSubview:heading];
    UILabel *caption=rs_multiline(rs_tr(@"DÍAS RESTANTES",@"DAYS LEFT"),12,rs_hex(0x93D8FF));
    _days=rs_label(@"—",48,UIFontWeightHeavy);_days.textColor=rs_gold();
    _status=rs_multiline(@"",15,UIColor.whiteColor);_expiration=rs_multiline(@"",13,rs_hex(0xADC8DD));
    UIView *card=rs_panel(@[caption,_days,_status,_expiration],rs_gold());[self.body addArrangedSubview:card];
    UILabel *redeem=rs_heading(rs_tr(@"Canjear key",@"Redeem key"));[self.body addArrangedSubview:redeem];
    _field=[UITextField new];_field.placeholder=rs_tr(@"Introduce tu código de licencia",@"Enter your license code");_field.secureTextEntry=YES;_field.autocapitalizationType=UITextAutocapitalizationTypeNone;_field.autocorrectionType=UITextAutocorrectionTypeNo;_field.textColor=UIColor.whiteColor;_field.backgroundColor=rs_hex(0x061929);_field.layer.cornerRadius=12;_field.layer.borderColor=accent.CGColor;_field.layer.borderWidth=.7;
    UIView *pad=[[UIView alloc] initWithFrame:CGRectMake(0,0,12,1)];_field.leftView=pad;_field.leftViewMode=UITextFieldViewModeAlways;[_field.heightAnchor constraintEqualToConstant:52].active=YES;
    _submit=rs_action(rs_tr(@"Activar / canjear",@"Activate / redeem"),rs_tr(@"Validación segura en RS",@"Secure RS validation"),@"key.fill",rs_gold(),^{[weakSelf rs_redeem];});
    UILabel *hint=rs_multiline(rs_tr(@"Utiliza una key emitida por el panel RS. El canje de cupones promocionales todavía no está disponible.",@"Use a key issued by the RS panel. Promotional coupon redemption is not available yet."),13,rs_hex(0xA5BBD0));
    [self.body addArrangedSubview:rs_panel(@[_field,_submit,hint],accent)];
    [self.body addArrangedSubview:rs_action(rs_tr(@"Actualizar estado",@"Refresh status"),rs_tr(@"Consultar al servidor",@"Check with server"),@"arrow.clockwise",accent,^{[weakSelf rs_refresh];})];
    [self rs_draw];
}
- (void)viewDidAppear:(BOOL)animated{[super viewDidAppear:animated];[self rs_refresh];}
- (void)rs_draw {
    _days.text=rs_license_days();_status.text=rs_license_summary();_submit.enabled=!rs_license_busy;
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
    NSString *code=[_field.text stringByTrimmingCharactersInSet:NSCharacterSet.whitespaceAndNewlineCharacterSet];
    if(!code.length||code.length>64){_status.text=rs_tr(@"Introduce una key válida (máx. 64 caracteres).",@"Enter a valid key (max 64 characters).");return;}
    [_field resignFirstResponder];__weak typeof(self) weakSelf=self;rs_license_request(code,^{typeof(self) me=weakSelf;if(!me)return;if(rs_license_verified)me->_field.text=@"";[me rs_draw];});[self rs_draw];
}
@end

static RSRoyalScreen *rs_device_screen(NSString *device){
    RSRoyalScreen *screen=[[RSRoyalScreen alloc] initWithTitle:rs_tr(@"Versiones iOS",@"iOS information")];
    (void)screen.view;UIColor *accent=dm_accent_color();
    NSString *version=UIDevice.currentDevice.systemVersion;
    NSString *name=[[device componentsSeparatedByString:@" ("] firstObject]?:UIDevice.currentDevice.model;
    UILabel *top=rs_multiline(rs_tr(@"SISTEMA DETECTADO",@"DETECTED SYSTEM"),12,rs_hex(0x94D7FF));
    UILabel *big=rs_label([@"iOS " stringByAppendingString:version],43,UIFontWeightHeavy);big.textColor=UIColor.whiteColor;
    UILabel *model=rs_multiline(name,19,rs_gold());UIImageView *phone=[[UIImageView alloc] initWithImage:[UIImage systemImageNamed:@"iphone.gen3" withConfiguration:[UIImageSymbolConfiguration configurationWithPointSize:55 weight:UIImageSymbolWeightLight]]];phone.tintColor=rs_hex(0x6BE8FF);phone.contentMode=UIViewContentModeScaleAspectFit;[phone.widthAnchor constraintEqualToConstant:68].active=YES;
    UIStackView *info=rs_stack(@[top,big,model],YES,5);
    [screen.body addArrangedSubview:rs_panel(@[rs_stack(@[info,phone],NO,16)],accent)];
    [screen.body addArrangedSubview:rs_heading(rs_tr(@"Información del dispositivo",@"Device information"))];
    NSString *min=NSBundle.mainBundle.infoDictionary[@"MinimumOSVersion"]?:@"—";
    UILabel *hardware=rs_multiline(device,15,UIColor.whiteColor);
    UILabel *minimum=rs_multiline([NSString stringWithFormat:rs_tr(@"Versión mínima de instalación: iOS %@",@"Minimum installation version: iOS %@"),min],15,UIColor.whiteColor);
    UILabel *build=rs_multiline(rs_tr(@"La versión mínima indica instalación, no garantiza compatibilidad de todas las funciones.",@"Minimum version describes installation, not guaranteed compatibility of every feature."),13,rs_hex(0xA7BBCF));
    [screen.body addArrangedSubview:rs_panel(@[hardware,minimum,build],accent)];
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
    [screen.body addArrangedSubview:rs_panel(rows,accent)];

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
    photo.translatesAutoresizingMaskIntoConstraints=NO;photo.contentMode=UIViewContentModeScaleAspectFill;[art addSubview:photo];
    UILabel *badge=rs_label(max?@"MAX":@"NORMAL",11,UIFontWeightHeavy);badge.textColor=max?rs_hex(0x1C170E):UIColor.whiteColor;badge.textAlignment=NSTextAlignmentCenter;badge.backgroundColor=max?rs_gold():rs_hex(0x1067B6);
    badge.translatesAutoresizingMaskIntoConstraints=NO;[art addSubview:badge];
    [NSLayoutConstraint activateConstraints:@[[photo.topAnchor constraintEqualToAnchor:art.topAnchor],[photo.leadingAnchor constraintEqualToAnchor:art.leadingAnchor],[photo.trailingAnchor constraintEqualToAnchor:art.trailingAnchor],[photo.bottomAnchor constraintEqualToAnchor:art.bottomAnchor],[badge.leadingAnchor constraintEqualToAnchor:art.leadingAnchor],[badge.trailingAnchor constraintEqualToAnchor:art.trailingAnchor],[badge.bottomAnchor constraintEqualToAnchor:art.bottomAnchor],[badge.heightAnchor constraintEqualToConstant:21]]];
    UILabel *label=rs_label(title,24,UIFontWeightHeavy);label.font=[UIFont fontWithName:@"Georgia-Bold" size:24]?:label.font;label.numberOfLines=2;label.adjustsFontSizeToFitWidth=YES;label.textColor=UIColor.whiteColor;
    UILabel *desc=rs_multiline(subtitle,13,tone);desc.tag=max?662:661;
    UILabel *status=rs_label(chosen?rs_tr(@"Último catálogo abierto",@"Last opened catalog"):rs_tr(@"Biblioteca independiente",@"Independent library"),11,UIFontWeightSemibold);status.textColor=rs_hex(0xB1CFE3);status.numberOfLines=2;
    UIStackView *head=rs_stack(@[rs_stack(@[label,desc,status],YES,6),art],NO,12);head.alignment=UIStackViewAlignmentCenter;
    [art setContentCompressionResistancePriority:UILayoutPriorityRequired forAxis:UILayoutConstraintAxisHorizontal];
    UIView *rule=[UIView new];rule.backgroundColor=[tone colorWithAlphaComponent:.40];[rule.heightAnchor constraintEqualToConstant:1].active=YES;
    UIButton *action=rs_card(rs_tr(@"Abrir catálogo",@"Open catalog"),@"",@"square.stack.3d.up",tone,YES,open);
    [action.heightAnchor constraintEqualToConstant:54].active=YES;
    UIView *panel=rs_panel(@[head,rule,action],tone);panel.layer.borderColor=[tone colorWithAlphaComponent:.88].CGColor;panel.layer.borderWidth=1.5;
    return panel;
}
static RSRoyalScreen *rs_editions_screen(void(^open)(NSString *edition),void(^license)(void),void(^organize)(void)){
    RSRoyalScreen *s=[[RSRoyalScreen alloc] initWithTitle:rs_tr(@"Catálogo RS",@"RS catalog")];(void)s.view;
    UIColor *accent=dm_accent_color();UIImageView *logo=rs_logo_view(76);
    UILabel *title=rs_label(@"RANDY MOD RS",25,UIFontWeightHeavy);title.font=[UIFont fontWithName:@"Georgia-Bold" size:25]?:title.font;UILabel *status=rs_multiline(rs_license_summary(),13,rs_hex(0x67DEFF));
    UIStackView *head=rs_stack(@[logo,rs_stack(@[title,status],YES,6)],NO,14);head.alignment=UIStackViewAlignmentCenter;
    [s.body addArrangedSubview:rs_panel(@[head],rs_gold())];[s.body addArrangedSubview:rs_action(rs_tr(@"Mi licencia",@"My license"),rs_license_summary(),@"key.fill",rs_gold(),license)];
    [s.body addArrangedSubview:rs_spacer(5)];[s.body addArrangedSubview:rs_heading(rs_tr(@"Elige tu edición",@"Choose your edition"))];
    NSString *current=[NSUserDefaults.standardUserDefaults stringForKey:@"RSRoyalEdition"]?:@"";
    [s.body addArrangedSubview:rs_edition_card(@"FREE FIRE",rs_tr(@"Edición estándar",@"Standard edition"),@"flame.fill",accent,[current isEqualToString:@"FREE FIRE"],^{if(open)open(@"FREE FIRE");})];
    [s.body addArrangedSubview:rs_edition_card(@"FREE FIRE MAX",rs_tr(@"Edición MAX",@"MAX edition"),@"flame.circle.fill",rs_gold(),[current isEqualToString:@"FREE FIRE MAX"],^{if(open)open(@"FREE FIRE MAX");})];
    UIButton *organizer=rs_action(rs_tr(@"Organizar catálogos",@"Organize catalogs"),@"",@"folder.fill",accent,organize);
    [s.body addArrangedSubview:organizer];
    __weak RSRoyalScreen *weakScreen=s;
    s.onAppear=^{
        RSRoyalScreen *screen=weakScreen;if(!screen)return;
        UILabel *normal=(UILabel *)[screen.body viewWithTag:661];UILabel *max=(UILabel *)[screen.body viewWithTag:662];
        NSUInteger n=0,m=0,u=0;
        for(WQPatchItem *item in [[WQPatchManager sharedManager] allPatches]){NSString *edition=rs_collection_for(item);if([edition isEqualToString:@"FREE FIRE"])n++;else if([edition isEqualToString:@"FREE FIRE MAX"])m++;else u++;}
        normal.text=[NSString stringWithFormat:rs_tr(@"Edición estándar · %lu %@",@"Standard edition · %lu %@"),(unsigned long)n,n==1?rs_tr(@"archivo",@"file"):rs_tr(@"archivos",@"files")];
        max.text=[NSString stringWithFormat:rs_tr(@"Edición MAX · %lu %@",@"MAX edition · %lu %@"),(unsigned long)m,m==1?rs_tr(@"archivo",@"file"):rs_tr(@"archivos",@"files")];
        UIButtonConfiguration *cfg=organizer.configuration;cfg.subtitle=[NSString stringWithFormat:rs_tr(@"%lu sin asignar",@"%lu unassigned"),(unsigned long)u];organizer.configuration=cfg;
    };
    return s;
}
