#import <UIKit/UIKit.h>
#import <QuartzCore/QuartzCore.h>

// Theme adapters only. Network replies are fixtures and never reach production.
static NSString *WQLanguageDefaultsKey=@"WQLanguage";
static NSUInteger smokeAccent=0;
static NSArray *dm_accent_colors(void){return @[UIColor.systemBlueColor,UIColor.systemPurpleColor,UIColor.systemPinkColor,UIColor.systemYellowColor,UIColor.systemGreenColor,UIColor.cyanColor,UIColor.systemRedColor,UIColor.grayColor,UIColor.orangeColor,UIColor.purpleColor,UIColor.redColor,UIColor.greenColor];}
static NSUInteger dm_accent_index(void){return smokeAccent;}
static void dm_set_accent_index(NSUInteger i){smokeAccent=i;}
static UIColor *dm_accent_color(void){return dm_accent_colors()[smokeAccent];}
static NSInteger dm_theme(void){return 2;}
static BOOL dm_glass_enabled(void){return YES;}
static BOOL dm_colored_icons(void){return YES;}
static void dm_style_table(UITableView *t){t.backgroundColor=UIColor.blackColor;}
static void dm_style_cell(UITableViewCell *c){(void)c;}
static void dm_apply_appearance(UIWindow *w){w.overrideUserInterfaceStyle=UIUserInterfaceStyleDark;}
static UIImage *dm_badge_image(NSString *s,UIColor *c){(void)c;return [UIImage systemImageNamed:s];}
static NSString *WQLocalized(NSString *s){return s;}
static NSString *wq_chosen_language(void){return @"es";}
static NSString *wq_device_line(void){return @"iPhone · Simulator";}
#import "RSRoyalUI.h"
#import "RSRoyalScreens.h"

static NSString *smokeResultPath(void){return [NSHomeDirectory() stringByAppendingPathComponent:@"Documents/result.txt"];}
static void smokeLog(NSString *s){NSLog(@"RS_SMOKE %@",s);NSString *old=[NSString stringWithContentsOfFile:smokeResultPath() encoding:NSUTF8StringEncoding error:nil]?:@"";[[old stringByAppendingFormat:@"%@\n",s] writeToFile:smokeResultPath() atomically:YES encoding:NSUTF8StringEncoding error:nil];}
static void smokeException(NSException *e){smokeLog([NSString stringWithFormat:@"FAIL %@ %@\n%@",e.name,e.reason,[e.callStackSymbols componentsJoinedByString:@"\n"]]);}
static NSString *smokeScenario;
@interface SmokeProtocol : NSURLProtocol @end
@implementation SmokeProtocol
+ (BOOL)canInitWithRequest:(NSURLRequest *)r{return YES;}
+ (NSURLRequest *)canonicalRequestForRequest:(NSURLRequest *)r{return r;}
- (void)startLoading {
    NSDictionary *json=@{};
    if([self.request.URL.path isEqual:@"/v1/activate"]||[self.request.URL.path isEqual:@"/v1/session"]){
        double now=NSDate.date.timeIntervalSince1970;
        json=@{@"active":@YES,@"token":@"SIMULATOR-FIXTURE-NOT-A-LICENSE",@"role":@"owner",@"verified":@YES,@"display_name":@"Randy Mod RS",@"expires_at":@4102444800.0,@"session_expires_at":@(now+864000)};
    }else if([self.request.URL.path isEqual:@"/v1/royal-announcement"]){
        json=@{@"announcement":@{@"title":@"Comunicado de prueba",@"body":@"Texto de prueba",@"images":@[]}};
    }
    NSData *data=[NSJSONSerialization dataWithJSONObject:json options:0 error:nil];
    NSHTTPURLResponse *response=[[NSHTTPURLResponse alloc]initWithURL:self.request.URL statusCode:200 HTTPVersion:@"HTTP/1.1" headerFields:@{@"Content-Type":@"application/json"}];
    [self.client URLProtocol:self didReceiveResponse:response cacheStoragePolicy:NSURLCacheStorageNotAllowed];
    [self.client URLProtocol:self didLoadData:data];[self.client URLProtocolDidFinishLoading:self];
}
- (void)stopLoading {}
@end

@interface SmokeHome : UITableViewController {
    NSString *_availableVersion;
    NSString *_rsHeaderSignature;
}
- (UIView *)homeHeader;
- (void)rs_openProfile;
- (void)rs_openEditions;
- (void)rs_openLicense;
- (void)rs_openDevice;
@end
@implementation SmokeHome
#import "RSRoyalHome.inc"
- (void)rs_openProfile {}
- (void)rs_openEditions {}
- (void)rs_openLicense {}
- (void)rs_openDevice {}
- (void)viewDidLoad {[super viewDidLoad];smokeLog(@"home.load");self.tableView.tableHeaderView=[self homeHeader];}
- (void)viewWillAppear:(BOOL)a {[super viewWillAppear:a];smokeLog(@"home.willAppear");if(![_rsHeaderSignature isEqual:[self rs_homeSignature]])self.tableView.tableHeaderView=[self homeHeader];}
- (void)viewDidAppear:(BOOL)a {[super viewDidAppear:a];smokeLog(@"home.didAppear");rs_attach_atmosphere(self.navigationController.view);}
@end
@interface SmokeApp : UIResponder<UIApplicationDelegate>
@property(nonatomic,strong) UIWindow *window;
@end
@implementation SmokeApp
- (BOOL)application:(UIApplication *)app didFinishLaunchingWithOptions:(NSDictionary *)opts {
    (void)app;(void)opts;NSSetUncaughtExceptionHandler(smokeException);
    [@"" writeToFile:smokeResultPath() atomically:YES encoding:NSUTF8StringEncoding error:nil];
    [NSURLProtocol registerClass:SmokeProtocol.class];
    [NSUserDefaults.standardUserDefaults setBool:YES forKey:@"RSRoyalExtraColors"];
    rs_secure_set(@"session",nil);rs_secure_set(@"sessionDeadline",nil);
    smokeLog(@"start");self.window=[[UIWindow alloc]initWithFrame:UIScreen.mainScreen.bounds];
    SmokeHome *home=[SmokeHome new];UINavigationController *nav=[[UINavigationController alloc]initWithRootViewController:home];self.window.rootViewController=nav;[self.window makeKeyAndVisible];
    dispatch_after(dispatch_time(DISPATCH_TIME_NOW,2*NSEC_PER_SEC),dispatch_get_main_queue(),^{
        smokeLog(@"login.present");RSRoyalLoginController *login=[RSRoyalLoginController new];
        [home presentViewController:login animated:NO completion:^{
            UITextField *field=[login valueForKey:@"loginKey"];field.text=@"SIMULATOR-TEST";
            [login rs_loginInputChanged];smokeLog(@"login.submit");[login rs_loginSubmit];
            dispatch_after(dispatch_time(DISPATCH_TIME_NOW,5*NSEC_PER_SEC),dispatch_get_main_queue(),^{
                if(!rs_license_active()||home.presentedViewController){smokeLog([NSString stringWithFormat:@"FAIL login did not finish: %@",rs_license_status]);exit(1);}
                smokeLog(@"owner.home.visible");[home.view layoutIfNeeded];
                for(NSUInteger i=0;i<12;i++){dm_set_accent_index(i);home.tableView.tableHeaderView=[home homeHeader];[home.view layoutIfNeeded];}
                dispatch_after(dispatch_time(DISPATCH_TIME_NOW,3*NSEC_PER_SEC),dispatch_get_main_queue(),^{smokeLog(@"PASS owner login, announcement, all colors, weather");exit(0);});
            });
        }];
    });return YES;
}
@end
int main(int argc,char **argv){@autoreleasepool{return UIApplicationMain(argc,argv,nil,NSStringFromClass(SmokeApp.class));}}
