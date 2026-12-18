/* Royal Crystal interface kit for the authorized WQFiles source revision.
   Visual changes only. Original project and copyright notices remain intact. */
#import <UIKit/UIKit.h>
#import <QuartzCore/QuartzCore.h>
#include <math.h>

static UIColor *rs_hex(unsigned int rgb) {
    return [UIColor colorWithRed:((rgb>>16)&255)/255.0 green:((rgb>>8)&255)/255.0 blue:(rgb&255)/255.0 alpha:1];
}
static UIColor *rs_gold(void) { return rs_hex(0xFAD58C); }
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
static UIImage *rs_crystal_surface(UIColor *accent, BOOL featured, NSInteger variant) {
    BOOL swatch=variant>=5;BOOL bevel=featured&&!swatch;
    CGSize size=swatch?CGSizeMake(180,150):CGSizeMake(480,featured?150:180);
    UIGraphicsImageRendererFormat *format=[UIGraphicsImageRendererFormat defaultFormat];format.scale=1;
    UIGraphicsImageRenderer *renderer=[[UIGraphicsImageRenderer alloc] initWithSize:size format:format];
    return [renderer imageWithActions:^(UIGraphicsImageRendererContext *ctx){
        CGContextRef c=ctx.CGContext; CGFloat w=size.width,h=size.height;
        CGColorSpaceRef space=CGColorSpaceCreateDeviceRGB();
        UIColor *ice=rs_hex(0x90EFFF);UIColor *gold=rs_gold();
        NSArray *colors=@[(id)rs_hex(0x17354C).CGColor,(id)rs_hex(0x071B2D).CGColor,(id)rs_hex(0x020C18).CGColor,(id)rs_hex(0x0B2941).CGColor];
        CGFloat stops[]={0,.18,.69,1};CGGradientRef grad=CGGradientCreateWithColors(space,(__bridge CFArrayRef)colors,stops);
        CGContextDrawLinearGradient(c,grad,CGPointZero,CGPointMake(0,h),0);CGGradientRelease(grad);
        UIImage *photo=[UIImage imageNamed:@"RSRoyalGlass.jpg"];
        [photo drawInRect:(CGRect){CGPointZero,size} blendMode:kCGBlendModeScreen alpha:swatch?.68:.47];
        rs_glow(c,space,CGPointMake(w*.02,h*.12),w*.57,accent,featured?.53:.23);
        rs_glow(c,space,CGPointMake(w*.96,h*.97),w*.49,accent,featured?.71:.29);
        rs_glow(c,space,CGPointMake(w*.50,h*.98),w*.29,ice,bevel?.73:.19);
        // Fine facets and realistic condensation, with bright reflective edges.
        for(NSInteger i=0;i<(swatch?9:15);i++){
            CGFloat x=rs_hash(i+variant*89)*w,y=rs_hash(i*7+variant*33)*h;
            CGContextMoveToPoint(c,x,y);CGContextAddLineToPoint(c,x+w*.23,y-h*.35);CGContextAddLineToPoint(c,x+w*.34,y+h*.29);CGContextClosePath(c);
            CGContextSetFillColorWithColor(c,[accent colorWithAlphaComponent:i%3==0?.080:.035].CGColor);CGContextFillPath(c);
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
        for(NSInteger i=0;i<(swatch?10:30);i++){
            CGFloat x=8+rs_hash(i*47+variant*51)*(w-16), y=7+rs_hash(i*81+variant*17)*(h-14);
            CGFloat r=1.0+pow(rs_hash(i*31+5),3)*4.7;
            CGContextSaveGState(c);CGContextSetShadowWithColor(c,CGSizeMake(0,1.5),2,[UIColor.blackColor colorWithAlphaComponent:.85].CGColor);
            CGContextSetFillColorWithColor(c,[rs_hex(0x02131F) colorWithAlphaComponent:.61].CGColor);CGContextFillEllipseInRect(c,CGRectMake(x-r,y-r,r*2,r*2.15));
            CGContextSetShadowWithColor(c,CGSizeZero,0,NULL);CGContextSetStrokeColorWithColor(c,[ice colorWithAlphaComponent:.45].CGColor);CGContextSetLineWidth(c,.55);CGContextStrokeEllipseInRect(c,CGRectMake(x-r,y-r,r*2,r*2.15));
            CGContextSetFillColorWithColor(c,[UIColor.whiteColor colorWithAlphaComponent:.83].CGColor);CGContextFillEllipseInRect(c,CGRectMake(x-r*.58,y-r*.74,MAX(1,r*.65),MAX(.7,r*.40)));CGContextRestoreGState(c);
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
}

static UILabel *rs_label(NSString *text, CGFloat size, UIFontWeight weight) {
    UILabel *label = [UILabel new];
    label.text = text;
    label.font = [UIFont systemFontOfSize:size weight:weight];
    label.textColor = rs_text();
    label.numberOfLines = 1;
    label.adjustsFontSizeToFitWidth = YES;
    label.minimumScaleFactor = 0.68;
    return label;
}
static void rs_glass(UIView *view, UIColor *accent, CGFloat radius) {
    view.backgroundColor = [[rs_hex(0x0A1A30) colorWithAlphaComponent:0.94] resolvedColorWithTraitCollection:view.traitCollection];
    view.layer.cornerRadius = radius;
    view.layer.cornerCurve = kCACornerCurveContinuous;
    view.layer.borderWidth = 1.25;
    view.layer.borderColor = [accent colorWithAlphaComponent:0.86].CGColor;
    view.clipsToBounds = YES;
    UIImageView *texture=[[UIImageView alloc] initWithImage:rs_crystal_surface(accent,NO,2)];
    texture.contentMode=UIViewContentModeScaleToFill;texture.frame=view.bounds;
    texture.autoresizingMask=UIViewAutoresizingFlexibleWidth|UIViewAutoresizingFlexibleHeight;
    texture.alpha=1;texture.userInteractionEnabled=NO;[view insertSubview:texture atIndex:0];
}
static UIStackView *rs_stack(NSArray<UIView *> *views, BOOL vertical, CGFloat spacing) {
    UIStackView *stack = [[UIStackView alloc] initWithArrangedSubviews:views];
    stack.axis = vertical ? UILayoutConstraintAxisVertical : UILayoutConstraintAxisHorizontal;
    stack.spacing = spacing;
    stack.alignment = UIStackViewAlignmentFill;
    return stack;
}
static UIView *rs_panel(NSArray<UIView *> *views, UIColor *accent) {
    UIStackView *stack = rs_stack(views, YES, 9);
    UIView *panel = [UIView new];
    rs_glass(panel, accent, 20);
    stack.translatesAutoresizingMaskIntoConstraints = NO;
    [panel addSubview:stack];
    [NSLayoutConstraint activateConstraints:@[
        [stack.topAnchor constraintEqualToAnchor:panel.topAnchor constant:12],
        [stack.bottomAnchor constraintEqualToAnchor:panel.bottomAnchor constant:-12],
        [stack.leadingAnchor constraintEqualToAnchor:panel.leadingAnchor constant:12],
        [stack.trailingAnchor constraintEqualToAnchor:panel.trailingAnchor constant:-12]
    ]];
    return panel;
}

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
    }else cfg.image=[symbolImage imageWithTintColor:featured?UIColor.whiteColor:accent renderingMode:UIImageRenderingModeAlwaysOriginal];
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
    background.backgroundColor = [rs_hex(0x0A223A) colorWithAlphaComponent:0.94];
    background.image=rs_crystal_surface(accent,featured,featured?3:1);
    background.imageContentMode=UIViewContentModeScaleToFill;
    background.strokeColor = featured?rs_gold():[accent colorWithAlphaComponent:.93];
    background.strokeWidth = featured?1.6:1.05;
    background.cornerRadius = 19;
    cfg.background = background;
    UIButton *b = [UIButton buttonWithConfiguration:cfg primaryAction:[UIAction actionWithHandler:^(UIAction *__unused a) { if (action) action(); }]];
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
    UIGraphicsImageRenderer *render=[[UIGraphicsImageRenderer alloc] initWithSize:CGSizeMake(52,39)];
    UIImage *tile=[render imageWithActions:^(UIGraphicsImageRendererContext *ctx){
        CGContextRef c=ctx.CGContext;CGRect rect=CGRectMake(1,1,50,37);
        UIBezierPath *edge=[UIBezierPath bezierPathWithRoundedRect:rect cornerRadius:12];[edge addClip];
        [rs_crystal_surface(color,NO,4) drawInRect:rect];
        CGContextSetShadowWithColor(c,CGSizeZero,4,[color colorWithAlphaComponent:.65].CGColor);
        if(mark)[mark drawInRect:CGRectMake(13,6,26,26)];else [[UIImage systemImageNamed:@"link"] drawInRect:CGRectMake(13,6,26,26)];
        CGContextSetShadowWithColor(c,CGSizeZero,0,NULL);edge.lineWidth=1.1;[[color colorWithAlphaComponent:.70] setStroke];[edge stroke];
    }];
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
    if([d boolForKey:@"RSRoyalWeatherR4Initialized"])return;
    // The R4 redesign starts with all effects on; subsequent changes are preserved.
    for(NSString *key in @[@"RSRoyalSnow",@"RSRoyalRain",@"RSRoyalLightning"])[d setBool:YES forKey:key];
    [d setBool:YES forKey:@"RSRoyalWeatherR4Initialized"];
}
@interface RSRoyalAtmosphere : UIView
- (void)rs_sync;
@end
@implementation RSRoyalAtmosphere {
    CADisplayLink *_display;
}
- (instancetype)initWithFrame:(CGRect)frame{
    if((self=[super initWithFrame:frame])){
        self.userInteractionEnabled=NO;self.accessibilityElementsHidden=YES;self.backgroundColor=UIColor.clearColor;self.opaque=NO;self.clipsToBounds=YES;
        self.contentMode=UIViewContentModeRedraw;
    }return self;
}
- (void)didMoveToWindow{
    [super didMoveToWindow];[self rs_sync];
}
- (void)rs_sync {
    [_display invalidate];_display=nil;
    if(self.window&&!UIAccessibilityIsReduceMotionEnabled()&&(rs_enabled(@"RSRoyalSnow",YES)||rs_enabled(@"RSRoyalRain",YES)||rs_enabled(@"RSRoyalLightning",YES))){
        _display=[CADisplayLink displayLinkWithTarget:self selector:@selector(rs_tick:)];
        _display.preferredFramesPerSecond=22;[_display addToRunLoop:NSRunLoop.mainRunLoop forMode:NSRunLoopCommonModes];
    }
    [self setNeedsDisplay];
}
- (void)rs_tick:(CADisplayLink *__unused)link{[self setNeedsDisplay];}
- (void)drawRect:(CGRect)rect{
    (void)rect;CGContextRef c=UIGraphicsGetCurrentContext();
    CGFloat w=CGRectGetWidth(self.bounds),h=CGRectGetHeight(self.bounds);if(w<1||h<1||!c)return;
    BOOL reduced=UIAccessibilityIsReduceMotionEnabled();double t=reduced?0:CACurrentMediaTime();
    UIColor *accent=dm_accent_color();
    if(rs_enabled(@"RSRoyalRain",YES)){
        for(int i=0;i<35;i++){
            CGFloat k=(CGFloat)i;
            CGFloat y=(CGFloat)fmod(k*131+t*(72+i%6*13),h+40)-20;
            CGFloat x=(CGFloat)fmod(k*79+11+y*.09,w+16)-8;
            CGFloat size=2+(i%5)*.75;
            CGContextSetFillColorWithColor(c,[rs_hex(0x80E9FF) colorWithAlphaComponent:.34].CGColor);
            CGContextBeginPath(c);CGContextMoveToPoint(c,x,y-size*2.4);
            CGContextAddQuadCurveToPoint(c,x-size*1.7,y+size*.4,x,y+size);
            CGContextAddQuadCurveToPoint(c,x+size*1.7,y+size*.4,x,y-size*2.4);CGContextFillPath(c);
            CGContextSetStrokeColorWithColor(c,[UIColor.whiteColor colorWithAlphaComponent:.52].CGColor);CGContextSetLineWidth(c,.8);
            CGContextMoveToPoint(c,x-size*.4,y-size*.1);CGContextAddQuadCurveToPoint(c,x-size*.7,y+size*.45,x,y+size*.60);CGContextStrokePath(c);
            CGContextSetStrokeColorWithColor(c,[accent colorWithAlphaComponent:.32].CGColor);CGContextSetLineWidth(c,.6);
            CGContextMoveToPoint(c,x-.9,y-size*5);CGContextAddLineToPoint(c,x,y-size*2.1);CGContextStrokePath(c);
        }
    }
    if(rs_enabled(@"RSRoyalSnow",YES)){
        for(int i=0;i<42;i++){
            CGFloat k=(CGFloat)i;
            CGFloat y=(CGFloat)fmod(k*97+t*(17+i%5*8),h+34)-17;
            CGFloat x=(CGFloat)fmod(k*137+15+12*sin(t*.65+i),w+22)-11;
            CGFloat r=2.2+(i%7)*.95;
            UIColor *tint=i%5==0?rs_gold():(i%4==0?rs_hex(0x83E9FF):UIColor.whiteColor);
            CGContextSetStrokeColorWithColor(c,[tint colorWithAlphaComponent:.56+(i%3)*.16].CGColor);
            CGContextSetLineWidth(c,.75+(i%3)*.15);CGContextSetLineCap(c,kCGLineCapRound);
            for(int arm=0;arm<6;arm++){
                CGFloat a=(CGFloat)(arm*M_PI/3+t*.10+i*.3);CGFloat dx=cos(a),dy=sin(a);
                CGContextMoveToPoint(c,x,y);CGContextAddLineToPoint(c,x+dx*r,y+dy*r);
                for(int j=-1;j<=1;j+=2){
                    CGFloat b=a+j*.72;CGFloat bx=x+dx*r*.65,by=y+dy*r*.65;
                    CGContextMoveToPoint(c,bx,by);CGContextAddLineToPoint(c,bx+cos(b)*r*.37,by+sin(b)*r*.37);
                }
            }CGContextStrokePath(c);
        }
    }
    if(rs_enabled(@"RSRoyalLightning",YES)){
        // Smooth, slow shimmer: no full-screen flashes. Keep branches away from central text.
        CGFloat strength=(CGFloat)(.31+.26*(1+sin(t*.53))*.5);
        UIColor *light=rs_hex(0x67CFFF);
        for(NSInteger side=0;side<2;side++){
            CGFloat edge=side?w*.94:w*.06;
            CGPoint start=CGPointMake(edge,side?h*.26:0);
            CGPoint end=CGPointMake(side?w*.87:w*.13,side?h*.92:h*.67);
            CGMutablePathRef path=CGPathCreateMutable();
            rs_bolt_path(path,start,end,91+side*71,w*.18,17);
            rs_bolt_path(path,CGPointMake(edge,side?h*.48:h*.20),CGPointMake(side?w*.78:w*.24,side?h*.63:h*.33),157+side*39,w*.10,8);
            rs_neon_path(c,path,light,1.4,strength);CGPathRelease(path);
        }
    }
}
@end

// One overlay for every view in the app navigation stack, including original
// settings and list screens. Never intercept touches or change file operations.
static void rs_attach_atmosphere(UIView *host) {
    if(!host)return;
    RSRoyalAtmosphere *fx=(RSRoyalAtmosphere *)[host viewWithTag:0x52535758];
    if(![fx isKindOfClass:RSRoyalAtmosphere.class]){
        fx=[[RSRoyalAtmosphere alloc] initWithFrame:host.bounds];fx.tag=0x52535758;
        fx.autoresizingMask=UIViewAutoresizingFlexibleWidth|UIViewAutoresizingFlexibleHeight;
        [host addSubview:fx];
    }
    fx.frame=host.bounds;[host bringSubviewToFront:fx];fx.layer.zPosition=999;[fx rs_sync];
}

@interface RSRoyalHeroArt : UIImageView
@end
@implementation RSRoyalHeroArt
- (void)layoutSubviews {
    [super layoutSubviews];
    CAGradientLayer *mask=[CAGradientLayer layer];mask.frame=self.bounds;
    mask.colors=@[(id)UIColor.blackColor.CGColor,(id)UIColor.blackColor.CGColor,(id)[UIColor.blackColor colorWithAlphaComponent:.80].CGColor,(id)UIColor.clearColor.CGColor];
    mask.locations=@[@0,@.90,@.96,@1];self.layer.mask=mask;
}
@end
static UIView *rs_hero(NSString *device, UIColor *accent, void (^settings)(void), void (^news)(void)) {
    UIView *hero=[UIView new];hero.backgroundColor=UIColor.clearColor;hero.clipsToBounds=NO;
    UIImageView *image=[[RSRoyalHeroArt alloc] initWithImage:[UIImage imageNamed:@"RSRoyalHero.jpg"]];
    image.contentMode=UIViewContentModeScaleAspectFit;image.clipsToBounds=YES;image.translatesAutoresizingMaskIntoConstraints=NO;[hero addSubview:image];
    UILabel *title=rs_label(@"RANDY MOD RS",29,UIFontWeightHeavy);title.textAlignment=NSTextAlignmentCenter;
    title.font=[UIFont fontWithName:@"Georgia-Bold" size:30]?:[UIFont systemFontOfSize:29 weight:UIFontWeightHeavy];
    UIGraphicsImageRenderer *metal=[[UIGraphicsImageRenderer alloc] initWithSize:CGSizeMake(1,36)];
    UIImage *goldSilver=[metal imageWithActions:^(UIGraphicsImageRendererContext *ctx){
        CGContextRef c=ctx.CGContext;CGColorSpaceRef space=CGColorSpaceCreateDeviceRGB();
        NSArray *colors=@[(id)rs_hex(0xFFFFFF).CGColor,(id)rs_hex(0xD0E7F7).CGColor,(id)rs_hex(0xFFFFFF).CGColor,(id)rs_gold().CGColor];CGFloat st[]={0,.38,.62,1};
        CGGradientRef g=CGGradientCreateWithColors(space,(__bridge CFArrayRef)colors,st);CGContextDrawLinearGradient(c,g,CGPointZero,CGPointMake(0,36),0);CGGradientRelease(g);CGColorSpaceRelease(space);
    }];
    title.textColor=[UIColor colorWithPatternImage:goldSilver];title.layer.shadowColor=UIColor.blackColor.CGColor;title.layer.shadowRadius=3;title.layer.shadowOpacity=1;title.layer.shadowOffset=CGSizeMake(0,2);
    NSString *name=[[device componentsSeparatedByString:@" ("] firstObject]?:UIDevice.currentDevice.model;
    NSString *shortDevice=[NSString stringWithFormat:@"%@  ·  iOS %@",name,UIDevice.currentDevice.systemVersion];
    UILabel *desc=rs_label(shortDevice,14,UIFontWeightMedium);desc.textAlignment=NSTextAlignmentCenter;desc.textColor=rs_hex(0xE0F4FF);
    UIStackView *captions=rs_stack(@[title,desc],YES,3);captions.translatesAutoresizingMaskIntoConstraints=NO;[hero addSubview:captions];
    UIButton *newsButton=rs_card(@"Novedades",@"",@"bell",rs_gold(),NO,news);
    UIButton *gear=rs_card(@"",@"",@"gearshape",accent,NO,settings);
    UIStackView *top=rs_stack(@[newsButton,gear],NO,6);top.translatesAutoresizingMaskIntoConstraints=NO;[hero addSubview:top];gear.accessibilityLabel=@"Ajustes";
    [NSLayoutConstraint activateConstraints:@[
        [image.topAnchor constraintEqualToAnchor:hero.topAnchor constant:-5],
        [image.leadingAnchor constraintEqualToAnchor:hero.leadingAnchor constant:-14],[image.trailingAnchor constraintEqualToAnchor:hero.trailingAnchor constant:14],
        [image.heightAnchor constraintEqualToAnchor:image.widthAnchor multiplier:(760.0/900.0)],
        [image.bottomAnchor constraintEqualToAnchor:hero.bottomAnchor constant:12],
        [captions.bottomAnchor constraintEqualToAnchor:hero.bottomAnchor constant:-2],[captions.leadingAnchor constraintEqualToAnchor:hero.leadingAnchor constant:2],[captions.trailingAnchor constraintEqualToAnchor:hero.trailingAnchor constant:-2],
        [top.trailingAnchor constraintEqualToAnchor:hero.trailingAnchor constant:-2],[top.topAnchor constraintEqualToAnchor:hero.topAnchor constant:5],
        [gear.widthAnchor constraintEqualToConstant:40],[top.heightAnchor constraintEqualToConstant:36]
    ]];return hero;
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
    if(active){UIBackgroundConfiguration *bg=[UIBackgroundConfiguration clearConfiguration];bg.cornerRadius=25;bg.image=rs_crystal_surface(accent,NO,4);bg.imageContentMode=UIViewContentModeScaleToFill;bg.strokeColor=rs_gold();bg.strokeWidth=1;cfg.background=bg;}
    return [UIButton buttonWithConfiguration:cfg primaryAction:[UIAction actionWithHandler:^(UIAction *__unused a){if(action)action();}]];
}
