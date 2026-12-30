// A focused preview of the actual home hero function; never linked into the IPA.
#import "RSRoyalLayout37.h"
static UIColor *dm_accent_color(void){return rs37_rgb(0x20D5A2);}
static NSUInteger dm_accent_index(void){return 3;}
static NSString *WQLocalized(NSString *text){return text;}
static void dm_style_table(UITableView *v){v.backgroundColor=rs37_rgb(0x020D1B);}
static void dm_style_cell(UITableViewCell *v){v.backgroundColor=UIColor.clearColor;}
static UIImage *dm_badge_image(NSString *s,UIColor *c){return [[UIImage systemImageNamed:s]imageWithTintColor:c renderingMode:UIImageRenderingModeAlwaysOriginal];}
#import "RSRoyalUI.h"

static void collect(UIView *v,NSMutableArray<UILabel *> *labels){if([v isKindOfClass:UILabel.class])[labels addObject:(UILabel *)v];for(UIView *child in v.subviews)collect(child,labels);}
@interface SaulPreviewController : UIViewController
@end
@implementation SaulPreviewController
- (void)viewDidAppear:(BOOL)animated{
    [super viewDidAppear:animated];
    dispatch_async(dispatch_get_main_queue(),^{
        NSMutableArray *results=[NSMutableArray new];
        NSString *dir=[NSSearchPathForDirectoriesInDomains(NSDocumentDirectory,NSUserDomainMask,YES)firstObject];
        for(NSNumber *width in @[@375,@440]){
            UIView *hero=rs_hero(@"iPhone 16 Pro Max",dm_accent_color(),^{},^{});
            CGSize fitting=[hero systemLayoutSizeFittingSize:CGSizeMake(width.doubleValue,UILayoutFittingCompressedSize.height) withHorizontalFittingPriority:UILayoutPriorityRequired verticalFittingPriority:UILayoutPriorityFittingSizeLevel];
            hero.frame=CGRectMake(0,0,width.doubleValue,ceil(fitting.height));
            [self.view addSubview:hero];[hero setNeedsLayout];[hero layoutIfNeeded];
            NSMutableArray<UILabel *> *labels=[NSMutableArray new];collect(hero,labels);
            UILabel *caption=nil;BOOL oldTitle=NO;
            for(UILabel *label in labels){if([label.text isEqualToString:@"SAÚL MOD RS"])caption=label;if([label.text isEqualToString:@"RANDY MOD RS"])oldTitle=YES;}
            CGRect frame=caption?[caption convertRect:caption.bounds toView:hero]:CGRectZero;
            BOOL visible=caption&&!caption.hidden&&caption.alpha>.99&&frame.size.width>0&&frame.size.height>0&&CGRectContainsRect(hero.bounds,frame);
            NSCAssert(visible&&!oldTitle,@"Actual home title not visible or still Randy");
            UIGraphicsImageRenderer *renderer=[[UIGraphicsImageRenderer alloc]initWithSize:hero.bounds.size];
            UIImage *img=[renderer imageWithActions:^(UIGraphicsImageRendererContext *ctx){[rs37_rgb(0x020D1B)setFill];UIRectFill(hero.bounds);[hero.layer renderInContext:ctx.CGContext];}];
            [UIImagePNGRepresentation(img)writeToFile:[dir stringByAppendingPathComponent:[NSString stringWithFormat:@"SAUL-home-%@.png",width]] atomically:YES];
            [results addObject:@{@"width":width,@"title":caption.text?:@"",@"visible":@(visible),@"old_title_present":@(oldTitle),@"title_frame":NSStringFromCGRect(frame)}];
            [hero removeFromSuperview];
        }
        NSData *json=[NSJSONSerialization dataWithJSONObject:results options:NSJSONWritingPrettyPrinted error:NULL];
        [json writeToFile:[dir stringByAppendingPathComponent:@"home-title.json"] atomically:YES];
    });
}
@end
@interface SaulPreviewDelegate : UIResponder<UIApplicationDelegate>
@property(nonatomic,strong) UIWindow *window;
@end
@implementation SaulPreviewDelegate
- (BOOL)application:(UIApplication *)app didFinishLaunchingWithOptions:(NSDictionary *)options{
    (void)app;(void)options;self.window=[[UIWindow alloc]initWithFrame:UIScreen.mainScreen.bounds];self.window.overrideUserInterfaceStyle=UIUserInterfaceStyleDark;self.window.rootViewController=[SaulPreviewController new];[self.window makeKeyAndVisible];return YES;
}
@end
int main(int argc,char **argv){@autoreleasepool{return UIApplicationMain(argc,argv,nil,NSStringFromClass(SaulPreviewDelegate.class));}}
