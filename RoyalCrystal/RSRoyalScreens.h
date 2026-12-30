/* Independent RS profile, license and edition-selector UI. Original file tools are untouched. */
#import <Security/Security.h>
#import "RSRoyalSession44.h"
#import <PhotosUI/PhotosUI.h>
#import <objc/runtime.h>
#import <ImageIO/ImageIO.h>
#import <CommonCrypto/CommonDigest.h>

static NSString *rs_tr(NSString *es, NSString *en) {return rs40_translate(es,en);}
static NSString *rs41_content_text(NSString *raw){
    NSString *text=[raw isKindOfClass:NSString.class]?raw:@"";NSString *plain=[text precomposedStringWithCompatibilityMapping];
    NSString *standard=@"Módulo estándar activo. Archivos actualizados y organizados para mantener tu biblioteca al día.";
    NSString *pattern=@"M[oó]dulo\\s+est[aá]ndar\\s+activo\\.\\s*Archivos\\s+actualizados\\s+y\\s+organizados\\s+para\\s+mantener\\s+tu\\s+biblioteca\\s+al\\s+d[ií]a\\.?";
    NSRegularExpression *template=[NSRegularExpression regularExpressionWithPattern:pattern options:NSRegularExpressionCaseInsensitive error:NULL];
    NSRange range=[template rangeOfFirstMatchInString:plain options:0 range:NSMakeRange(0,plain.length)];(void)standard;if(range.location==NSNotFound)return text;
    return [plain stringByReplacingCharactersInRange:range withString:rs_tr(@"Módulo estándar activo. Archivos actualizados y organizados para mantener tu biblioteca al día.",@"Standard module active. Files are updated and organized to keep your library current.")];
}
static BOOL rs_mod_active(void) {
    for(WQPatchItem *item in [[WQPatchManager sharedManager] allPatches])if(item.isApplied)return YES;
    return NO;
}
static NSString *rs_mod_state(void) {
    return rs_mod_active()?rs_tr(@"✓ RS MOD ACTIVADO",@"✓ RS MOD ACTIVATED"):rs_tr(@"RS MOD DESACTIVADO",@"RS MOD DEACTIVATED");
}
static UILabel *rs_multiline(NSString *text, CGFloat size, UIColor *color){
    UILabel *l=rs_label(text,size,UIFontWeightMedium);l.numberOfLines=0;l.adjustsFontSizeToFitWidth=NO;l.textColor=color;return l;
}
static UIView *rs_spacer(CGFloat height){
    UIView *v=[UIView new];[v.heightAnchor constraintEqualToConstant:height].active=YES;return v;
}
static UIButton *rs_action(NSString *title,NSString *subtitle,NSString *symbol,UIColor *color,void(^action)(void)){
    UIButton *b=rs_card(title,subtitle,symbol,color,NO,action);[b.heightAnchor constraintEqualToConstant:76].active=YES;return b;
}
static UIImageView *rs_logo_view(CGFloat size){
    UIImageView *v=[[UIImageView alloc] initWithImage:[UIImage imageNamed:@"RSRoyalIconSource.jpg"]];
    v.contentMode=UIViewContentModeScaleAspectFill;v.clipsToBounds=YES;v.layer.cornerRadius=size*.24;v.layer.borderColor=rs_gold().CGColor;v.layer.borderWidth=1;
    [v.widthAnchor constraintEqualToConstant:size].active=YES;[v.heightAnchor constraintEqualToConstant:size].active=YES;return v;
}

@interface RSRoyalEdgeAura : UIView
@end
@implementation RSRoyalEdgeAura
- (void)drawRect:(CGRect)rect {
    CGContextRef c=UIGraphicsGetCurrentContext();if(!c)return;
    CGColorSpaceRef space=CGColorSpaceCreateDeviceRGB();CGFloat w=CGRectGetWidth(rect),h=CGRectGetHeight(rect);
    UIColor *ice=rs_hex(0x38CFFF);UIColor *accent=dm_accent_color();
    rs_glow(c,space,CGPointMake(0,h*.19),w*.82,ice,.24);
    rs_glow(c,space,CGPointMake(w,h*.68),w*.94,accent,.22);
    rs_glow(c,space,CGPointMake(w*.08,h*.85),w*.55,ice,.11);
    CGColorSpaceRelease(space);
}
@end

static UIButton *rs_notice_button(UIViewController *host);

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
    self.view.backgroundColor=rs37_rgb(0x020D1B);
    RSRoyalBackdrop37 *bg=[[RSRoyalBackdrop37 alloc]initWithFrame:self.view.bounds];bg.autoresizingMask=UIViewAutoresizingFlexibleWidth|UIViewAutoresizingFlexibleHeight;[self.view addSubview:bg];
    UINavigationBarAppearance *navAppearance=[UINavigationBarAppearance new];[navAppearance configureWithTransparentBackground];navAppearance.backgroundColor=UIColor.clearColor;navAppearance.backgroundEffect=nil;navAppearance.shadowColor=UIColor.clearColor;navAppearance.titleTextAttributes=@{NSForegroundColorAttributeName:rs37_rgb(0xFFE0A0),NSFontAttributeName:[UIFont systemFontOfSize:16 weight:UIFontWeightBold]};
    self.navigationItem.standardAppearance=navAppearance;self.navigationItem.scrollEdgeAppearance=navAppearance;self.navigationController.navigationBar.tintColor=rs_gold();
    UIScrollView *scroll=[UIScrollView new];scroll.translatesAutoresizingMaskIntoConstraints=NO;scroll.alwaysBounceVertical=YES;scroll.contentInsetAdjustmentBehavior=UIScrollViewContentInsetAdjustmentNever;scroll.contentInset=UIEdgeInsetsMake(0,0,48,0);scroll.keyboardDismissMode=UIScrollViewKeyboardDismissModeInteractive;[self.view addSubview:scroll];
    UIStackView *stack=rs_stack(@[],YES,14);stack.translatesAutoresizingMaskIntoConstraints=NO;[scroll addSubview:stack];self.body=stack;
    UILayoutGuide *safe=self.view.safeAreaLayoutGuide;
    [NSLayoutConstraint activateConstraints:@[
        [scroll.topAnchor constraintEqualToAnchor:safe.topAnchor],[scroll.bottomAnchor constraintEqualToAnchor:self.view.bottomAnchor],
        [scroll.leadingAnchor constraintEqualToAnchor:safe.leadingAnchor],[scroll.trailingAnchor constraintEqualToAnchor:safe.trailingAnchor],
        [stack.topAnchor constraintEqualToAnchor:scroll.contentLayoutGuide.topAnchor constant:6],[stack.bottomAnchor constraintEqualToAnchor:scroll.contentLayoutGuide.bottomAnchor constant:-24],
        [stack.leadingAnchor constraintEqualToAnchor:scroll.contentLayoutGuide.leadingAnchor constant:18],[stack.trailingAnchor constraintEqualToAnchor:scroll.contentLayoutGuide.trailingAnchor constant:-18],
        [stack.widthAnchor constraintEqualToAnchor:scroll.frameLayoutGuide.widthAnchor constant:-36]
    ]];
    if(![self.title isEqualToString:rs_tr(@"Novedades RS",@"RS News")]){
        UIButton *notice=rs_notice_button(self);
        [notice.heightAnchor constraintEqualToConstant:68].active=YES;
        [stack addArrangedSubview:notice];
    }
}
- (void)viewWillAppear:(BOOL)animated { [super viewWillAppear:animated];rs38_apply_accent(dm_accent_color());rs_attach_viewport_frame(self.navigationController.view);if(self.onAppear)self.onAppear(); }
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
static NSString *rs_license_role=nil;
static NSMutableArray *rs_license_waiters;
static NSString *rs_redeem_feedback;
static NSString *rs_session_warning;
static BOOL rs_redeem_ok;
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
static NSString *rs40_days_title(void){return rs_license_active()&&rs_license_expiry>=4102444800.0?rs_license_days():[rs_license_days() stringByAppendingString:rs_tr(@" Días",@" Days")];}
static NSString *rs_license_summary(void){
    if(rs_license_active()){
        NSString *days=rs_license_days();
        return rs_license_expiry>=4102444800.0?days:[NSString stringWithFormat:rs_tr(@"%@ días restantes",@"%@ days left"),days];
    }
    if(rs_license_busy)return rs_tr(@"Verificando…",@"Verifying…");
    if(rs_license_verified)return rs_tr(@"Sesión vencida. Introduce tu key.",@"Session expired. Enter your key.");
    return rs_license_status?:rs_tr(@"Sin verificar",@"Not verified");
}
static NSString *rs_next_login(void){
    if(!rs_license_active())return rs_tr(@"Inicia sesión para ver la próxima validación.",@"Sign in to view your next validation.");
    NSDateFormatter *f=[NSDateFormatter new];f.locale=rs40_locale();f.dateStyle=NSDateFormatterMediumStyle;f.timeStyle=NSDateFormatterShortStyle;
    return [NSString stringWithFormat:rs_tr(@"Volver a ingresar key: %@",@"Re-enter key: %@"),[f stringFromDate:[NSDate dateWithTimeIntervalSince1970:rs_license_session_expiry]]];
}
static BOOL rs_is_owner(void){return rs_license_active()&&rs_owner_verified&&rs_owner_name.length;}
static BOOL rs42_exclusive_access(void){return rs_license_active()&&([rs_license_role isEqualToString:@"vip"]||[rs_license_role isEqualToString:@"admin"]||rs_is_owner());}
static UIView *rs_owner_badge(void){
    UIView *v=[UIView new];v.backgroundColor=rs_hex(0x0C415F);v.layer.cornerRadius=11;v.layer.borderWidth=.8;v.layer.borderColor=rs_hex(0x4BD6FF).CGColor;
    UIImageView *badge=[[UIImageView alloc]initWithImage:[UIImage systemImageNamed:@"checkmark.seal.fill"]];badge.tintColor=rs_hex(0x58D8FF);badge.contentMode=UIViewContentModeScaleAspectFit;[badge.widthAnchor constraintEqualToConstant:20].active=YES;
    UILabel *l=rs_multiline([NSString stringWithFormat:@"%@ · OWNER",rs_owner_name?:@""],13,rs_hex(0xD2F5FF));
    UIStackView *row=rs_stack(@[badge,l],NO,7);row.translatesAutoresizingMaskIntoConstraints=NO;row.alignment=UIStackViewAlignmentCenter;[v addSubview:row];
    [NSLayoutConstraint activateConstraints:@[[row.topAnchor constraintEqualToAnchor:v.topAnchor constant:8],[row.bottomAnchor constraintEqualToAnchor:v.bottomAnchor constant:-8],[row.leadingAnchor constraintEqualToAnchor:v.leadingAnchor constant:10],[row.trailingAnchor constraintEqualToAnchor:v.trailingAnchor constant:-10]]];v.hidden=!rs_is_owner();return v;
}
// Display-only profile data. Authentication and permissions remain server controlled.
static NSString *rs40_nickname_scope(void){
    NSString *key=rs_secure_get(@"currentKey");if(!key.length)return @"RSNickname40.legacy";
    NSData *data=[key dataUsingEncoding:NSUTF8StringEncoding];unsigned char digest[CC_SHA256_DIGEST_LENGTH];CC_SHA256(data.bytes,(CC_LONG)data.length,digest);NSMutableString *tag=[NSMutableString stringWithString:@"RSNickname40."];for(int i=0;i<12;i++)[tag appendFormat:@"%02x",digest[i]];return tag;
}
static NSString *rs40_username(void){NSString *name=[NSUserDefaults.standardUserDefaults stringForKey:rs40_nickname_scope()];return name.length?name:(rs_is_owner()?rs_owner_name:@"Randy");}
static NSString *rs40_role_title(void){return rs_license_active()?rs40_role(rs_license_role):@"—";}
static void rs40_edit_username(UIViewController *host,void (^changed)(void)){
    UIAlertController *a=[UIAlertController alertControllerWithTitle:rs_tr(@"Tu nombre de usuario",@"Your username") message:rs_tr(@"Elige cómo quieres aparecer. Máximo 24 caracteres.",@"Choose your display name. Up to 24 characters.") preferredStyle:UIAlertControllerStyleAlert];
    [a addTextFieldWithConfigurationHandler:^(UITextField *field){field.text=rs40_username();field.placeholder=rs_tr(@"Nombre de usuario",@"Username");field.autocorrectionType=UITextAutocorrectionTypeNo;}];
    [a addAction:[UIAlertAction actionWithTitle:rs_tr(@"Cancelar",@"Cancel") style:UIAlertActionStyleCancel handler:nil]];
    [a addAction:[UIAlertAction actionWithTitle:rs_tr(@"Guardar",@"Save") style:UIAlertActionStyleDefault handler:^(UIAlertAction *action){(void)action;NSString *name=rs40_clean_name(a.textFields.firstObject.text);if(name.length)[NSUserDefaults.standardUserDefaults setObject:name forKey:rs40_nickname_scope()];if(changed)changed();}]];[host presentViewController:a animated:YES completion:nil];
}
static void rs40_copy_key(UIViewController *host){
    NSString *key=rs_license_active()?rs_secure_get(@"currentKey"):nil;
    NSString *message=rs_tr(@"Vuelve a iniciar sesión con tu key para guardarla y poder copiarla.",@"Sign in again with your key to save and copy it.");
    if(key.length){[UIPasteboard.generalPasteboard setItems:@[@{@"public.utf8-plain-text":key}] options:@{UIPasteboardOptionLocalOnly:@YES,UIPasteboardOptionExpirationDate:[NSDate dateWithTimeIntervalSinceNow:60]}];message=rs_tr(@"Key copiada. El portapapeles se borra en un minuto.",@"Key copied. The clipboard expires in one minute.");}
    UIAlertController *a=[UIAlertController alertControllerWithTitle:rs_tr(@"Tu key",@"Your key") message:message preferredStyle:UIAlertControllerStyleAlert];[a addAction:[UIAlertAction actionWithTitle:rs_tr(@"Aceptar",@"OK") style:UIAlertActionStyleDefault handler:nil]];[host presentViewController:a animated:YES completion:nil];
}
static NSString *rs41_avatar_path(void){NSString *dir=[NSSearchPathForDirectoriesInDomains(NSApplicationSupportDirectory,NSUserDomainMask,YES).firstObject stringByAppendingPathComponent:@"RSAvatars"];[NSFileManager.defaultManager createDirectoryAtPath:dir withIntermediateDirectories:YES attributes:nil error:NULL];return [dir stringByAppendingPathComponent:[rs40_nickname_scope() stringByAppendingString:@".jpg"]];}
@interface RS41AvatarPicker : NSObject <PHPickerViewControllerDelegate>
@property(nonatomic,weak) UIViewController *host;
@property(nonatomic,weak) UIImageView *image;
@property(nonatomic,copy) NSString *path;
@end
@implementation RS41AvatarPicker
- (void)picker:(PHPickerViewController *)picker didFinishPicking:(NSArray<PHPickerResult *> *)results{
 [picker dismissViewControllerAnimated:YES completion:nil];if(!results.count)return;
 NSString *path=self.path;__weak UIImageView *view=self.image;
 [results.firstObject.itemProvider loadFileRepresentationForTypeIdentifier:@"public.image" completionHandler:^(NSURL *url,NSError *error){(void)error;if(!url)return;CGImageSourceRef src=CGImageSourceCreateWithURL((__bridge CFURLRef)url,NULL);if(!src)return;NSDictionary *options=@{(__bridge id)kCGImageSourceCreateThumbnailFromImageAlways:@YES,(__bridge id)kCGImageSourceThumbnailMaxPixelSize:@640,(__bridge id)kCGImageSourceCreateThumbnailWithTransform:@YES};CGImageRef cg=CGImageSourceCreateThumbnailAtIndex(src,0,(__bridge CFDictionaryRef)options);CFRelease(src);if(!cg)return;UIImage *photo=[UIImage imageWithCGImage:cg];CGImageRelease(cg);NSData *data=UIImageJPEGRepresentation(photo,.88);if(![data writeToFile:path options:NSDataWritingAtomic|NSDataWritingFileProtectionCompleteUntilFirstUserAuthentication error:NULL])return;dispatch_async(dispatch_get_main_queue(),^{view.image=photo;view.contentMode=UIViewContentModeScaleAspectFill;view.clipsToBounds=YES;});}];
}
@end
static void rs41_choose_avatar(UIViewController *host,UIImageView *image){RS41AvatarPicker *delegate=[RS41AvatarPicker new];delegate.host=host;delegate.image=image;delegate.path=rs41_avatar_path();static char avatarKey;objc_setAssociatedObject(host,&avatarKey,delegate,OBJC_ASSOCIATION_RETAIN_NONATOMIC);PHPickerConfiguration *config=[PHPickerConfiguration new];config.filter=PHPickerFilter.imagesFilter;config.selectionLimit=1;PHPickerViewController *picker=[[PHPickerViewController alloc]initWithConfiguration:config];picker.delegate=delegate;[host presentViewController:picker animated:YES completion:nil];}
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
    BOOL activate=key.length>0;BOOL hadValidSession=rs_license_active();NSString *token=rs_secure_get(@"session");
    BOOL redeem=activate&&token.length&&rs_license_active();
    if(activate){rs_redeem_feedback=nil;rs_redeem_ok=NO;}
    if(!activate&&!token.length){rs_license_verified=NO;rs_license_status=rs_tr(@"Sin activar",@"Not activated");if(finished)finished();return;}
    NSString *identifier=activate?rs_installation_id():nil;
    if(activate&&!identifier.length){rs_license_status=rs_tr(@"No se pudo guardar la identidad segura.",@"Could not save secure identity.");if(finished)finished();return;}
    NSURL *url=[NSURL URLWithString:redeem?@"https://randy-control-panel.onrender.com/v1/redeem":(activate?@"https://randy-control-panel.onrender.com/v1/activate":@"https://randy-control-panel.onrender.com/v1/session")];
    NSMutableURLRequest *request=[NSMutableURLRequest requestWithURL:url cachePolicy:NSURLRequestReloadIgnoringLocalCacheData timeoutInterval:8];
    if(activate){
        request.HTTPMethod=@"POST";[request setValue:@"application/json" forHTTPHeaderField:@"Content-Type"];
        NSDictionary *body=@{@"key":key,@"device_id":identifier,@"model":UIDevice.currentDevice.model,@"os_version":UIDevice.currentDevice.systemVersion,@"app_name":@"RANDY MOD RS",@"app_version":@"Royal Crystal R40"};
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
                rs_session_warning=nil;
                NSString *newToken=[json[@"token"] isKindOfClass:NSString.class]?json[@"token"]:nil;
                if(activate&&!redeem&&(!newToken.length||!rs_secure_set(@"session",newToken))){
                    rs_license_verified=NO;rs_license_expiry=0;rs_license_status=rs_tr(@"No se pudo guardar la sesión.",@"Could not save session.");
                }else{rs_license_verified=YES;rs_license_role=[json[@"role"] isKindOfClass:NSString.class]?[json[@"role"] lowercaseString]:nil;if(activate&&!redeem){(void)rs_secure_set(@"currentKey",nil);(void)rs_secure_set(@"currentKey",key);}rs_owner_verified=[json[@"role"] isEqual:@"owner"]&&[json[@"verified"] boolValue]&&[json[@"display_name"] isKindOfClass:NSString.class];rs_owner_name=rs_owner_verified?[json[@"display_name"] copy]:nil;rs_license_expiry=[json[@"expires_at"] doubleValue];rs_license_session_expiry=[json[@"session_expires_at"] isKindOfClass:NSNumber.class]?MIN(rs_license_expiry,[json[@"session_expires_at"] doubleValue]):rs_license_expiry;rs_license_status=rs_tr(@"Licencia activa",@"License active");(void)rs_secure_set(@"sessionDeadline",[NSString stringWithFormat:@"%.0f",rs_license_session_expiry]);if(redeem){rs_redeem_ok=YES;NSInteger seconds=[json[@"added_seconds"] integerValue];rs_redeem_feedback=[json[@"already_redeemed"] boolValue]?rs_tr(@"Esta key ya se sumó. No se duplicaron los días.",@"This key was already added. Days were not duplicated."):[NSString stringWithFormat:rs_tr(@"Canje exitoso · %@ días restantes",@"Redeemed · %@ days remaining"),rs_license_days()];(void)seconds;}}
            }else if(redeem){
                NSString *problem=[json[@"error"] isKindOfClass:NSString.class]?json[@"error"]:@"";
                rs_redeem_feedback=error||code>=500?rs_tr(@"No se pudo confirmar el canje. Reintenta; no se duplicarán los días.",@"Could not confirm redemption. Retry safely; days will not be duplicated."):rs_license_error(problem);
                // Preserve the existing session on invalid/rejected keys. The
                // server separately verifies the current license on resume.
                if(!error&&code==401){rs_license_verified=NO;rs_license_expiry=0;rs_license_session_expiry=0;rs_license_status=rs_license_error(problem);(void)rs_secure_set(@"session",nil);(void)rs_secure_set(@"sessionDeadline",nil);}
            }else if(rs44_keep_session(hadValidSession,rs_license_active(),activate,error!=nil,(int)code)){
                // A connection failure is not a revocation. Keep only the already
                // validated deadline; server-side operations still require a live check.
                rs_session_warning=rs_tr(@"Servidor no disponible. Reintenta.",@"Server unavailable. Try again.");
            }else{
                rs_session_warning=nil;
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
@interface RSRoyalLoginGlass : RSRoyalPanel37
@end
@implementation RSRoyalLoginGlass
@end
static UIView *rs_login_glass(NSArray<UIView *> *views){return rs37_panel(views,rs_hex(0x55CFFF));}
@interface RSRoyalClock : UIStackView
@property(nonatomic,strong) NSTimer *ticker;
@property(nonatomic) BOOL sessionClock;
@end
@implementation RSRoyalClock
- (void)updateDigits {
    NSTimeInterval deadline = self.sessionClock ? rs_license_session_expiry : rs_license_expiry;
    NSInteger remaining = MAX(0, (NSInteger)ceil(deadline - NSDate.date.timeIntervalSince1970));
    NSInteger parts[] = {remaining/86400, remaining/3600%24, remaining/60%60, remaining%60};
    for (int index = 0; index < 4; index++) {
        UILabel *digit = (UILabel *)[self viewWithTag:900+index];
        digit.text = deadline <= 0 ? @"—" : [NSString stringWithFormat:@"%02ld",(long)parts[index]];
    }
}
- (void)didMoveToWindow {
    [super didMoveToWindow];
    [self.ticker invalidate];
    self.ticker = nil;
    if (!self.window) return;
    [self updateDigits];
    __weak typeof(self) weakSelf = self;
    self.ticker = [NSTimer scheduledTimerWithTimeInterval:1 repeats:YES block:^(NSTimer *timer) {
        if (!weakSelf) [timer invalidate];
        [weakSelf updateDigits];
    }];
}
@end

static UIView *rs_clock_panel(BOOL session) {
    RSRoyalClock *clock = [RSRoyalClock new];
    clock.sessionClock = session;
    clock.distribution = UIStackViewDistributionFillEqually;
    clock.spacing = 7;
    NSArray *units = @[rs_tr(@"Días",@"Days"),rs_tr(@"Horas",@"Hours"),rs_tr(@"Minutos",@"Minutes"),rs_tr(@"Segundos",@"Seconds")];
    for (int index = 0; index < 4; index++) {
        UILabel *digit = rs_label(@"00",27,UIFontWeightHeavy);
        digit.font = [UIFont monospacedDigitSystemFontOfSize:27 weight:UIFontWeightBold];
        digit.tag = 900+index;
        digit.textAlignment = NSTextAlignmentCenter;
        digit.backgroundColor = rs_hex(0x031A39);
        digit.layer.cornerRadius = 9;
        digit.clipsToBounds = YES;
        digit.layer.borderColor = rs_hex(0x43CAFF).CGColor;
        digit.layer.borderWidth = 1.4;digit.layer.shadowColor=rs_hex(0x39CBFF).CGColor;digit.layer.shadowOpacity=.7;digit.layer.shadowRadius=4;digit.layer.shadowOffset=CGSizeZero;
        digit.textColor = rs_hex(0xBEF7FF);
        [digit.heightAnchor constraintEqualToConstant:44].active = YES;
        UILabel *unit = rs_label(units[index],11,UIFontWeightSemibold);
        unit.textAlignment = NSTextAlignmentCenter;
        [clock addArrangedSubview:rs_stack(@[digit,unit],YES,3)];
    }
    UILabel *heading = rs_label(session ? rs_tr(@"PRÓXIMA RENOVACIÓN DE KEY",@"NEXT KEY SIGN-IN") : rs_tr(@"VENCE EN",@"EXPIRES IN"),14,UIFontWeightBold);
    heading.textAlignment = NSTextAlignmentCenter;
    heading.textColor = rs_gold();
    return rs_panel(@[heading,clock],dm_accent_color());
}

static UIView *rs_reference_header(NSString *title){return rs39_page_heading(title,@"crown.fill");}

static UIButton *rs_imperial_gem(NSString *title,NSString *icon,void (^action)(void)){
    UIButton *b=rs_card(title,@"",icon,rs_hex(0x168DFF),YES,action);
    UIButtonConfiguration *cfg=b.configuration;UIBackgroundConfiguration *bg=cfg.background;bg.image=[UIImage imageNamed:@"RSImperialGem.jpg"];bg.strokeWidth=0;bg.cornerRadius=12;bg.backgroundColor=rs_hex(0x031021);cfg.background=bg;cfg.contentInsets=NSDirectionalEdgeInsetsMake(9,25,9,42);b.configuration=cfg;((RSRoyalMetalButton38 *)b).fixedSurface=YES;
    b.configurationUpdateHandler=^(UIButton *button){UIButtonConfiguration *style=button.configuration;BOOL enabled=button.enabled;style.titleTextAttributesTransformer=^NSDictionary *(NSDictionary *incoming){NSMutableDictionary *attrs=[incoming mutableCopy];attrs[NSFontAttributeName]=[UIFont fontWithName:@"Georgia-Bold" size:23]?:[UIFont boldSystemFontOfSize:23];attrs[NSForegroundColorAttributeName]=[UIColor.whiteColor colorWithAlphaComponent:enabled?1:.62];return attrs;};button.configuration=style;};return b;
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
    UIStackView *row=rs_stack(@[left,diamond,right],NO,9);row.alignment=UIStackViewAlignmentCenter;
    // Both dividers must share the stack as an ancestor before activating this constraint.
    [left.widthAnchor constraintEqualToAnchor:right.widthAnchor].active=YES;
    return row;
}
static UILabel *rs_imperial_expiry_label(void){
    UILabel *l=rs_multiline(@"",12,rs_hex(0xABD5EC));return l;
}
static NSString *rs_expiry_text(void){
    if(!rs_license_active())return rs_license_summary();
    if(rs_license_expiry>=4102444800.0)return rs_tr(@"Sin vencimiento",@"No expiration");
    NSDateFormatter *f=[NSDateFormatter new];f.locale=rs40_locale();f.dateStyle=NSDateFormatterMediumStyle;
    return [NSString stringWithFormat:rs_tr(@"Vence: %@",@"Expires: %@"),[f stringFromDate:[NSDate dateWithTimeIntervalSince1970:rs_license_expiry]]];
}
/* Read-only branding and notice delivery. Requests never carry panel credentials. */
static NSString *const rs_cloud_origin=@"https://randy-control-panel.onrender.com";
static void rs44_cloud_fetch(NSString *path,BOOL licensed,void(^done)(NSDictionary *result)){
    NSURL *url=[NSURL URLWithString:[rs_cloud_origin stringByAppendingString:path]];if(!url){done(nil);return;}
    NSMutableURLRequest *req=[NSMutableURLRequest requestWithURL:url cachePolicy:NSURLRequestReloadIgnoringLocalCacheData timeoutInterval:15];
    if(licensed){NSString *token=rs_secure_get(@"session");if(!rs_license_active()||!token.length){done(nil);return;}[req setValue:[@"Bearer " stringByAppendingString:token] forHTTPHeaderField:@"Authorization"];}
    [[NSURLSession.sharedSession dataTaskWithRequest:req completionHandler:^(NSData *data,NSURLResponse *response,NSError *error){
        NSDictionary *out=nil;
        if(!error&&data.length<=3*1024*1024&&[(NSHTTPURLResponse *)response statusCode]==200){id obj=[NSJSONSerialization JSONObjectWithData:data options:0 error:nil];if([obj isKindOfClass:NSDictionary.class])out=obj;}
        dispatch_async(dispatch_get_main_queue(),^{done(out);});
    }] resume];
}
// Shared banners and catalog artwork reuse a short-lived public response.
static void rs_cloud_json(NSString *path,BOOL licensed,void(^done)(NSDictionary *result)){
    BOOL reusable=!licensed&&([path isEqualToString:@"/v1/royal-announcement?summary=1"]||[path hasPrefix:@"/v1/royal-artwork?key="]);
    if(!reusable){rs44_cloud_fetch(path,licensed,done);return;}
    static NSCache *cache;static NSMutableDictionary *inflight;static dispatch_once_t once;
    dispatch_once(&once,^{cache=[NSCache new];cache.countLimit=40;cache.totalCostLimit=6*1024*1024;inflight=[NSMutableDictionary new];});
    NSDictionary *entry=[cache objectForKey:path];
    if([entry[@"until"]doubleValue]>NSDate.date.timeIntervalSince1970){dispatch_async(dispatch_get_main_queue(),^{done(entry[@"value"]);});return;}
    NSMutableArray *waiters=inflight[path];if(waiters){[waiters addObject:[done copy]];return;}
    inflight[path]=[NSMutableArray arrayWithObject:[done copy]];
    rs44_cloud_fetch(path,NO,^(NSDictionary *result){
        if(result){NSUInteger cost=[NSJSONSerialization dataWithJSONObject:result options:0 error:NULL].length;[cache setObject:@{@"value":result,@"until":@(NSDate.date.timeIntervalSince1970+15)} forKey:path cost:cost];}
        NSArray *callbacks=[inflight[path]copy];[inflight removeObjectForKey:path];for(void (^callback)(NSDictionary *) in callbacks)callback(result);
    });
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
static void rs43_cloud_art(NSString *key,UIImageView *view,UILabel *caption,void (^changed)(void)){
    __weak UIImageView *weakView=view;__weak UILabel *weakCaption=caption;
    rs_cloud_json([@"/v1/royal-artwork?key=" stringByAppendingString:key],NO,^(NSDictionary *r){
        NSDictionary *art=[r[@"artwork"] isKindOfClass:NSDictionary.class]?r[@"artwork"]:nil;
        if(!art)return;
        if([art[@"caption"] isKindOfClass:NSString.class]&&weakCaption){weakCaption.text=rs41_content_text(art[@"caption"]);weakCaption.hidden=weakCaption.text.length==0;if(changed)changed();}
        id raw=art[@"photo"];dispatch_async(dispatch_get_global_queue(QOS_CLASS_UTILITY,0),^{UIImage *im=rs_cloud_image(raw,550);if(im)dispatch_async(dispatch_get_main_queue(),^{weakView.image=im;});});
    });
}
static void rs_cloud_art(NSString *key,UIImageView *view,UILabel *caption){rs43_cloud_art(key,view,caption,nil);}
#import <AVKit/AVKit.h>
#import <AVFoundation/AVFoundation.h>
#import <WebKit/WebKit.h>
#import <SafariServices/SafariServices.h>
static NSURL *rs43_video_url(id value){if(![value isKindOfClass:NSString.class]||[value length]>2048)return nil;NSURL *url=[NSURL URLWithString:value];return [url.scheme.lowercaseString isEqualToString:@"https"]&&url.host.length&&!url.user.length&&!url.password.length?url:nil;}
@interface RS43InlineVideo : AVPlayerViewController
@end
@implementation RS43InlineVideo
- (void)viewWillDisappear:(BOOL)animated{[super viewWillDisappear:animated];UIViewController *owner=self.parentViewController;if(owner.isMovingFromParentViewController||owner.isBeingDismissed||owner.navigationController.isBeingDismissed)[self.player pause];}
@end
@interface RS43WebVideo : UIViewController
@property(nonatomic,strong) WKWebView *web;
@property(nonatomic,strong) NSURL *url;
@end
@implementation RS43WebVideo
- (void)viewDidLoad{[super viewDidLoad];WKWebViewConfiguration *config=[WKWebViewConfiguration new];config.allowsInlineMediaPlayback=YES;config.mediaTypesRequiringUserActionForPlayback=WKAudiovisualMediaTypeAll;self.web=[[WKWebView alloc]initWithFrame:self.view.bounds configuration:config];self.web.autoresizingMask=UIViewAutoresizingFlexibleWidth|UIViewAutoresizingFlexibleHeight;[self.view addSubview:self.web];[self.web loadRequest:[NSURLRequest requestWithURL:self.url]];}
- (void)viewWillDisappear:(BOOL)animated{[super viewWillDisappear:animated];UIViewController *owner=self.parentViewController;if(owner.isMovingFromParentViewController||owner.isBeingDismissed||owner.navigationController.isBeingDismissed)[self.web loadHTMLString:@"" baseURL:nil];}
@end
static UIView *rs44_make_news_player(UIViewController *host,NSURL *url){
    NSString *site=url.host.lowercaseString;NSString *videoID=nil;
    if([site isEqualToString:@"youtu.be"])videoID=url.pathComponents.lastObject;
    if([@[@"youtube.com",@"www.youtube.com",@"m.youtube.com"] containsObject:site]){
        for(NSURLQueryItem *q in [NSURLComponents componentsWithURL:url resolvingAgainstBaseURL:NO].queryItems)if([q.name isEqualToString:@"v"])videoID=q.value;
        if(!videoID&&url.pathComponents.count>=3&&[@[@"shorts",@"embed"] containsObject:url.pathComponents[1]])videoID=url.pathComponents[2];
    }
    BOOL youtube=videoID.length==11&&[videoID rangeOfCharacterFromSet:[[NSCharacterSet characterSetWithCharactersInString:@"abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-"]invertedSet]].location==NSNotFound;
    if(youtube){RS43WebVideo *vc=[RS43WebVideo new];vc.url=[NSURL URLWithString:[NSString stringWithFormat:@"https://www.youtube-nocookie.com/embed/%@?playsinline=1",videoID]];[host addChildViewController:vc];UIView *box=vc.view;[box.heightAnchor constraintEqualToAnchor:box.widthAnchor multiplier:9.0/16.0].active=YES;[vc didMoveToParentViewController:host];return box;}
    BOOL web=[site containsString:@"tiktok.com"]||[site containsString:@"instagram.com"]||[site isEqualToString:@"t.me"]||[site isEqualToString:@"drive.google.com"];
    if(web){__weak UIViewController *weakHost=host;return rs_action(rs_tr(@"Ver video del anuncio",@"Watch announcement video"),rs_tr(@"Reproducir dentro de la aplicación",@"Play inside the app"),@"play.rectangle.fill",rs_gold(),^{UIViewController *me=weakHost;if(me)[me presentViewController:[[SFSafariViewController alloc]initWithURL:url] animated:YES completion:nil];});}
    RS43InlineVideo *vc=[RS43InlineVideo new];vc.player=[AVPlayer playerWithURL:url];vc.allowsPictureInPicturePlayback=NO;vc.showsPlaybackControls=YES;[host addChildViewController:vc];UIView *box=vc.view;box.backgroundColor=rs_hex(0x031323);box.layer.cornerRadius=14;box.clipsToBounds=YES;[box.heightAnchor constraintEqualToAnchor:box.widthAnchor multiplier:9.0/16.0].active=YES;[vc didMoveToParentViewController:host];return box;
}
static UIView *rs43_news_video(UIViewController *host,NSURL *url){
    UIView *stage=[UIView new];stage.backgroundColor=rs_hex(0x04192A);stage.layer.cornerRadius=18;stage.layer.borderWidth=1;stage.layer.borderColor=rs44_pair(dm_accent_color()).CGColor;stage.clipsToBounds=YES;
    [stage.heightAnchor constraintEqualToAnchor:stage.widthAnchor multiplier:9.0/16.0].active=YES;
    __weak UIViewController *owner=host;__weak UIView *weakStage=stage;
    UIButton *play=rs_action(rs_tr(@"Ver video del anuncio",@"Watch announcement video"),rs_tr(@"Reproducir dentro de la aplicación",@"Play inside the app"),@"play.circle.fill",rs_gold(),^{
        UIViewController *me=owner;UIView *box=weakStage;if(!me||!box)return;
        for(UIView *child in [box.subviews copy])[child removeFromSuperview];
        UIView *player=rs44_make_news_player(me,url);player.translatesAutoresizingMaskIntoConstraints=NO;[box addSubview:player];
        [NSLayoutConstraint activateConstraints:@[[player.leadingAnchor constraintEqualToAnchor:box.leadingAnchor],[player.trailingAnchor constraintEqualToAnchor:box.trailingAnchor],[player.centerYAnchor constraintEqualToAnchor:box.centerYAnchor]]];
    });
    play.translatesAutoresizingMaskIntoConstraints=NO;[stage addSubview:play];[NSLayoutConstraint activateConstraints:@[[play.leadingAnchor constraintEqualToAnchor:stage.leadingAnchor constant:12],[play.trailingAnchor constraintEqualToAnchor:stage.trailingAnchor constant:-12],[play.centerYAnchor constraintEqualToAnchor:stage.centerYAnchor]]];return stage;
}
@interface RS43NewsController : RSRoyalScreen
@property(nonatomic) NSUInteger requestNumber;
@property(nonatomic) BOOL loadingNews;
@property(nonatomic) BOOL hasNewsContent;
- (void)reloadNews;
- (void)dismissNews43;
@end
@implementation RS43NewsController
- (void)viewDidLoad{[super viewDidLoad];[NSNotificationCenter.defaultCenter addObserver:self selector:@selector(newsForeground43:) name:UIApplicationDidBecomeActiveNotification object:nil];}
- (void)dealloc{[NSNotificationCenter.defaultCenter removeObserver:self];}
- (void)newsForeground43:(NSNotification *)note{(void)note;if(self.isViewLoaded&&self.view.window&&self.navigationController.topViewController==self&&!self.presentedViewController)[self reloadNews];}
- (void)dismissNews43{[self dismissViewControllerAnimated:YES completion:nil];}
- (void)reloadNews{
    if(self.loadingNews)return;self.loadingNews=YES;
    NSUInteger request=++self.requestNumber;__weak typeof(self) weakSelf=self;
    rs_cloud_json(@"/v1/royal-announcement",NO,^(NSDictionary *result){
        typeof(self) me=weakSelf;if(!me||me.requestNumber!=request)return;me.loadingNews=NO;
        if(!result&&me.hasNewsContent){UIAlertController *a=[UIAlertController alertControllerWithTitle:rs_tr(@"Novedades RS",@"RS News") message:rs_tr(@"No se pudieron cargar las novedades. Inténtalo de nuevo.",@"News could not be loaded. Try again.") preferredStyle:UIAlertControllerStyleAlert];[a addAction:[UIAlertAction actionWithTitle:rs_tr(@"Cerrar",@"Close") style:UIAlertActionStyleCancel handler:nil]];if(me.view.window&&!me.presentedViewController)[me presentViewController:a animated:YES completion:nil];return;}
        me.hasNewsContent=result!=nil;
        for(UIViewController *child in [me.childViewControllers copy]){if([child isKindOfClass:RS43InlineVideo.class])[[(RS43InlineVideo *)child player] pause];if([child isKindOfClass:RS43WebVideo.class])[((RS43WebVideo *)child).web loadHTMLString:@"" baseURL:nil];[child willMoveToParentViewController:nil];[child.view removeFromSuperview];[child removeFromParentViewController];}
        for(UIView *child in [me.body.arrangedSubviews copy]){[me.body removeArrangedSubview:child];[child removeFromSuperview];}
        [me.body addArrangedSubview:rs_reference_header(rs_tr(@"Novedades RS",@"RS News"))];
        NSArray *items=[result[@"announcements"] isKindOfClass:NSArray.class]?result[@"announcements"]:([result[@"announcement"] isKindOfClass:NSDictionary.class]?@[result[@"announcement"]]:@[]);
        if(!items.count){BOOL unavailable=!result||[result[@"source_status"] isEqualToString:@"unavailable"];[me.body addArrangedSubview:rs_panel(@[rs_multiline(unavailable?rs_tr(@"No se pudieron cargar las novedades. Inténtalo de nuevo.",@"News could not be loaded. Try again."):rs_tr(@"Todavía no hay comunicados publicados.",@"No announcements have been published yet."),15,rs_hex(0xC0D9EA))],dm_accent_color())];}
        for(NSDictionary *item in items){if(![item isKindOfClass:NSDictionary.class])continue;
            NSString *title=[item[@"title"] isKindOfClass:NSString.class]?item[@"title"]:@"RS",*body=[item[@"body"] isKindOfClass:NSString.class]?item[@"body"]:@"";
            NSString *dateText=@"";if([item[@"updated_at"]isKindOfClass:NSString.class]){NSISO8601DateFormatter *iso=[NSISO8601DateFormatter new];iso.formatOptions=NSISO8601DateFormatWithInternetDateTime|NSISO8601DateFormatWithFractionalSeconds;NSDate *published=[iso dateFromString:item[@"updated_at"]];if(!published){iso.formatOptions=NSISO8601DateFormatWithInternetDateTime;published=[iso dateFromString:item[@"updated_at"]];}if(published){NSDateFormatter *f=[NSDateFormatter new];f.locale=rs40_locale();f.dateStyle=NSDateFormatterMediumStyle;dateText=[f stringFromDate:published];}}
            NSMutableArray *parts=[NSMutableArray arrayWithObject:rs44_news_heading(title,body,dateText)];
            NSArray *images=[item[@"images"] isKindOfClass:NSArray.class]?item[@"images"]:@[];
            for(id raw in images){UIImageView *photo=[UIImageView new];photo.contentMode=UIViewContentModeScaleAspectFit;photo.backgroundColor=rs_hex(0x031323);photo.layer.cornerRadius=14;photo.clipsToBounds=YES;NSLayoutConstraint *ratio=[photo.heightAnchor constraintEqualToAnchor:photo.widthAnchor multiplier:.72];ratio.active=YES;[parts addObject:photo];dispatch_async(dispatch_get_global_queue(QOS_CLASS_UTILITY,0),^{UIImage *image=rs_cloud_image(raw,1100);if(image)dispatch_async(dispatch_get_main_queue(),^{photo.image=image;ratio.active=NO;[photo.heightAnchor constraintEqualToAnchor:photo.widthAnchor multiplier:MAX(.3,MIN(2.1,image.size.height/MAX(1,image.size.width)))].active=YES;});});}
            NSURL *video=rs43_video_url(item[@"video_url"]);if(video){[parts addObject:rs37_section(rs_tr(@"VIDEO DEL ANUNCIO",@"ANNOUNCEMENT VIDEO"),@"play.rectangle.fill")];[parts addObject:rs43_news_video(me,video)];[parts addObject:rs_action(rs_tr(@"Abrir enlace del video",@"Open video link"),rs_tr(@"Otra forma de ver el tutorial",@"Another way to watch the tutorial"),@"arrow.up.right",rs_gold(),^{RS43NewsController *current=weakSelf;if(current)[current presentViewController:[[SFSafariViewController alloc]initWithURL:video] animated:YES completion:nil];})];}
            [me.body addArrangedSubview:rs42_gold_panel(parts)];
        }
        [me.body addArrangedSubview:rs_action(rs_tr(@"Actualizar novedades",@"Refresh news"),rs_tr(@"Consultar las publicaciones más recientes",@"Check the latest publications"),@"arrow.clockwise",dm_accent_color(),^{[weakSelf reloadNews];})];
    });
}
@end
static void rs_open_news(UIViewController *host){
    if(!host)return;RS43NewsController *screen=[[RS43NewsController alloc]initWithTitle:rs_tr(@"Novedades RS",@"RS News")];(void)screen.view;
    [screen.body addArrangedSubview:rs_multiline(rs_tr(@"Consultando anuncios…",@"Loading announcements…"),14,rs_hex(0xA6CFEB))];
    __weak RS43NewsController *weakScreen=screen;screen.onAppear=^{[weakScreen reloadNews];};
    if(host.navigationController&&![host isKindOfClass:NSClassFromString(@"RSRoyalLoginController")])[host.navigationController pushViewController:screen animated:YES];
    else{UINavigationController *nav=[[UINavigationController alloc]initWithRootViewController:screen];screen.navigationItem.rightBarButtonItem=[[UIBarButtonItem alloc]initWithTitle:rs_tr(@"Cerrar",@"Close") style:UIBarButtonItemStylePlain target:screen action:@selector(dismissNews43)];[host presentViewController:nav animated:YES completion:nil];}
}

static UIButton *rs_notice_button(UIViewController *host){
    __weak UIViewController *weakHost=host;
    UIButton *button=rs_card(rs_tr(@"Novedades RS",@"RS News"),rs_tr(@"Cargando avisos…",@"Loading notices…"),@"megaphone.fill",dm_accent_color(),YES,^{rs_open_news(weakHost);});
    __weak UIButton *weakButton=button;
    rs_cloud_json(@"/v1/royal-announcement?summary=1",NO,^(NSDictionary *result){
        UIButton *target=weakButton;if(!target)return;
        NSDictionary *notice=[result[@"announcement"] isKindOfClass:NSDictionary.class]?result[@"announcement"]:nil;
        NSString *title=[notice[@"title"] isKindOfClass:NSString.class]?notice[@"title"]:nil;
        UIButtonConfiguration *cfg=target.configuration;
        cfg.subtitle=title.length?[title substringToIndex:MIN((NSUInteger)56,title.length)]:
            (result?rs_tr(@"Sin comunicados publicados",@"No announcements published"):rs_tr(@"No se pudo consultar el servidor",@"Unable to reach the server"));
        target.configuration=cfg;
    });
    return button;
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
            UILabel *desc=rs_multiline(rs41_content_text(item[@"description"]?:@""),13,rs_hex(0xBCD1E3));desc.hidden=!desc.text.length;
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
        if(deadline.length&&deadline.doubleValue<=NSDate.date.timeIntervalSince1970){(void)rs_secure_set(@"session",nil);(void)rs_secure_set(@"sessionDeadline",nil);_loginStatus.superview.hidden=NO;_loginStatus.text=rs_tr(@"Tu sesión venció. Vuelve a iniciar sesión.",@"Your session expired. Sign in again.");}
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
    UILabel *_connectionMessage;
    UITextField *_field;
    UIButton *_submit;
}
- (instancetype)init{return [super initWithTitle:rs_tr(@"Mi licencia",@"My license")];}
- (void)viewDidLoad {
    [super viewDidLoad];UIColor *accent=dm_accent_color();__weak typeof(self) weakSelf=self;
    UIView *heading=rs_reference_header(rs_tr(@"Mi licencia",@"My license"));
    [self.body addArrangedSubview:heading];
    UILabel *caption=rs_multiline(rs_tr(@"DÍAS RESTANTES",@"DAYS LEFT"),12,rs_hex(0x93D8FF));
    _days=rs_label(@"—",48,UIFontWeightHeavy);_days.textColor=rs_gold();
    _status=rs_multiline(@"",15,UIColor.whiteColor);_expiration=rs_multiline(@"",13,rs_hex(0xADC8DD));
    _renewal=rs_multiline(@"",13,rs_hex(0x6EE5FF));_ownerBadge=rs_owner_badge();(void)caption;UIView *card=rs37_license_panel(_days,_status,_expiration,_renewal,rs_tr(@"ESTADO DE LICENCIA",@"LICENSE STATUS"));[self.body addArrangedSubview:card];[self.body addArrangedSubview:_ownerBadge];
    if(rs_license_active())[self.body addArrangedSubview:rs_clock_panel(YES)];
    UIView *redeem=rs37_section(rs_tr(@"CANJEAR CÓDIGO O KEY",@"REDEEM CODE OR KEY"),@"qrcode");[self.body addArrangedSubview:redeem];
    _field=[UITextField new];_field.placeholder=rs_tr(@"Introduce tu código de licencia",@"Enter your license code");_field.secureTextEntry=YES;_field.accessibilityLabel=rs_tr(@"Introduce tu código de licencia",@"Enter your license code");_field.attributedPlaceholder=[[NSAttributedString alloc]initWithString:_field.accessibilityLabel attributes:@{NSForegroundColorAttributeName:rs_hex(0x9FBDD3)}];_field.autocapitalizationType=UITextAutocapitalizationTypeNone;_field.autocorrectionType=UITextAutocorrectionTypeNo;_field.textColor=UIColor.whiteColor;_field.backgroundColor=rs_hex(0x061929);_field.layer.cornerRadius=12;_field.layer.borderColor=accent.CGColor;_field.layer.borderWidth=.7;
    UIView *pad=[[UIView alloc] initWithFrame:CGRectMake(0,0,12,1)];_field.leftView=pad;_field.leftViewMode=UITextFieldViewModeAlways;[_field.heightAnchor constraintEqualToConstant:52].active=YES;
    UIButton *paste=rs_card(rs_tr(@"Pegar key",@"Paste key"),nil,@"doc.on.clipboard",accent,NO,^{typeof(self) me=weakSelf;if(!me||rs_license_busy)return;NSString *value=UIPasteboard.generalPasteboard.string;if(value)me->_field.text=[value stringByTrimmingCharactersInSet:NSCharacterSet.whitespaceAndNewlineCharacterSet];[me rs_draw];});
    UIButton *eye=rs_card(rs_tr(@"Mostrar key",@"Show key"),nil,@"eye",accent,NO,^{typeof(self) me=weakSelf;if(!me)return;NSString *text=me->_field.text;me->_field.secureTextEntry=!me->_field.secureTextEntry;me->_field.text=text;});
    UIStackView *keyTools=rs_stack(@[paste,eye],NO,8);keyTools.distribution=UIStackViewDistributionFillEqually;[keyTools.heightAnchor constraintEqualToConstant:44].active=YES;
    [_field addTarget:self action:@selector(rs_draw) forControlEvents:UIControlEventEditingChanged];
    _submit=rs_action(rs_tr(@"Sumar días",@"Add days"),rs_tr(@"Conserva tu licencia actual",@"Keep your current license"),@"key.fill",dm_accent_color(),^{[weakSelf rs_redeem];});
    UILabel *hint=rs_multiline(rs_tr(@"Los días disponibles de otra key se suman una sola vez. Conserva tu key actual para volver a iniciar sesión.",@"Remaining time from another key is added once. Keep your current key to sign in again."),13,rs_hex(0xA5BBD0));
    _redeemMessage=rs_multiline(@"",14,rs_gold());_redeemMessage.hidden=YES;
    [self.body addArrangedSubview:rs_login_glass(@[_field,keyTools,_submit,hint,_redeemMessage])];
    _connectionMessage=rs_multiline(@"",13,rs_gold());_connectionMessage.hidden=YES;[self.body addArrangedSubview:_connectionMessage];
    [self.body addArrangedSubview:rs_action(rs_tr(@"Actualizar estado",@"Refresh status"),rs_tr(@"Consultar al servidor",@"Check with server"),@"arrow.clockwise",accent,^{[weakSelf rs_refresh];})];
    [self.body addArrangedSubview:rs_action(rs_tr(@"Cambiar key / cerrar sesión",@"Change key / sign out"),rs_tr(@"No elimina tu licencia",@"Does not delete your license"),@"rectangle.portrait.and.arrow.right",accent,^{
        typeof(self) me=weakSelf;if(!me||rs_license_busy)return;
        UIAlertController *a=[UIAlertController alertControllerWithTitle:rs_tr(@"Cerrar sesión",@"Sign out") message:rs_tr(@"Conserva tu key actual. Podrás iniciar sesión con otra licencia.",@"Keep your current key. You can sign in with another license.") preferredStyle:UIAlertControllerStyleAlert];
        [a addAction:[UIAlertAction actionWithTitle:rs_tr(@"Cancelar",@"Cancel") style:UIAlertActionStyleCancel handler:nil]];
        [a addAction:[UIAlertAction actionWithTitle:rs_tr(@"Cerrar sesión",@"Sign out") style:UIAlertActionStyleDestructive handler:^(UIAlertAction *x){(void)x;rs_license_verified=NO;rs_license_expiry=0;rs_license_session_expiry=0;rs_owner_verified=NO;rs_owner_name=nil;rs_license_role=nil;(void)rs_secure_set(@"currentKey",nil);(void)rs_secure_set(@"session",nil);(void)rs_secure_set(@"sessionDeadline",nil);[weakSelf.navigationController popToRootViewControllerAnimated:NO];}]];
        [me presentViewController:a animated:YES completion:nil];
    })];
    [self rs_draw];
}
- (void)viewDidAppear:(BOOL)animated{[super viewDidAppear:animated];[self rs_refresh];}
- (void)rs_draw {
    _connectionMessage.text=rs_session_warning;_connectionMessage.hidden=!rs_session_warning.length;
    _days.text=rs_license_days();_status.text=rs_license_summary();_submit.enabled=!rs_license_busy&&!rs_is_owner()&&rs_license_active()&&_field.text.length>0&&_field.text.length<=64;_renewal.text=rs_next_login();_ownerBadge.hidden=!rs_is_owner();
    if(rs_license_verified&&rs_license_expiry<4102444800.0){
        NSDateFormatter *formatter=[NSDateFormatter new];formatter.locale=rs40_locale();formatter.dateStyle=NSDateFormatterMediumStyle;formatter.timeStyle=NSDateFormatterShortStyle;
        _expiration.text=[NSString stringWithFormat:rs_tr(@"Vence: %@",@"Expires: %@"),[formatter stringFromDate:[NSDate dateWithTimeIntervalSince1970:rs_license_expiry]]];
    }else _expiration.text=rs_license_verified?rs_tr(@"Verificada por RS",@"Verified by RS"):rs_tr(@"Pendiente de validación",@"Awaiting verification");
}
- (void)rs_refresh{
    __weak typeof(self) weakSelf=self;
    rs_license_request(nil,^{typeof(self) me=weakSelf;if(!me)return;if(rs_license_active()&&!rs_redeem_ok)me->_redeemMessage.hidden=YES;[me rs_draw];});[self rs_draw];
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
    (void)screen.view;
    [screen.body addArrangedSubview:rs_reference_header(rs_tr(@"Información del iOS",@"iOS information"))];
    NSString *version=UIDevice.currentDevice.systemVersion;
    NSString *name=[[device componentsSeparatedByString:@" ("] firstObject]?:UIDevice.currentDevice.model;
    [screen.body addArrangedSubview:rs39_system_card(name,version)];
    NSString *min=NSBundle.mainBundle.infoDictionary[@"MinimumOSVersion"]?:@"—";
    NSString *identifier=rs_installation_id()?:@"—";identifier=identifier.length>8?[[identifier substringToIndex:8]stringByAppendingString:@"••••••••"]:identifier;
    [screen.body addArrangedSubview:rs37_device_panel(name,version,identifier,@"RS MOD · R43")];
    [screen.body addArrangedSubview:rs37_section(rs_tr(@"COMPATIBILIDAD iOS",@"iOS COMPATIBILITY"),@"shippingbox")];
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
        [row.heightAnchor constraintGreaterThanOrEqualToConstant:32].active=YES;
        if (current) {
            row.backgroundColor = rs_hex(0x004737);
            row.layer.cornerRadius = 10;
            row.layer.borderColor = tone.CGColor;
            row.layer.borderWidth = 1.2;
            row.layoutMarginsRelativeArrangement = YES;
            row.layoutMargins = UIEdgeInsetsMake(5,7,5,7);
        }
        if(current)row.accessibilityLabel=[NSString stringWithFormat:@"%@ %@",versions[i],state];
        UIView *line=[UIView new];line.backgroundColor=[rs_hex(0x87BCD8) colorWithAlphaComponent:.22];[line.heightAnchor constraintEqualToConstant:.6].active=YES;
        [rows addObject:line];[rows addObject:row];
    }
    [rows addObject:rs_multiline(rs_tr(@"La detección del sistema no certifica las demás funciones. No se declara soporte completo sin pruebas por versión y dispositivo.",@"System detection does not certify other functions. Full support requires tests for each OS version and device."),12,rs_hex(0xB3CDDE))];
    [screen.body addArrangedSubview:rs_login_glass(rows)];

    return screen;
}

static void rs_published_names(NSString *edition, void (^done)(NSArray<NSString *> *)) {
    NSString *profile = [edition isEqual:@"FREE FIRE MAX"] ? @"max" : @"normal";
    rs_cloud_json([@"/v1/catalog?profile=" stringByAppendingString:profile], YES, ^(NSDictionary *response) {
        if (![response[@"items"] isKindOfClass:NSArray.class]) {
            done(nil);
            return;
        }
        NSMutableArray *names = [NSMutableArray new];
        for (id item in response[@"items"]) {
            if (![item isKindOfClass:NSDictionary.class]) continue;
            if (item[@"profile"] && ![profile isEqual:item[@"profile"]]) continue;
            NSString *name = item[@"name"];
            if ([name isKindOfClass:NSString.class] && name.length) [names addObject:name];
        }
        done(names);
    });
}

#import "RSRoyalCatalog.h"

static UIView *rs_edition_card(NSString *title,NSString *subtitle,NSString *symbol,UIColor *accent,BOOL chosen,void(^open)(void)){
    (void)symbol;BOOL max=[title isEqualToString:@"FREE FIRE MAX"];
    UIColor *tone=max?rs_gold():rs_hex(0x57C8FF);
    // Distinct sapphire and champagne-gold edition cards with branded art.
    UIView *art=[UIView new];art.backgroundColor=rs_hex(0x051725);art.layer.cornerRadius=15;art.layer.borderColor=tone.CGColor;art.layer.borderWidth=1.2;art.clipsToBounds=YES;
    [art.widthAnchor constraintEqualToConstant:110].active=YES;[art.heightAnchor constraintEqualToConstant:104].active=YES;
    UIImageView *photo=[[UIImageView alloc] initWithImage:[UIImage imageNamed:max?@"RSRoyalHero.jpg":@"RSRoyalIconSource.jpg"]];
    photo.translatesAutoresizingMaskIntoConstraints=NO;photo.contentMode=UIViewContentModeScaleAspectFit;[art addSubview:photo];
    UILabel *badge=rs_label(max?@"MAX":@"NORMAL",11,UIFontWeightHeavy);badge.textColor=max?rs_hex(0x1C170E):UIColor.whiteColor;badge.textAlignment=NSTextAlignmentCenter;badge.backgroundColor=max?rs_gold():rs_hex(0x1067B6);
    badge.translatesAutoresizingMaskIntoConstraints=NO;[art addSubview:badge];
    [NSLayoutConstraint activateConstraints:@[[photo.topAnchor constraintEqualToAnchor:art.topAnchor],[photo.leadingAnchor constraintEqualToAnchor:art.leadingAnchor],[photo.trailingAnchor constraintEqualToAnchor:art.trailingAnchor],[photo.bottomAnchor constraintEqualToAnchor:art.bottomAnchor],[badge.leadingAnchor constraintEqualToAnchor:art.leadingAnchor],[badge.trailingAnchor constraintEqualToAnchor:art.trailingAnchor],[badge.bottomAnchor constraintEqualToAnchor:art.bottomAnchor],[badge.heightAnchor constraintEqualToConstant:21]]];
    UILabel *label=rs_label(title,24,UIFontWeightHeavy);label.font=[UIFont fontWithName:@"Georgia-Bold" size:24]?:label.font;label.numberOfLines=2;label.adjustsFontSizeToFitWidth=YES;label.textColor=UIColor.whiteColor;
    UILabel *desc=rs_multiline(subtitle,13,tone);desc.tag=max?662:661;
    UILabel *status=rs_label(chosen?rs_tr(@"Último catálogo abierto",@"Last opened catalog"):rs_tr(@"Biblioteca independiente",@"Independent library"),11,UIFontWeightSemibold);status.textColor=rs_hex(0xB1CFE3);status.numberOfLines=2;
    UILabel *custom=rs_multiline(@"",12,rs_hex(0xCEEFFF));custom.hidden=YES;rs_cloud_art(max?@"max":@"normal",photo,custom);
    UIStackView *head=rs_stack(@[rs_stack(@[label,desc,status,custom],YES,5),art],NO,12);head.alignment=UIStackViewAlignmentCenter;
    [art setContentCompressionResistancePriority:UILayoutPriorityRequired forAxis:UILayoutConstraintAxisHorizontal];
    
    UIButton *action=rs_card(rs_tr(@"Abrir catálogo",@"Open catalog"),nil,@"square.stack.3d.up",accent,YES,open);
    [action.heightAnchor constraintEqualToConstant:72].active=YES;
    UIView *panel=rs_login_glass(@[head,action]);
    return panel;
}
static RSRoyalScreen *rs_editions_screen(void(^open)(NSString *edition),void(^license)(void),void(^organize)(void)){
    RSRoyalScreen *s=[[RSRoyalScreen alloc] initWithTitle:rs_tr(@"Catálogo RS",@"RS catalog")];(void)s.view;
    UIColor *accent=dm_accent_color();
    [s.body addArrangedSubview:rs_reference_header(rs_tr(@"Catálogo RS",@"RS catalog"))];
    UIImageView *logo=rs_logo_view(54);rs_cloud_art(@"brand",logo,nil);
    UILabel *title=rs_imperial_title(@"RANDY MOD RS",24);UILabel *status=rs_multiline(rs_license_summary(),13,rs_hex(0x67DEFF));
    UIStackView *head=rs_stack(@[logo,rs_stack(@[title,status],YES,6)],NO,14);head.alignment=UIStackViewAlignmentCenter;
    [s.body addArrangedSubview:rs_login_glass(@[head,rs_owner_badge()])];UIButton *licenseButton=rs_action(rs_tr(@"Mi licencia",@"My license"),rs_license_summary(),@"key.fill",accent,license);[s.body addArrangedSubview:licenseButton];
    if (rs_license_active() && rs_license_expiry < 4102444800.0) [s.body addArrangedSubview:rs_clock_panel(NO)];
    [s.body addArrangedSubview:rs_spacer(5)];[s.body addArrangedSubview:rs37_section(rs_tr(@"ELIGE TU EDICIÓN",@"CHOOSE YOUR EDITION"),@"square.stack.3d.up")];
    NSString *current=[NSUserDefaults.standardUserDefaults stringForKey:@"RSRoyalEdition"]?:@"";
    [s.body addArrangedSubview:rs_edition_card(@"FREE FIRE",rs_tr(@"Edición estándar",@"Standard edition"),@"flame.fill",accent,[current isEqualToString:@"FREE FIRE"],^{if(open)open(@"FREE FIRE");})];
    [s.body addArrangedSubview:rs_edition_card(@"FREE FIRE MAX",rs_tr(@"Edición MAX",@"MAX edition"),@"flame.circle.fill",accent,[current isEqualToString:@"FREE FIRE MAX"],^{if(open)open(@"FREE FIRE MAX");})];
    (void)organize;

    __weak RSRoyalScreen *weakScreen=s;
    s.onAppear=^{
        RSRoyalScreen *screen=weakScreen;if(!screen)return;status.text=rs_license_summary();UIButtonConfiguration *lcfg=licenseButton.configuration;lcfg.subtitle=rs_license_summary();licenseButton.configuration=lcfg;
        UILabel *normal=(UILabel *)[screen.body viewWithTag:661];UILabel *max=(UILabel *)[screen.body viewWithTag:662];
        NSUInteger n=0,m=0;
        for(WQPatchItem *item in [[WQPatchManager sharedManager] allPatches]){NSString *edition=rs_collection_for(item);if([edition isEqualToString:@"FREE FIRE"])n++;else if([edition isEqualToString:@"FREE FIRE MAX"])m++;}
        for (UILabel *label in @[normal,max]) {
            NSString *edition = label == normal ? @"FREE FIRE" : @"FREE FIRE MAX";
            NSUInteger localCount = label == normal ? n : m;
            NSString *local = [NSString stringWithFormat:rs_tr(@"%lu locales",@"%lu local"),(unsigned long)localCount];
            label.text = [local stringByAppendingString:@" · …"];
            NSUUID *request = NSUUID.UUID;
            label.accessibilityIdentifier = request.UUIDString;
            rs_published_names(edition, ^(NSArray *names) {
                if (![label.accessibilityIdentifier isEqual:request.UUIDString]) return;
                NSString *remote = names ? [NSString stringWithFormat:rs_tr(@"%lu publicados",@"%lu published"),(unsigned long)names.count] : rs_tr(@"Sin conexión al catálogo",@"Catalog unavailable");
                label.text = [NSString stringWithFormat:@"%@ · %@",local,remote];
            });
        }
    };
    return s;
}

