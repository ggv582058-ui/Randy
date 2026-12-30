#import "RSRoyalFeather40.h"
/* Royal Crystal interface kit for the authorized WQFiles source revision.
   Visual changes only. Original project and copyright notices remain intact. */
#import <UIKit/UIKit.h>
#import "RSRoyalLayout37.h"
#import <QuartzCore/QuartzCore.h>
#include <math.h>

static UIColor *rs_hex(unsigned int rgb) {
    return [UIColor colorWithRed:((rgb>>16)&255)/255.0 green:((rgb>>8)&255)/255.0 blue:(rgb&255)/255.0 alpha:1];
}
static UIColor *rs_gold(void) { return rs_hex(0xFFD270); }
static UIColor *rs_blend(UIColor *base, UIColor *accent, CGFloat amount) {
    CGFloat br=0,bg=0,bb=0,ba=0,ar=0,ag=0,ab=0,aa=0;
    if(![base getRed:&br green:&bg blue:&bb alpha:&ba]||![accent getRed:&ar green:&ag blue:&ab alpha:&aa])return base;
    CGFloat t=MAX(0,MIN(1,amount));
    return [UIColor colorWithRed:br*(1-t)+ar*t green:bg*(1-t)+ag*t blue:bb*(1-t)+ab*t alpha:1];
}
static BOOL rs_enabled(NSString *key, BOOL defaultValue) {
    id v = [NSUserDefaults.standardUserDefaults objectForKey:key];
    return v ? [v boolValue] : defaultValue;
}
static void rs_set_effect(NSString *key, BOOL value) {
    [NSUserDefaults.standardUserDefaults setBool:value forKey:key];
}
static UIColor *rs_text(void) { return UIColor.whiteColor; }

// Draw the reusable crystal texture at the actual UI scale. No text is baked in.
// Royal Crystal R5: optically layered polished glass, not a flat color tile.
static void rs_glow(CGContextRef c, CGColorSpaceRef space, CGPoint p, CGFloat radius, UIColor *tint, CGFloat intensity) {
    NSArray *colors=@[(id)[tint colorWithAlphaComponent:intensity].CGColor,(id)[tint colorWithAlphaComponent:intensity*.22].CGColor,(id)[tint colorWithAlphaComponent:0].CGColor];
    CGFloat stops[]={0,.30,1};CGGradientRef g=CGGradientCreateWithColors(space,(__bridge CFArrayRef)colors,stops);
    CGContextDrawRadialGradient(c,g,p,0,p,radius,kCGGradientDrawsAfterEndLocation);CGGradientRelease(g);
}
static CGFloat rs_hash(NSInteger seed) { return (CGFloat)(.5+.5*sin(seed*43.731+sin(seed*12.63)*79.12)); }
static void rs_bolt_path(CGMutablePathRef p, CGPoint start, CGPoint end, NSInteger seed, CGFloat spread, NSInteger steps) {
    CGPathMoveToPoint(p,NULL,start.x,start.y);
    for(NSInteger i=1;i<steps;i++){
        CGFloat q=(CGFloat)i/steps;
        CGFloat jitter=(rs_hash(seed+i)-.5)*spread*sin(q*M_PI);
        CGPathAddLineToPoint(p,NULL,start.x+(end.x-start.x)*q+jitter,start.y+(end.y-start.y)*q);
    }
    CGPathAddLineToPoint(p,NULL,end.x,end.y);
}
static void rs_neon_path(CGContextRef c, CGPathRef p, UIColor *tint, CGFloat width, CGFloat intensity) {
    CGContextSaveGState(c);CGContextSetLineJoin(c,kCGLineJoinRound);CGContextSetLineCap(c,kCGLineCapRound);
    CGContextSetShadowWithColor(c,CGSizeZero,width*5,[tint colorWithAlphaComponent:intensity].CGColor);
    CGContextSetStrokeColorWithColor(c,[tint colorWithAlphaComponent:intensity*.8].CGColor);CGContextSetLineWidth(c,width*2.1);CGContextAddPath(c,p);CGContextStrokePath(c);
    CGContextSetShadowWithColor(c,CGSizeZero,0,NULL);
    CGContextSetStrokeColorWithColor(c,[UIColor.whiteColor colorWithAlphaComponent:intensity*.88].CGColor);CGContextSetLineWidth(c,MAX(.5,width*.44));CGContextAddPath(c,p);CGContextStrokePath(c);
    CGContextRestoreGState(c);
}
static UIColor *rs_ice_edge(UIColor *accent){
    CGFloat r=0,g=0,b=0,a=0;
    [accent getRed:&r green:&g blue:&b alpha:&a];
    return [UIColor colorWithRed:r*.78+.22 green:g*.78+.22 blue:b*.78+.22 alpha:1];
}
static UIImage *rs_crystal_surface(UIColor *accent, BOOL featured, NSInteger variant) {
    static NSCache<NSString *,UIImage *> *cache;
    static dispatch_once_t once;dispatch_once(&once,^{cache=[NSCache new];cache.totalCostLimit=18*1024*1024;cache.countLimit=90;});
    CGFloat red=0,green=0,blue=0,alpha=0;[accent getRed:&red green:&green blue:&blue alpha:&alpha];
    NSString *key=[NSString stringWithFormat:@"%.3f/%.3f/%.3f/%d/%ld",red,green,blue,featured,(long)variant];
    UIImage *cached=[cache objectForKey:key];if(cached)return cached;
    BOOL swatch=variant>=5;BOOL bevel=featured&&!swatch;BOOL button=featured||variant==1||variant==4;
    CGSize size=swatch?CGSizeMake(180,150):CGSizeMake(480,featured?150:180);
    UIGraphicsImageRendererFormat *format=[UIGraphicsImageRendererFormat defaultFormat];format.scale=1;
    UIGraphicsImageRenderer *renderer=[[UIGraphicsImageRenderer alloc] initWithSize:size format:format];
    UIImage *image=[renderer imageWithActions:^(UIGraphicsImageRendererContext *ctx){
        CGContextRef c=ctx.CGContext; CGFloat w=size.width,h=size.height;
        CGColorSpaceRef space=CGColorSpaceCreateDeviceRGB();
        UIColor *ice=rs44_pair(accent);UIColor *gold=rs_gold();
        // Keep wide panels sapphire blue while making interactive controls
        // respond vividly to the selected accent (including red or gold).
        NSArray *colors=@[(id)rs_blend(rs_hex(0x154C76),accent,button?.42:.18).CGColor,(id)rs_blend(rs_hex(0x092B4B),accent,button?.18:.03).CGColor,(id)rs_blend(rs_hex(0x061A31),accent,button?.08:.02).CGColor,(id)rs_blend(rs_hex(0x124A72),accent,button?.30:.16).CGColor];
        CGFloat stops[]={0,.18,.69,1};CGGradientRef grad=CGGradientCreateWithColors(space,(__bridge CFArrayRef)colors,stops);
        CGContextDrawLinearGradient(c,grad,CGPointZero,CGPointMake(w,h),0);CGGradientRelease(grad);
        UIImage *photo=[UIImage imageNamed:@"RSRoyalGlass.jpg"];
        [photo drawInRect:(CGRect){CGPointZero,size} blendMode:kCGBlendModeScreen alpha:swatch?.72:(button?.10:.12)];
        rs_glow(c,space,CGPointMake(w*.02,h*.12),w*.57,accent,button?.48:.47);
        rs_glow(c,space,CGPointMake(w*.96,h*.97),w*.49,ice,button?.46:.48);
        rs_glow(c,space,CGPointMake(w*.50,h*.98),w*.29,ice,bevel?.75:.34);
        if (!swatch) {
            rs_glow(c,space,CGPointMake(w*.06,h*.03),w*.22,gold,.38);
            rs_glow(c,space,CGPointMake(w*.94,h*.98),w*.20,gold,.49);
        }
        rs_glow(c,space,CGPointMake(w*.04,h*.63),w*.33,ice,swatch?.36:.24);
        rs_glow(c,space,CGPointMake(w*.97,h*.25),w*.32,ice,swatch?.39:.26);
        // Fine facets and realistic condensation, with bright reflective edges.
        for(NSInteger i=0;i<(swatch?9:15);i++){
            CGFloat x=rs_hash(i+variant*89)*w,y=rs_hash(i*7+variant*33)*h;
            CGContextMoveToPoint(c,x,y);CGContextAddLineToPoint(c,x+w*.23,y-h*.35);CGContextAddLineToPoint(c,x+w*.34,y+h*.29);CGContextClosePath(c);
            CGContextSetFillColorWithColor(c,[accent colorWithAlphaComponent:i%3==0?.044:.018].CGColor);CGContextFillPath(c);
            if(i%3==0){CGContextSetStrokeColorWithColor(c,[ice colorWithAlphaComponent:.20].CGColor);CGContextSetLineWidth(c,.65);CGContextMoveToPoint(c,x,y);CGContextAddLineToPoint(c,x+w*.23,y-h*.35);CGContextStrokePath(c);}
        }
        if(swatch){
            for(int j=0;j<3;j++){
                CGPoint start=CGPointMake(w*(.08+j*.19),h*(1.02-j*.09)),end=CGPointMake(w*(.84+j*.06),h*.06);
                CGMutablePathRef bolt=CGPathCreateMutable();rs_bolt_path(bolt,start,end,variant*117+j*29,w*.26,11);
                rs_bolt_path(bolt,CGPointMake(w*.44,h*.57),CGPointMake(w*.06,h*.30+j*.08),variant*53+j,w*.15,6);
                rs_neon_path(c,bolt,accent,j==0?2.2:1.35,j==0?.93:.47);CGPathRelease(bolt);
            }
        }
        for(NSInteger i=0;i<(swatch?3:0);i++){
            CGFloat x=8+rs_hash(i*47+variant*51)*(w-16), y=7+rs_hash(i*81+variant*17)*(h-14);
            CGFloat r=.85+pow(rs_hash(i*31+5),3)*3.5;
            CGContextSaveGState(c);CGContextSetShadowWithColor(c,CGSizeMake(0,1.5),2,[UIColor.blackColor colorWithAlphaComponent:.85].CGColor);
            CGContextSetFillColorWithColor(c,[rs_hex(0x02131F) colorWithAlphaComponent:.61].CGColor);CGContextFillEllipseInRect(c,CGRectMake(x-r,y-r,r*2,r*2.15));
            CGContextSetShadowWithColor(c,CGSizeZero,0,NULL);CGContextSetStrokeColorWithColor(c,[ice colorWithAlphaComponent:.45].CGColor);CGContextSetLineWidth(c,.55);CGContextStrokeEllipseInRect(c,CGRectMake(x-r,y-r,r*2,r*2.15));
            CGContextSetFillColorWithColor(c,[UIColor.whiteColor colorWithAlphaComponent:.83].CGColor);CGContextFillEllipseInRect(c,CGRectMake(x-r*.58,y-r*.74,MAX(1,r*.65),MAX(.7,r*.40)));CGContextRestoreGState(c);
        }
        if (!swatch) {
            for (int corner = 0; corner < 4; corner++) {
                CGContextSaveGState(c);
                CGContextTranslateCTM(c, (corner & 1) ? w : 0, (corner & 2) ? h : 0);
                CGContextScaleCTM(c, (corner & 1) ? -1 : 1, (corner & 2) ? -1 : 1);
                CGMutablePathRef trim = CGPathCreateMutable();
                CGPathMoveToPoint(trim,NULL,4,48);
                CGPathAddLineToPoint(trim,NULL,4,30);
                CGPathAddLineToPoint(trim,NULL,31,4);
                CGPathAddLineToPoint(trim,NULL,92,4);
                rs_neon_path(c,trim,gold,3.2,1);
                CGPathRelease(trim);
                rs_glow(c,space,CGPointMake(86,4),26,ice,.92);
                CGContextRestoreGState(c);
            }
        }
        // Top silver bevel, bottom sapphire reflection.
        NSArray *shine=@[(id)[UIColor.whiteColor colorWithAlphaComponent:.33].CGColor,(id)[ice colorWithAlphaComponent:.055].CGColor,(id)[UIColor.whiteColor colorWithAlphaComponent:0].CGColor];
        CGFloat ss[]={0,.20,1};CGGradientRef sg=CGGradientCreateWithColors(space,(__bridge CFArrayRef)shine,ss);
        CGContextSaveGState(c);CGContextClipToRect(c,CGRectMake(0,0,w,h*.30));CGContextDrawLinearGradient(c,sg,CGPointZero,CGPointMake(0,h*.30),0);CGContextRestoreGState(c);CGGradientRelease(sg);
        if(bevel){
            // Cut gemstone corners and opposing gold / ice bevels.
            CGMutablePathRef gem=CGPathCreateMutable();
            CGPathMoveToPoint(gem,NULL,34,6);CGPathAddLineToPoint(gem,NULL,w-34,6);CGPathAddLineToPoint(gem,NULL,w-5,h*.48);CGPathAddLineToPoint(gem,NULL,w-34,h-6);CGPathAddLineToPoint(gem,NULL,34,h-6);CGPathAddLineToPoint(gem,NULL,5,h*.48);CGPathCloseSubpath(gem);
            rs_neon_path(c,gem,gold,2.5,1);
            CGContextSaveGState(c);CGContextAddPath(c,gem);CGContextClip(c);
            for(NSInteger j=0;j<5;j++){
                CGFloat x=10+j*9;CGContextMoveToPoint(c,x,7);CGContextAddLineToPoint(c,64+j*4,h);CGContextAddLineToPoint(c,4,h*.49);CGContextClosePath(c);CGContextSetFillColorWithColor(c,[ice colorWithAlphaComponent:.11].CGColor);CGContextFillPath(c);
                CGContextMoveToPoint(c,w-x,7);CGContextAddLineToPoint(c,w-64-j*4,h);CGContextAddLineToPoint(c,w-4,h*.49);CGContextClosePath(c);CGContextFillPath(c);
            }
            CGMutablePathRef lower=CGPathCreateMutable();rs_bolt_path(lower,CGPointMake(35,h-15),CGPointMake(w-35,h-15),57,15,14);rs_neon_path(c,lower,ice,2,0.85);CGPathRelease(lower);
            CGContextRestoreGState(c);CGPathRelease(gem);
        } else {
            CGMutablePathRef rim=CGPathCreateMutable();CGPathMoveToPoint(rim,NULL,10,3);CGPathAddLineToPoint(rim,NULL,w-10,3);rs_neon_path(c,rim,[UIColor whiteColor],.75,.45);CGPathRelease(rim);
            rs_glow(c,space,CGPointMake(w*.50,h-2),w*.30,accent,swatch?.72:.42);
        }
        CGColorSpaceRelease(space);
    }];
    [cache setObject:image forKey:key cost:(NSUInteger)(size.width*size.height*4)];return image;
}

static UILabel *rs_label(NSString *text, CGFloat size, UIFontWeight weight) {
    UILabel *label = [UILabel new];
    label.text = rs40_shared(text);
    label.font = [UIFont systemFontOfSize:size weight:weight];
    label.textColor = rs_text();
    label.numberOfLines = 1;
    label.adjustsFontSizeToFitWidth = YES;
    label.minimumScaleFactor = 0.68;
    return label;
}
static void rs_glass(UIView *view, UIColor *accent, CGFloat radius) {
    view.backgroundColor = rs_blend(rs_hex(0x0A1A30),accent,.09);
    view.layer.cornerRadius = radius;
    view.layer.cornerCurve = kCACornerCurveContinuous;
    view.layer.borderWidth = 1.55;
    view.layer.borderColor = [rs38_metal(accent) colorWithAlphaComponent:0.94].CGColor;
    view.clipsToBounds = YES;
    RSRoyalPanel37 *texture=[[RSRoyalPanel37 alloc]initWithFrame:view.bounds];texture.edgeTone=rs37_rgb(0x56CFF3);texture.autoresizingMask=UIViewAutoresizingFlexibleWidth|UIViewAutoresizingFlexibleHeight;texture.userInteractionEnabled=NO;[view insertSubview:texture atIndex:0];
}
static UIStackView *rs_stack(NSArray<UIView *> *views, BOOL vertical, CGFloat spacing) {
    UIStackView *stack = [[UIStackView alloc] initWithArrangedSubviews:views];
    stack.axis = vertical ? UILayoutConstraintAxisVertical : UILayoutConstraintAxisHorizontal;
    stack.spacing = spacing;
    stack.alignment = UIStackViewAlignmentFill;
    return stack;
}
static UIView *rs_panel(NSArray<UIView *> *views, UIColor *accent) {
    return rs37_panel(views,rs_blend(rs37_rgb(0x52D2F8),accent,.18));
}

@interface RSRoyalMetalButton38 : UIButton
@property(nonatomic) BOOL featuredMetal;
@property(nonatomic) BOOL fixedSurface;
@end
@implementation RSRoyalMetalButton38
- (instancetype)initWithFrame:(CGRect)frame{if((self=[super initWithFrame:frame]))[NSNotificationCenter.defaultCenter addObserver:self selector:@selector(rs_palette38:) name:@"RS38AccentChanged" object:nil];return self;}
- (void)dealloc{[NSNotificationCenter.defaultCenter removeObserver:self];}
- (void)rs_palette38:(NSNotification *)note{(void)note;if(self.fixedSurface)return;UIButtonConfiguration *cfg=self.configuration;if(!cfg)return;UIBackgroundConfiguration *bg=cfg.background;bg.strokeColor=rs38_metal(rs38_accent());bg.image=rs_crystal_surface(rs38_accent(),self.featuredMetal,self.featuredMetal?3:1);cfg.background=bg;self.configuration=cfg;}
@end
static UIButton *rs_card(NSString *title, NSString *subtitle, NSString *symbol, UIColor *accent, BOOL featured, void (^action)(void)) {
    UIButtonConfiguration *cfg = [UIButtonConfiguration plainButtonConfiguration];
    cfg.title = title;
    cfg.subtitle = subtitle;
    cfg.titleAlignment = UIButtonConfigurationTitleAlignmentLeading;
    UIImage *symbolImage=[UIImage systemImageNamed:symbol withConfiguration:[UIImageSymbolConfiguration configurationWithPointSize:featured?27:19 weight:UIImageSymbolWeightSemibold]];
    if([symbol isEqualToString:@"iphone"] && [title containsString:@"iOS"]){
        UIGraphicsImageRenderer *renderer=[[UIGraphicsImageRenderer alloc] initWithSize:CGSizeMake(32,32)];
        cfg.image=[[renderer imageWithActions:^(UIGraphicsImageRendererContext *ctx){
            (void)ctx;UIBezierPath *box=[UIBezierPath bezierPathWithRoundedRect:CGRectMake(1,1,30,30) cornerRadius:7];[rs_hex(0x061A2A) setFill];[box fill];[accent setStroke];box.lineWidth=1.15;[box stroke];
            [@"iOS" drawInRect:CGRectMake(2,7,28,19) withAttributes:@{NSFontAttributeName:[UIFont systemFontOfSize:13 weight:UIFontWeightBold],NSForegroundColorAttributeName:UIColor.whiteColor,NSParagraphStyleAttributeName:({NSMutableParagraphStyle *p=[NSMutableParagraphStyle new];p.alignment=NSTextAlignmentCenter;p;})}];
        }] imageWithRenderingMode:UIImageRenderingModeAlwaysOriginal];
    }else cfg.image=[symbolImage imageWithTintColor:featured?UIColor.whiteColor:rs_gold() renderingMode:UIImageRenderingModeAlwaysOriginal];
    cfg.imagePadding = featured?15:7;
    cfg.contentInsets = NSDirectionalEdgeInsetsMake(9, 13, 9, featured?38:10);
    cfg.baseForegroundColor = UIColor.whiteColor;
    cfg.titleTextAttributesTransformer = ^NSDictionary *(NSDictionary *incoming) {
        NSMutableDictionary *a = [incoming mutableCopy]; a[NSFontAttributeName] = featured?([UIFont fontWithName:@"Georgia-Bold" size:23]?:[UIFont boldSystemFontOfSize:23]):[UIFont systemFontOfSize:15 weight:UIFontWeightBold]; return a;
    };
    cfg.subtitleTextAttributesTransformer = ^NSDictionary *(NSDictionary *incoming) {
        NSMutableDictionary *a = [incoming mutableCopy]; a[NSFontAttributeName] = [UIFont systemFontOfSize:11 weight:UIFontWeightMedium]; a[NSForegroundColorAttributeName] = [UIColor.whiteColor colorWithAlphaComponent:0.76]; return a;
    };
    UIBackgroundConfiguration *background = [UIBackgroundConfiguration clearConfiguration];
    background.backgroundColor = [rs_hex(0x0B3154) colorWithAlphaComponent:0.97];
    background.image=rs_crystal_surface(accent,featured,featured?3:1);
    background.imageContentMode=UIViewContentModeScaleToFill;
    background.strokeColor = [rs38_metal(accent) colorWithAlphaComponent:.98];
    background.strokeWidth = featured ? 2.1 : 1.6;
    background.cornerRadius = 19;
    cfg.background = background;
    RSRoyalMetalButton38 *b=[RSRoyalMetalButton38 new];b.featuredMetal=featured;b.configuration=cfg;[b addAction:[UIAction actionWithHandler:^(UIAction *__unused a){if(action)action();}] forControlEvents:UIControlEventTouchUpInside];
    b.contentHorizontalAlignment = UIControlContentHorizontalAlignmentLeading;
    b.accessibilityLabel = title;
    if(featured){
        UIImageView *arrow=[[UIImageView alloc] initWithImage:[UIImage systemImageNamed:@"chevron.right" withConfiguration:[UIImageSymbolConfiguration configurationWithPointSize:23 weight:UIImageSymbolWeightSemibold]]];
        arrow.tintColor=rs_gold();arrow.translatesAutoresizingMaskIntoConstraints=NO;arrow.userInteractionEnabled=NO;[b addSubview:arrow];
        [NSLayoutConstraint activateConstraints:@[[arrow.centerYAnchor constraintEqualToAnchor:b.centerYAnchor],[arrow.trailingAnchor constraintEqualToAnchor:b.trailingAnchor constant:-20]]];
    }
    return b;
}
static UIButton *rs_social(NSString *title, NSString *symbol, NSString *url, UIColor *color) {
    (void)symbol;
    NSString *asset=[NSString stringWithFormat:@"RSBrand%@.png",title.capitalizedString];
    UIImage *mark=[UIImage imageNamed:asset];
    static NSCache<NSString *,UIImage *> *socialCache;static dispatch_once_t socialOnce;
    dispatch_once(&socialOnce,^{socialCache=[NSCache new];socialCache.countLimit=5;});
    UIImage *tile=[socialCache objectForKey:title];
    if(!tile){
    UIGraphicsImageRenderer *render=[[UIGraphicsImageRenderer alloc] initWithSize:CGSizeMake(52,39)];
    tile=[render imageWithActions:^(UIGraphicsImageRendererContext *ctx){
        CGContextRef c=ctx.CGContext;CGRect rect=CGRectMake(1,1,50,37);
        UIBezierPath *edge=[UIBezierPath bezierPathWithRoundedRect:rect cornerRadius:12];[edge addClip];
        [rs_crystal_surface(color,NO,4) drawInRect:rect];
        CGContextSetShadowWithColor(c,CGSizeZero,4,[color colorWithAlphaComponent:.65].CGColor);
        if(mark)[mark drawInRect:CGRectMake(13,6,26,26)];else [[UIImage systemImageNamed:@"link"] drawInRect:CGRectMake(13,6,26,26)];
        CGContextSetShadowWithColor(c,CGSizeZero,0,NULL);edge.lineWidth=1.1;[[color colorWithAlphaComponent:.70] setStroke];[edge stroke];
    }];[socialCache setObject:tile forKey:title];}
    UIButtonConfiguration *cfg=[UIButtonConfiguration plainButtonConfiguration];
    cfg.title=title;cfg.image=[tile imageWithRenderingMode:UIImageRenderingModeAlwaysOriginal];
    cfg.imagePlacement=NSDirectionalRectEdgeTop;cfg.imagePadding=3;cfg.baseForegroundColor=UIColor.whiteColor;
    cfg.contentInsets=NSDirectionalEdgeInsetsMake(2,0,2,0);
    cfg.titleTextAttributesTransformer=^NSDictionary *(NSDictionary *incoming){NSMutableDictionary *a=[incoming mutableCopy];a[NSFontAttributeName]=[UIFont systemFontOfSize:10 weight:UIFontWeightMedium];return a;};
    UIButton *b=[UIButton buttonWithConfiguration:cfg primaryAction:[UIAction actionWithHandler:^(UIAction *__unused a){
        NSURL *destination=[NSURL URLWithString:url];if(destination)[UIApplication.sharedApplication openURL:destination options:@{} completionHandler:nil];
    }]];
    b.accessibilityLabel=title;return b;
}
// R4: seeded, immediately visible weather. 24 fps, non-interactive, no strobes.
static void rs_weather_defaults(void){
    NSUserDefaults *d=NSUserDefaults.standardUserDefaults;
    if(![d boolForKey:@"RSRoyalFogR38Initialized"]){[d setBool:YES forKey:@"RSRoyalFog"];[d setBool:YES forKey:@"RSRoyalFogR38Initialized"];}
    if([d boolForKey:@"RSRoyalWeatherR4Initialized"])return;
    // The R4 redesign starts with all effects on; subsequent changes are preserved.
    for(NSString *key in @[@"RSRoyalSnow",@"RSRoyalRain",@"RSRoyalLightning"])[d setBool:YES forKey:key];
    [d setBool:YES forKey:@"RSRoyalWeatherR4Initialized"];
}
// R6: pre-render tiny sprites once. Core Animation moves them on the
// compositor; no CADisplayLink, drawRect loop or full-screen bitmap repaint.
static UIImage *rs_weather_sprite(NSInteger kind) {
    static NSMutableDictionary<NSNumber *,UIImage *> *sprites;
    static dispatch_once_t once;dispatch_once(&once,^{sprites=[NSMutableDictionary new];});
    UIImage *existing=sprites[@(kind)];if(existing)return existing;
    UIGraphicsImageRendererFormat *fmt=[UIGraphicsImageRendererFormat defaultFormat];fmt.scale=2;
    UIGraphicsImageRenderer *renderer=[[UIGraphicsImageRenderer alloc] initWithSize:CGSizeMake(34,42) format:fmt];
    UIImage *sprite=[renderer imageWithActions:^(UIGraphicsImageRendererContext *ctx){
        CGContextRef c=ctx.CGContext;
        if(kind>=3){
            // A fine luminous trail and a refracting elliptical drop, rather than a flat icon.
            CGFloat x=17,y=29,r=kind==3?5.0:3.2;
            CGColorSpaceRef space=CGColorSpaceCreateDeviceRGB();
            NSArray *tail=@[(id)[rs_hex(0x61C6FF) colorWithAlphaComponent:0].CGColor,(id)[rs_hex(0x99DFFF) colorWithAlphaComponent:.58].CGColor];
            CGGradientRef tg=CGGradientCreateWithColors(space,(__bridge CFArrayRef)tail,NULL);
            CGContextSaveGState(c);CGContextClipToRect(c,CGRectMake(x-.65,2,1.3,y-6));CGContextDrawLinearGradient(c,tg,CGPointMake(x,2),CGPointMake(x,y-6),0);CGContextRestoreGState(c);CGGradientRelease(tg);
            CGContextSaveGState(c);
            CGContextMoveToPoint(c,x,y-r*2.1);CGContextAddQuadCurveToPoint(c,x-r*1.35,y+r*.1,x-r*.69,y+r*.7);CGContextAddQuadCurveToPoint(c,x,y+r*1.38,x+r*.69,y+r*.7);CGContextAddQuadCurveToPoint(c,x+r*1.35,y+r*.1,x,y-r*2.1);CGContextClosePath(c);CGContextClip(c);
            NSArray *colors=@[(id)[rs_hex(0x93DFFF) colorWithAlphaComponent:.15].CGColor,(id)[rs_hex(0x36A2DB) colorWithAlphaComponent:.70].CGColor,(id)[UIColor.whiteColor colorWithAlphaComponent:.94].CGColor];
            CGFloat stops[]={0,.77,1};CGGradientRef g=CGGradientCreateWithColors(space,(__bridge CFArrayRef)colors,stops);
            CGContextDrawLinearGradient(c,g,CGPointMake(x,y-r*2.1),CGPointMake(x,y+r*1.5),0);CGGradientRelease(g);CGContextRestoreGState(c);
            CGContextSetStrokeColorWithColor(c,[rs_hex(0xD6F7FF) colorWithAlphaComponent:.96].CGColor);CGContextSetLineWidth(c,.72);
            CGContextMoveToPoint(c,x-r*.50,y-r*.1);CGContextAddQuadCurveToPoint(c,x-r*.70,y+r*.55,x-r*.12,y+r*.88);CGContextStrokePath(c);
            CGContextSetFillColorWithColor(c,[UIColor.whiteColor colorWithAlphaComponent:.8].CGColor);CGContextFillEllipseInRect(c,CGRectMake(x+r*.18,y+r*.7,.9,.65));CGColorSpaceRelease(space);
        }else{
            UIColor *tint=kind==1?rs_hex(0xFFE4B1):(kind==2?rs_hex(0x9FEFFF):rs_hex(0xF2FAFF));CGFloat r=13,x=17,y=21;
            CGContextSaveGState(c);CGContextSetShadowWithColor(c,CGSizeZero,2.1,[tint colorWithAlphaComponent:.8].CGColor);
            CGContextSetStrokeColorWithColor(c,tint.CGColor);CGContextSetLineWidth(c,.9);CGContextSetLineCap(c,kCGLineCapRound);
            for(int arm=0;arm<6;arm++){
                CGFloat a=arm*M_PI/3,dx=cos(a),dy=sin(a);
                CGContextMoveToPoint(c,x,y);CGContextAddLineToPoint(c,x+dx*r,y+dy*r);
                for(int fork=0;fork<2;fork++)for(int j=-1;j<=1;j+=2){
                    CGFloat f=fork?.75:.47,b=a+j*.75,bx=x+dx*r*f,by=y+dy*r*f;
                    CGContextMoveToPoint(c,bx,by);CGContextAddLineToPoint(c,bx+cos(b)*r*.27,by+sin(b)*r*.27);
                }
            }CGContextStrokePath(c);CGContextRestoreGState(c);
            CGContextSetFillColorWithColor(c,[UIColor.whiteColor colorWithAlphaComponent:.95].CGColor);CGContextFillEllipseInRect(c,CGRectMake(x-1.0,y-1.0,2,2));
        }
    }];sprites[@(kind)]=sprite;return sprite;
}
static UIImage *rs_weather_lightning(NSInteger side,UIColor *accent){
    static NSCache<NSString *,UIImage *> *images;static dispatch_once_t once;
    dispatch_once(&once,^{images=[NSCache new];images.countLimit=24;images.totalCostLimit=10*1024*1024;});
    CGFloat red=0,green=0,blue=0,alpha=0;[accent getRed:&red green:&green blue:&blue alpha:&alpha];
    NSString *key=[NSString stringWithFormat:@"%ld/%.2f/%.2f/%.2f",(long)side,red,green,blue];UIImage *cached=[images objectForKey:key];if(cached)return cached;
    UIGraphicsImageRendererFormat *format=[UIGraphicsImageRendererFormat defaultFormat];format.scale=2;format.opaque=NO;
    UIGraphicsImageRenderer *r=[[UIGraphicsImageRenderer alloc] initWithSize:CGSizeMake(116,360) format:format];
    UIImage *im=[r imageWithActions:^(UIGraphicsImageRendererContext *ctx){
        CGContextRef c=ctx.CGContext;CGColorSpaceRef space=CGColorSpaceCreateDeviceRGB();
        CGContextSaveGState(c);if(side%2){CGContextTranslateCTM(c,116,0);CGContextScaleCTM(c,-1,1);}
        UIColor *tint=rs_blend(rs_hex(0x72DBFF),accent,.42);rs_glow(c,space,CGPointMake(21,77),60,tint,.24);
        // Thin branching filaments with uneven segments and soft blue-white cores.
        CGPoint nodes[]={CGPointMake(12,-5),CGPointMake(32,47),CGPointMake(17,87),CGPointMake(53,128),CGPointMake(34,184),CGPointMake(64,221),CGPointMake(39,263),CGPointMake(59,321),CGPointMake(48,361)};
        CGMutablePathRef trunk=CGPathCreateMutable();
        for(int i=0;i<8;i++)rs_bolt_path(trunk,nodes[i],nodes[i+1],319+side*67+i*29,8+(i%3)*4,6);
        rs_neon_path(c,trunk,tint,2.05,1);CGPathRelease(trunk);
        for(int i=1;i<8;i++){
            CGPoint origin=nodes[i],end=CGPointMake(i%2?96:5,origin.y+28+(i%3)*8);CGMutablePathRef twig=CGPathCreateMutable();
            rs_bolt_path(twig,origin,end,80+side*9+i*12,11,8);
            if(i%2){CGPoint branch=CGPointMake((origin.x+end.x)*.5,(origin.y+end.y)*.5);rs_bolt_path(twig,branch,CGPointMake(109,end.y-8),121+i,8,5);}
            rs_neon_path(c,twig,tint,.82,.75);CGPathRelease(twig);
        }
        CGContextRestoreGState(c);rs40_feather_sprite(c,CGSizeMake(116,360));CGColorSpaceRelease(space);
    }];[images setObject:im forKey:key cost:(NSUInteger)(im.size.width*im.size.height*im.scale*im.scale*4)];return im;
}
// Cached translucent cloud puffs. The GPU moves a handful of small sprites;
// there is no blur filter, display-link loop or full-screen smoke repaint.
static UIImage *rs_weather_mist38(UIColor *accent){
    static NSCache<UIColor *,UIImage *> *cache;static dispatch_once_t once;dispatch_once(&once,^{cache=[NSCache new];cache.countLimit=12;cache.totalCostLimit=3*1024*1024;});UIImage *cached=[cache objectForKey:accent];if(cached)return cached;
    UIGraphicsImageRendererFormat *fmt=[UIGraphicsImageRendererFormat defaultFormat];fmt.scale=1;fmt.opaque=NO;UIGraphicsImageRenderer *r=[[UIGraphicsImageRenderer alloc]initWithSize:CGSizeMake(192,160) format:fmt];
    UIImage *im=[r imageWithActions:^(UIGraphicsImageRendererContext *ctx){CGContextRef c=ctx.CGContext;CGColorSpaceRef cs=CGColorSpaceCreateDeviceRGB();UIColor *tint=rs_blend(rs_hex(0xB8DDEB),accent,.10);for(int i=0;i<18;i++){CGFloat phase=i/17.0;CGPoint center=CGPointMake(12+phase*168,80+sin(phase*8)*20);rs_glow(c,cs,center,48+sin(phase*5)*10,tint,.15);}CGContextSaveGState(c);CGContextSetBlendMode(c,kCGBlendModeDestinationIn);CGContextTranslateCTM(c,96,80);CGContextScaleCTM(c,1.2,1);NSArray *maskColors=@[(id)UIColor.whiteColor.CGColor,(id)UIColor.whiteColor.CGColor,(id)UIColor.clearColor.CGColor];CGFloat maskStops[]={0,.35,1};CGGradientRef mask=CGGradientCreateWithColors(cs,(__bridge CFArrayRef)maskColors,maskStops);CGContextDrawRadialGradient(c,mask,CGPointZero,0,CGPointZero,80,kCGGradientDrawsBeforeStartLocation|kCGGradientDrawsAfterEndLocation);CGGradientRelease(mask);CGContextRestoreGState(c);CGColorSpaceRelease(cs);}];[cache setObject:im forKey:accent cost:192*160*4];return im;
}
@interface RSRoyalAtmosphere : UIView
- (void)rs_sync;
@end
@implementation RSRoyalAtmosphere {
    NSString *_weatherSignature;
    CALayer *_weatherCanvas;
}
- (instancetype)initWithFrame:(CGRect)frame {
    if((self=[super initWithFrame:frame])){
        self.userInteractionEnabled=NO;self.accessibilityElementsHidden=YES;self.backgroundColor=UIColor.clearColor;self.opaque=NO;self.clipsToBounds=YES;
        NSNotificationCenter *n=NSNotificationCenter.defaultCenter;
        [n addObserver:self selector:@selector(rs_environment:) name:NSProcessInfoPowerStateDidChangeNotification object:nil];
        [n addObserver:self selector:@selector(rs_environment:) name:UIAccessibilityReduceMotionStatusDidChangeNotification object:nil];
        [n addObserver:self selector:@selector(rs_environment:) name:UIApplicationDidEnterBackgroundNotification object:nil];
        [n addObserver:self selector:@selector(rs_environment:) name:UIApplicationWillEnterForegroundNotification object:nil];
    }return self;
}
- (void)dealloc {[NSNotificationCenter.defaultCenter removeObserver:self];}
- (void)rs_environment:(NSNotification *)note {
    if([note.name isEqualToString:UIApplicationDidEnterBackgroundNotification]){
        _weatherSignature=nil;for(CALayer *l in [self.layer.sublayers copy])[l removeFromSuperlayer];return;
    }
    _weatherSignature=nil;[self rs_sync];
}
- (void)didMoveToWindow {[super didMoveToWindow];if(!self.window){_weatherSignature=nil;for(CALayer *l in [self.layer.sublayers copy])[l removeFromSuperlayer];}else [self rs_sync];}
- (void)layoutSubviews {[super layoutSubviews];[self rs_sync];}
- (void)rs_particle:(UIImage *)image index:(NSInteger)i snow:(BOOL)snow reduced:(BOOL)reduced width:(CGFloat)w height:(CGFloat)h{
    BOOL near=i%4==0;
    CGFloat size=snow?(12+pow(rs_hash(i*19+43),1.4)*17):(near?10+rs_hash(i*9+43)*4:5+rs_hash(i*9+43)*2);
    CGFloat x=rs_hash(i*37+(snow?71:13))*w;
    CGFloat phase=rs_hash(i*11+(snow?15:79));
    CFTimeInterval duration=snow?17+rs_hash(i*7+21)*16:(near?1.7:1.1)+rs_hash(i*7+71)*1.8;
    CGFloat drift=snow?(13+rs_hash(i*7)*16):(10+rs_hash(i*11)*15);
    CALayer *layer=[CALayer layer];layer.contents=(__bridge id)image.CGImage;layer.contentsScale=image.scale;
    layer.name=snow?@"RS38Snow":@"RS38Rain";layer.bounds=CGRectMake(0,0,size,snow?size*42/34:(near?27:18)+rs_hash(i*31)*15);layer.opacity=snow?(.65+rs_hash(i*23+4)*.25):(.65+rs_hash(i*13)*.27);
    CGPoint from=CGPointMake(x-drift,-24),to=CGPointMake(x+drift,h+24);
    layer.position=CGPointMake(x-drift+drift*2*phase,-24+(h+48)*phase);
    [_weatherCanvas addSublayer:layer];
    if(!reduced){
        if(snow){
            CAKeyframeAnimation *fall=[CAKeyframeAnimation animationWithKeyPath:@"position"];
            NSMutableArray *values=[NSMutableArray new];NSMutableArray *times=[NSMutableArray new];
            for(int j=0;j<=8;j++){CGFloat q=j/8.0;CGPoint p=CGPointMake(from.x+(to.x-from.x)*q+sin(q*M_PI*2+i)*drift*.38,-24+(h+48)*q);[values addObject:[NSValue valueWithCGPoint:p]];[times addObject:@(q)];}
            fall.values=values;fall.keyTimes=times;fall.calculationMode=kCAAnimationLinear;fall.duration=duration;fall.repeatCount=HUGE_VALF;fall.beginTime=[layer convertTime:CACurrentMediaTime() fromLayer:nil]-phase*duration;[layer addAnimation:fall forKey:@"RSFall"];
            CABasicAnimation *spin=[CABasicAnimation animationWithKeyPath:@"transform.rotation.z"];spin.fromValue=@(i*.6);spin.toValue=@(i*.6+(i%2?-1:1)*M_PI*2);spin.duration=18+i%12;spin.repeatCount=HUGE_VALF;[layer addAnimation:spin forKey:@"RSFlakeTurn"];
        }else{
            CABasicAnimation *fall=[CABasicAnimation animationWithKeyPath:@"position"];fall.fromValue=[NSValue valueWithCGPoint:from];fall.toValue=[NSValue valueWithCGPoint:to];fall.duration=duration;fall.repeatCount=HUGE_VALF;fall.beginTime=[layer convertTime:CACurrentMediaTime() fromLayer:nil]-phase*duration;fall.timingFunction=[CAMediaTimingFunction functionWithName:kCAMediaTimingFunctionLinear];[layer addAnimation:fall forKey:@"RSFall"];
            CAKeyframeAnimation *fade=[CAKeyframeAnimation animationWithKeyPath:@"opacity"];fade.values=@[@0,@(layer.opacity),@(layer.opacity),@0];fade.keyTimes=@[@0,@.10,@.88,@1];fade.duration=duration;fade.repeatCount=HUGE_VALF;fade.beginTime=fall.beginTime;[layer addAnimation:fade forKey:@"RS38RainFade"];
        }
    }
}
- (void)rs_sync {
    CGFloat w=self.bounds.size.width,fullH=self.bounds.size.height;if(!self.window||w<1||fullH<1)return;
    if(UIApplication.sharedApplication.applicationState==UIApplicationStateBackground)return;
    BOOL snow=rs_enabled(@"RSRoyalSnow",YES),rain=rs_enabled(@"RSRoyalRain",YES),lightning=rs_enabled(@"RSRoyalLightning",YES),mist=rs_enabled(@"RSRoyalFog",YES);
    BOOL reduced=UIAccessibilityIsReduceMotionEnabled(),low=NSProcessInfo.processInfo.lowPowerModeEnabled;
    UIEdgeInsets safe=self.safeAreaInsets;CGFloat h=MAX(1,fullH-safe.top-safe.bottom);
    UIColor *accent=dm_accent_color();NSString *signature=[NSString stringWithFormat:@"%.0fx%.0f/%.0f/%.0f/%d%d%d%d%d%d/%lu",w,fullH,safe.top,safe.bottom,snow,rain,lightning,mist,reduced,low,(unsigned long)dm_accent_index()];
    if([_weatherSignature isEqualToString:signature])return;_weatherSignature=[signature copy];
    [CATransaction begin];[CATransaction setDisableActions:YES];
    for(CALayer *l in [self.layer.sublayers copy])[l removeFromSuperlayer];
    if(mist){
        UIImage *im=rs_weather_mist38(accent);
        for(int corner=0;corner<4;corner++)for(int puff=0;puff<(low?1:2);puff++){
            CGFloat cw=MIN(w*.58,245),ch=MIN(fullH*.24,205);CALayer *cloud=[CALayer layer];cloud.name=@"RS38Fog";cloud.contents=(__bridge id)im.CGImage;cloud.contentsScale=im.scale;cloud.bounds=CGRectMake(0,0,cw,ch);
            CGFloat x=(corner&1)?w-cw*.48:cw*.48,y=(corner&2)?fullH-ch*.38:ch*.38;cloud.position=CGPointMake(x+(puff?9:-8),y);cloud.opacity=reduced?.26:(puff?.34:.52);[self.layer addSublayer:cloud];
            if(!reduced){
                CABasicAnimation *drift=[CABasicAnimation animationWithKeyPath:@"position"];drift.fromValue=[NSValue valueWithCGPoint:cloud.position];drift.toValue=[NSValue valueWithCGPoint:CGPointMake(x+((corner&1)?-38:38),y+((corner&2)?-26:26))];
                CABasicAnimation *breathe=[CABasicAnimation animationWithKeyPath:@"transform.scale"];breathe.fromValue=@.92;breathe.toValue=@1.18;
                CABasicAnimation *fade=[CABasicAnimation animationWithKeyPath:@"opacity"];fade.fromValue=@(cloud.opacity*.75);fade.toValue=@(cloud.opacity*1.12);
                CFTimeInterval duration=(low?17:10)+corner*1.7+puff*3;drift.duration=duration;breathe.duration=duration;fade.duration=duration;CAAnimationGroup *flow=[CAAnimationGroup animation];flow.animations=@[drift,breathe,fade];flow.duration=duration;flow.autoreverses=YES;flow.repeatCount=HUGE_VALF;flow.timeOffset=corner*2+puff*7;flow.timingFunction=[CAMediaTimingFunction functionWithName:kCAMediaTimingFunctionEaseInEaseOut];[cloud addAnimation:flow forKey:@"RS38MistDrift"];
            }
        }
    }
    _weatherCanvas=[CALayer layer];_weatherCanvas.name=@"RS38WeatherCanvas";_weatherCanvas.frame=CGRectMake(0,safe.top,w,h);_weatherCanvas.masksToBounds=YES;[self.layer addSublayer:_weatherCanvas];
    if(lightning){
        for(NSInteger i=0;i<(low?2:4);i++){
            BOOL right=i%2;UIImage *im=rs_weather_lightning(i,accent);CALayer *layer=[CALayer layer];layer.name=@"RS38Lightning";layer.contents=(__bridge id)im.CGImage;layer.contentsScale=im.scale;
            CGFloat lw=MIN(w*.22,92),lh=MIN(h*.57,450);layer.frame=CGRectMake(right?w-lw:0,(i<2?(right?h*.40:0):h*.19),lw,lh);layer.opacity=reduced?.34:.42;[_weatherCanvas addSublayer:layer];
            if(!reduced){CAKeyframeAnimation *pulse=[CAKeyframeAnimation animationWithKeyPath:@"opacity"];pulse.values=@[@.32,@.42,@.82,@.55,@.40,@.32];pulse.keyTimes=@[@0,@.22,@.38,@.58,@.80,@1];pulse.duration=(low?12:8.5)+i*1.7;pulse.timeOffset=i*2.1;pulse.repeatCount=HUGE_VALF;pulse.calculationMode=kCAAnimationLinear;[layer addAnimation:pulse forKey:@"RS38LightningPulse"];CABasicAnimation *drift=[CABasicAnimation animationWithKeyPath:@"transform.translation.y"];drift.fromValue=@-5;drift.toValue=@7;drift.duration=11+i;drift.autoreverses=YES;drift.repeatCount=HUGE_VALF;[layer addAnimation:drift forKey:@"RS38LightningDrift"];}
        }
    }
    if(rain)for(NSInteger i=0;i<(low?14:28);i++)[self rs_particle:rs_weather_sprite(i%4==0?3:4) index:i snow:NO reduced:reduced width:w height:h];
    if(snow)for(NSInteger i=0;i<(low?7:12);i++)[self rs_particle:rs_weather_sprite(i%6==0?1:i%4==0?2:0) index:i snow:YES reduced:reduced width:w height:h];
    [CATransaction commit];
}
@end

// Fixed viewport ornament; never intercepts touches or scrolls with content.
@interface RSRoyalViewportFrame : UIView
@end
@implementation RSRoyalViewportFrame
- (void)drawRect:(CGRect)rect {
    CGContextRef c=UIGraphicsGetCurrentContext();if(!c)return;
    CGRect edge=CGRectInset(self.bounds,4,4);
    UIBezierPath *outline=[UIBezierPath bezierPathWithRoundedRect:edge cornerRadius:27];
    [[rs38_metal(dm_accent_color()) colorWithAlphaComponent:.92] setStroke];outline.lineWidth=1;[outline stroke];
    CGFloat w=CGRectGetWidth(self.bounds),h=CGRectGetHeight(self.bounds);
    for(int i=0;i<4;i++){
        CGContextSaveGState(c);CGContextTranslateCTM(c,(i&1)?w:0,(i&2)?h:0);CGContextScaleCTM(c,(i&1)?-1:1,(i&2)?-1:1);
        UIBezierPath *corner=[UIBezierPath bezierPath];[corner moveToPoint:CGPointMake(7,55)];[corner addLineToPoint:CGPointMake(7,28)];[corner addQuadCurveToPoint:CGPointMake(28,7) controlPoint:CGPointMake(7,7)];[corner addLineToPoint:CGPointMake(55,7)];
        CGContextSetShadowWithColor(c,CGSizeZero,5,[dm_accent_color() colorWithAlphaComponent:.6].CGColor);[rs38_metal(dm_accent_color()) setStroke];corner.lineWidth=2.4;[corner stroke];CGContextRestoreGState(c);
    }
}
@end
static void rs_attach_viewport_frame(UIView *host) {
    if(!host)return;UIView *existing=[host viewWithTag:0x52534636];if(existing){[existing setNeedsDisplay];return;}
    RSRoyalViewportFrame *frame=[[RSRoyalViewportFrame alloc]initWithFrame:host.bounds];frame.tag=0x52534636;frame.autoresizingMask=UIViewAutoresizingFlexibleWidth|UIViewAutoresizingFlexibleHeight;frame.contentMode=UIViewContentModeRedraw;frame.backgroundColor=UIColor.clearColor;frame.opaque=NO;frame.userInteractionEnabled=NO;frame.accessibilityElementsHidden=YES;frame.layer.zPosition=1001;[host addSubview:frame];
}

static void rs_attach_atmosphere(UIView *host) {
    if(!host)return;
    rs38_apply_accent(dm_accent_color());
    rs_attach_viewport_frame(host);
    RSRoyalAtmosphere *fx=(RSRoyalAtmosphere *)[host viewWithTag:0x52535758];
    if(![fx isKindOfClass:RSRoyalAtmosphere.class]){
        fx=[RSRoyalAtmosphere new];fx.tag=0x52535758;fx.translatesAutoresizingMaskIntoConstraints=NO;
        [host addSubview:fx];
        [NSLayoutConstraint activateConstraints:@[[fx.topAnchor constraintEqualToAnchor:host.topAnchor],[fx.bottomAnchor constraintEqualToAnchor:host.bottomAnchor],[fx.leadingAnchor constraintEqualToAnchor:host.leadingAnchor],[fx.trailingAnchor constraintEqualToAnchor:host.trailingAnchor]]];
    }
    [host bringSubviewToFront:fx];fx.layer.zPosition=999;[fx rs_sync];
}

@interface RSRoyalHeroArt : UIImageView
@end
@implementation RSRoyalHeroArt
@end
static UIView *rs_hero(NSString *device,UIColor *accent,void (^settings)(void),void (^news)(void)) {
    NSString *model=[[device componentsSeparatedByString:@" ("]firstObject]?:UIDevice.currentDevice.model;
    UIView *banner=rs37_banner(@"RANDY MOD RS",[NSString stringWithFormat:@"%@ · iOS %@",model,UIDevice.currentDevice.systemVersion]);
    UIButton *updates=rs_card(rs40_translate(@"Novedades",@"News"),nil,@"bell",accent,NO,news),*gear=rs_card(rs40_translate(@"Ajustes",@"Settings"),nil,@"gearshape",accent,NO,settings);
    UIStackView *actions=rs_stack(@[updates,gear],NO,8);actions.distribution=UIStackViewDistributionFillEqually;[actions.heightAnchor constraintEqualToConstant:42].active=YES;
    return rs_stack(@[banner,actions],YES,9);
}

@interface RSRoyalToolsController : UITableViewController
- (instancetype)initWithSections:(NSArray<NSDictionary *> *)sections onSelection:(void (^)(NSString *rid))callback;
@end
@implementation RSRoyalToolsController {
    NSArray<NSDictionary *> *_sections;
    void (^_selection)(NSString *);
}
- (instancetype)initWithSections:(NSArray<NSDictionary *> *)sections onSelection:(void (^)(NSString *rid))callback {
    if((self=[super initWithStyle:UITableViewStyleInsetGrouped])){
        _sections=[sections copy];_selection=[callback copy];self.title=@"Herramientas";
    }return self;
}
- (void)viewDidLoad {
    [super viewDidLoad];
    self.navigationItem.largeTitleDisplayMode=UINavigationItemLargeTitleDisplayModeNever;
    dm_style_table(self.tableView);
}
- (NSInteger)numberOfSectionsInTableView:(UITableView *__unused)tableView {return (NSInteger)_sections.count;}
- (NSInteger)tableView:(UITableView *__unused)tableView numberOfRowsInSection:(NSInteger)section {return (NSInteger)[_sections[(NSUInteger)section][@"rows"] count];}
- (NSString *)tableView:(UITableView *__unused)tableView titleForHeaderInSection:(NSInteger)section {return WQLocalized(_sections[(NSUInteger)section][@"title"]);}
- (UITableViewCell *)tableView:(UITableView *__unused)tableView cellForRowAtIndexPath:(NSIndexPath *)path {
    UITableViewCell *cell=[[UITableViewCell alloc] initWithStyle:UITableViewCellStyleDefault reuseIdentifier:nil];
    NSDictionary *row=_sections[(NSUInteger)path.section][@"rows"][(NSUInteger)path.row];
    UIListContentConfiguration *content=cell.defaultContentConfiguration;
    content.text=WQLocalized(row[@"title"]); content.image=dm_badge_image(row[@"symbol"],row[@"color"]);
    cell.contentConfiguration=content;cell.accessoryType=UITableViewCellAccessoryDisclosureIndicator;dm_style_cell(cell);return cell;
}
- (void)tableView:(UITableView *)tableView didSelectRowAtIndexPath:(NSIndexPath *)path {
    [tableView deselectRowAtIndexPath:path animated:YES];
    NSDictionary *row=_sections[(NSUInteger)path.section][@"rows"][(NSUInteger)path.row];if(_selection)_selection(row[@"id"]);
}
@end

static UIButton *rs_tab(NSString *title,NSString *symbol,UIColor *accent,BOOL active,void(^action)(void)){
    UIButtonConfiguration *cfg=[UIButtonConfiguration plainButtonConfiguration];cfg.title=title;
    cfg.image=[[UIImage systemImageNamed:symbol withConfiguration:[UIImageSymbolConfiguration configurationWithPointSize:22 weight:UIFontWeightSemibold]] imageWithTintColor:active?accent:UIColor.whiteColor renderingMode:UIImageRenderingModeAlwaysOriginal];
    cfg.imagePlacement=NSDirectionalRectEdgeTop;cfg.imagePadding=3;
    cfg.baseForegroundColor=UIColor.whiteColor;cfg.contentInsets=NSDirectionalEdgeInsetsMake(4,2,4,2);
    cfg.titleTextAttributesTransformer=^NSDictionary *(NSDictionary *incoming){NSMutableDictionary *a=[incoming mutableCopy];a[NSFontAttributeName]=[UIFont systemFontOfSize:12 weight:UIFontWeightSemibold];return a;};
    if(active){UIBackgroundConfiguration *bg=[UIBackgroundConfiguration clearConfiguration];bg.cornerRadius=25;bg.image=rs_crystal_surface(accent,NO,4);bg.imageContentMode=UIViewContentModeScaleToFill;bg.strokeColor=rs38_metal(accent);bg.strokeWidth=1.65;cfg.background=bg;}
    return [UIButton buttonWithConfiguration:cfg primaryAction:[UIAction actionWithHandler:^(UIAction *__unused a){if(action)action();}]];
}

