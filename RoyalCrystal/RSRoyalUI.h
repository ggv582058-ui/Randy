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
static UIImage *rs_crystal_surface(UIColor *accent, BOOL featured, NSInteger variant) {
    CGSize size=CGSizeMake(480,featured?150:180);
    UIGraphicsImageRendererFormat *format=[UIGraphicsImageRendererFormat defaultFormat];format.scale=1;
    UIGraphicsImageRenderer *renderer=[[UIGraphicsImageRenderer alloc] initWithSize:size format:format];
    return [renderer imageWithActions:^(UIGraphicsImageRendererContext *ctx){
        CGContextRef c=ctx.CGContext; CGFloat w=size.width,h=size.height;
        CGContextSetFillColorWithColor(c,rs_hex(0x041020).CGColor);CGContextFillRect(c,(CGRect){CGPointZero,size});
        UIImage *photo=[UIImage imageNamed:@"RSRoyalGlass.jpg"];
        [photo drawInRect:(CGRect){CGPointZero,size} blendMode:kCGBlendModeNormal alpha:.86];
        CGColorSpaceRef space=CGColorSpaceCreateDeviceRGB();
        NSArray *colors=@[(id)[accent colorWithAlphaComponent:featured?.36:.14].CGColor,(id)[rs_hex(0x071729) colorWithAlphaComponent:.50].CGColor,(id)[accent colorWithAlphaComponent:featured?.33:.17].CGColor];
        CGFloat stops[]={0,.52,1};CGGradientRef g=CGGradientCreateWithColors(space,(__bridge CFArrayRef)colors,stops);
        CGContextDrawLinearGradient(c,g,CGPointMake(0,0),CGPointMake(w,h),0);CGGradientRelease(g);
        for(int i=0;i<10;i++){
            CGFloat x=fmod((i*87+variant*41),w), y=fmod((i*47+variant*13),h);
            CGContextMoveToPoint(c,x,y);CGContextAddLineToPoint(c,x+80,h);CGContextAddLineToPoint(c,x-50,h);
            CGContextClosePath(c);CGContextSetFillColorWithColor(c,[accent colorWithAlphaComponent:i%3==0?.055:.025].CGColor);CGContextFillPath(c);
        }
        // Diagonal crystalline light beams.
        for(int i=0;i<5;i++){
            CGFloat x=fmod((i*119+variant*33),w);
            CGContextSetStrokeColorWithColor(c,[accent colorWithAlphaComponent:featured?.26:.10].CGColor);
            CGContextSetLineWidth(c,(i==1?2.2:.6));CGContextMoveToPoint(c,x-80,h);CGContextAddLineToPoint(c,x+110,0);CGContextStrokePath(c);
        }
        // Bright top and bottom edge reflections.
        NSArray *edge=@[(id)[UIColor.whiteColor colorWithAlphaComponent:.18].CGColor,(id)[UIColor.whiteColor colorWithAlphaComponent:0].CGColor];
        CGFloat es[]={0,1};CGGradientRef eg=CGGradientCreateWithColors(space,(__bridge CFArrayRef)edge,es);
        CGContextSaveGState(c);CGContextClipToRect(c,CGRectMake(0,0,w,h*.13));
        CGContextDrawLinearGradient(c,eg,CGPointMake(0,0),CGPointMake(0,h*.13),0);CGContextRestoreGState(c);CGGradientRelease(eg);
        // Glass condensation, tiny highlights kept away from central text.
        for(int i=0;i<16;i++){
            CGFloat x=fmod(26+i*97+variant*17,w-24)+12, y=fmod(i*29+variant*11,h-18)+9, r=1.5+(i%4)*.7;
            CGContextSetFillColorWithColor(c,[UIColor.blackColor colorWithAlphaComponent:.37].CGColor);
            CGContextFillEllipseInRect(c,CGRectMake(x-r,y-r,r*2,r*2));
            CGContextSetStrokeColorWithColor(c,[UIColor.whiteColor colorWithAlphaComponent:.30].CGColor);CGContextSetLineWidth(c,.5);
            CGContextStrokeEllipseInRect(c,CGRectMake(x-r,y-r,r*2,r*2));
            CGContextSetFillColorWithColor(c,[UIColor.whiteColor colorWithAlphaComponent:.62].CGColor);CGContextFillEllipseInRect(c,CGRectMake(x-r*.5,y-r*.7,1.1,1.1));
        }
        if(variant>=5){
            for(int j=0;j<3;j++){
                CGFloat y0=h*(.65+j*.09);CGFloat x0=w*.05+j*w*.10;
                CGContextSetShadowWithColor(c,CGSizeZero,9,[accent colorWithAlphaComponent:1].CGColor);
                CGContextSetStrokeColorWithColor(c,accent.CGColor);CGContextSetLineWidth(c,3.6);
                CGContextMoveToPoint(c,x0,h);CGContextAddLineToPoint(c,w*.35,y0);
                CGContextAddLineToPoint(c,w*.48,y0-12);CGContextAddLineToPoint(c,w*.57,y0+9);CGContextAddLineToPoint(c,w*.91,h*.08);CGContextStrokePath(c);
                CGContextSetStrokeColorWithColor(c,[UIColor.whiteColor colorWithAlphaComponent:.86].CGColor);CGContextSetLineWidth(c,.9);
                CGContextMoveToPoint(c,x0,h);CGContextAddLineToPoint(c,w*.35,y0);CGContextAddLineToPoint(c,w*.48,y0-12);CGContextAddLineToPoint(c,w*.57,y0+9);CGContextAddLineToPoint(c,w*.91,h*.08);CGContextStrokePath(c);
            }
        }
        if(featured&&variant<5){
            CGContextSetShadowWithColor(c,CGSizeZero,6,[accent colorWithAlphaComponent:.9].CGColor);
            CGContextSetLineWidth(c,2.4);CGContextSetStrokeColorWithColor(c,rs_gold().CGColor);
            CGContextMoveToPoint(c,0,h*.62);CGContextAddLineToPoint(c,24,8);CGContextAddLineToPoint(c,w-24,8);CGContextAddLineToPoint(c,w,h*.62);CGContextStrokePath(c);
            CGContextSetStrokeColorWithColor(c,[accent colorWithAlphaComponent:.9].CGColor);CGContextSetLineWidth(c,2);
            CGContextMoveToPoint(c,0,h*.68);CGContextAddLineToPoint(c,30,h-7);CGContextAddLineToPoint(c,w-30,h-7);CGContextAddLineToPoint(c,w,h*.68);CGContextStrokePath(c);
        }
        CGContextSetShadowWithColor(c,CGSizeZero,0,NULL);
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
    view.layer.borderWidth = 1;
    view.layer.borderColor = [accent colorWithAlphaComponent:0.84].CGColor;
    view.clipsToBounds = YES;
    UIImageView *texture=[[UIImageView alloc] initWithImage:rs_crystal_surface(accent,NO,2)];
    texture.contentMode=UIViewContentModeScaleToFill;texture.frame=view.bounds;
    texture.autoresizingMask=UIViewAutoresizingFlexibleWidth|UIViewAutoresizingFlexibleHeight;
    texture.alpha=.82;texture.userInteractionEnabled=NO;[view insertSubview:texture atIndex:0];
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
    cfg.image=[symbolImage imageWithTintColor:featured?UIColor.whiteColor:accent renderingMode:UIImageRenderingModeAlwaysOriginal];
    cfg.imagePadding = featured?14:7;
    cfg.contentInsets = NSDirectionalEdgeInsetsMake(9, 13, 9, featured?36:13);
    cfg.baseForegroundColor = UIColor.whiteColor;
    cfg.titleTextAttributesTransformer = ^NSDictionary *(NSDictionary *incoming) {
        NSMutableDictionary *a = [incoming mutableCopy]; a[NSFontAttributeName] = [UIFont systemFontOfSize:featured?22:15 weight:UIFontWeightBold]; return a;
    };
    cfg.subtitleTextAttributesTransformer = ^NSDictionary *(NSDictionary *incoming) {
        NSMutableDictionary *a = [incoming mutableCopy]; a[NSFontAttributeName] = [UIFont systemFontOfSize:11 weight:UIFontWeightMedium]; a[NSForegroundColorAttributeName] = [UIColor.whiteColor colorWithAlphaComponent:0.76]; return a;
    };
    UIBackgroundConfiguration *background = [UIBackgroundConfiguration clearConfiguration];
    background.backgroundColor = [rs_hex(0x0A223A) colorWithAlphaComponent:0.94];
    background.image=rs_crystal_surface(accent,featured,featured?3:1);
    background.imageContentMode=UIViewContentModeScaleToFill;
    background.strokeColor = featured?rs_gold():[accent colorWithAlphaComponent:.78];
    background.strokeWidth = featured?1.8:1;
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
    UIButtonConfiguration *cfg = [UIButtonConfiguration plainButtonConfiguration];
    cfg.title = title;
    cfg.image = [UIImage systemImageNamed:symbol withConfiguration:[UIImageSymbolConfiguration configurationWithPointSize:20 weight:UIImageSymbolWeightSemibold]];
    cfg.imagePlacement = NSDirectionalRectEdgeTop;
    cfg.imagePadding = 4;
    cfg.baseForegroundColor = color;
    cfg.contentInsets = NSDirectionalEdgeInsetsMake(5,2,5,2);
    cfg.titleTextAttributesTransformer = ^NSDictionary *(NSDictionary *incoming) {
        NSMutableDictionary *a = [incoming mutableCopy]; a[NSFontAttributeName] = [UIFont systemFontOfSize:9 weight:UIFontWeightSemibold]; return a;
    };
    UIBackgroundConfiguration *bg = [UIBackgroundConfiguration clearConfiguration];
    bg.backgroundColor = rs_hex(0x081627);
    bg.image=rs_crystal_surface(color,NO,4); bg.imageContentMode=UIViewContentModeScaleToFill;
    bg.strokeColor = [color colorWithAlphaComponent:0.42];
    bg.strokeWidth = 0.7; bg.cornerRadius = 12; cfg.background = bg;
    UIButton *b = [UIButton buttonWithConfiguration:cfg primaryAction:[UIAction actionWithHandler:^(UIAction *__unused a) {
        NSURL *destination = [NSURL URLWithString:url]; if (destination) [UIApplication.sharedApplication openURL:destination options:@{} completionHandler:nil];
    }]];
    b.accessibilityLabel = title; return b;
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
    [super didMoveToWindow];[_display invalidate];_display=nil;
    if(self.window&&!UIAccessibilityIsReduceMotionEnabled()&&(rs_enabled(@"RSRoyalSnow",YES)||rs_enabled(@"RSRoyalRain",YES)||rs_enabled(@"RSRoyalLightning",YES))){
        _display=[CADisplayLink displayLinkWithTarget:self selector:@selector(rs_tick:)];
        _display.preferredFramesPerSecond=24;[_display addToRunLoop:NSRunLoop.mainRunLoop forMode:NSRunLoopCommonModes];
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
        for(int i=0;i<24;i++){
            CGFloat k=(CGFloat)i;
            CGFloat y=(CGFloat)fmod(k*131+t*(72+i%6*13),h+40)-20;
            CGFloat x=(CGFloat)fmod(k*79+11+y*.09,w+16)-8;
            CGFloat size=3+(i%5)*.8;
            CGContextSetFillColorWithColor(c,[rs_hex(0x80E9FF) colorWithAlphaComponent:.25].CGColor);
            CGContextBeginPath(c);CGContextMoveToPoint(c,x,y-size*2.4);
            CGContextAddQuadCurveToPoint(c,x-size*1.7,y+size*.4,x,y+size);
            CGContextAddQuadCurveToPoint(c,x+size*1.7,y+size*.4,x,y-size*2.4);CGContextFillPath(c);
            CGContextSetStrokeColorWithColor(c,[UIColor.whiteColor colorWithAlphaComponent:.52].CGColor);CGContextSetLineWidth(c,.8);
            CGContextMoveToPoint(c,x-size*.4,y-size*.1);CGContextAddQuadCurveToPoint(c,x-size*.7,y+size*.45,x,y+size*.60);CGContextStrokePath(c);
            CGContextSetStrokeColorWithColor(c,[accent colorWithAlphaComponent:.22].CGColor);CGContextSetLineWidth(c,.8);
            CGContextMoveToPoint(c,x-.9,y-size*5);CGContextAddLineToPoint(c,x,y-size*2.1);CGContextStrokePath(c);
        }
    }
    if(rs_enabled(@"RSRoyalSnow",YES)){
        for(int i=0;i<31;i++){
            CGFloat k=(CGFloat)i;
            CGFloat y=(CGFloat)fmod(k*97+t*(17+i%5*8),h+34)-17;
            CGFloat x=(CGFloat)fmod(k*137+15+12*sin(t*.65+i),w+22)-11;
            CGFloat r=2.7+(i%6)*.8;
            UIColor *tint=i%5==0?rs_gold():(i%4==0?rs_hex(0x83E9FF):UIColor.whiteColor);
            CGContextSetStrokeColorWithColor(c,[tint colorWithAlphaComponent:.48+(i%3)*.15].CGColor);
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
        CGFloat strength=(CGFloat)(.20+.30*(1+sin(t*.7))*.5);
        for(int side=0;side<2;side++){
            CGFloat x=side?w*.91:w*.094;
            CGFloat y=side?h*.32:h*.07;
            CGMutablePathRef path=CGPathCreateMutable();CGPathMoveToPoint(path,NULL,x,y);
            CGPathAddLineToPoint(path,NULL,x+w*(side?-.064:.064),y+h*.12);
            CGPathAddLineToPoint(path,NULL,x+w*(side?-.014:.014),y+h*.16);
            CGPathAddLineToPoint(path,NULL,x+w*(side?-.104:.104),y+h*.30);
            CGPathMoveToPoint(path,NULL,x+w*(side?-.064:.064),y+h*.12);
            CGPathAddLineToPoint(path,NULL,x,y+h*.21);CGPathAddLineToPoint(path,NULL,x+w*(side?-.035:.035),y+h*.255);
            CGContextSaveGState(c);CGContextSetShadowWithColor(c,CGSizeZero,8,[accent colorWithAlphaComponent:strength].CGColor);
            CGContextSetStrokeColorWithColor(c,[accent colorWithAlphaComponent:strength].CGColor);CGContextSetLineWidth(c,2.8);CGContextAddPath(c,path);CGContextStrokePath(c);
            CGContextSetStrokeColorWithColor(c,[rs_hex(0xDAF6FF) colorWithAlphaComponent:strength*.92].CGColor);CGContextSetLineWidth(c,.7);CGContextAddPath(c,path);CGContextStrokePath(c);
            CGContextRestoreGState(c);CGPathRelease(path);
        }
    }
}
@end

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
    UIView *hero=[UIView new]; hero.backgroundColor=UIColor.clearColor;
    UIImageView *image=[[RSRoyalHeroArt alloc] initWithImage:[UIImage imageNamed:@"RSRoyalHero.jpg"]];
    image.contentMode=UIViewContentModeScaleAspectFit;image.clipsToBounds=YES;image.translatesAutoresizingMaskIntoConstraints=NO;[hero addSubview:image];
    UILabel *title=rs_label(@"RANDY MOD RS",29,UIFontWeightHeavy);
    title.textAlignment=NSTextAlignmentCenter;title.textColor=rs_hex(0xF2F7FD);
    title.font=[UIFont fontWithName:@"Georgia-Bold" size:31]?:[UIFont systemFontOfSize:30 weight:UIFontWeightHeavy];title.layer.shadowColor=rs_gold().CGColor;title.layer.shadowRadius=4;title.layer.shadowOpacity=.8;title.layer.shadowOffset=CGSizeMake(0,1);
    NSString *name=[[device componentsSeparatedByString:@" ("] firstObject]?:UIDevice.currentDevice.model;
    NSString *shortDevice=[NSString stringWithFormat:@"%@  ·  iOS %@",name,UIDevice.currentDevice.systemVersion];
    UILabel *desc=rs_label(shortDevice,15,UIFontWeightSemibold);desc.textAlignment=NSTextAlignmentCenter;desc.textColor=rs_hex(0xD8F1FF);
    UIStackView *captions=rs_stack(@[title,desc],YES,5);captions.translatesAutoresizingMaskIntoConstraints=NO;[hero addSubview:captions];
    UIButton *newsButton=rs_card(@"Novedades",@"",@"bell",rs_gold(),NO,news);
    UIButton *gear=rs_card(@"",@"",@"gearshape.fill",accent,NO,settings);
    UIStackView *top=rs_stack(@[newsButton,gear],NO,6);top.translatesAutoresizingMaskIntoConstraints=NO;[hero addSubview:top];gear.accessibilityLabel=@"Ajustes";
    [NSLayoutConstraint activateConstraints:@[
        [image.topAnchor constraintEqualToAnchor:top.bottomAnchor constant:5],[image.bottomAnchor constraintEqualToAnchor:captions.topAnchor constant:-4],
        [image.leadingAnchor constraintEqualToAnchor:hero.leadingAnchor],[image.trailingAnchor constraintEqualToAnchor:hero.trailingAnchor],
        [captions.bottomAnchor constraintEqualToAnchor:hero.bottomAnchor constant:-5],[captions.leadingAnchor constraintEqualToAnchor:hero.leadingAnchor constant:4],[captions.trailingAnchor constraintEqualToAnchor:hero.trailingAnchor constant:-4],
        [top.trailingAnchor constraintEqualToAnchor:hero.trailingAnchor constant:-1],[top.topAnchor constraintEqualToAnchor:hero.topAnchor constant:5],
        [gear.widthAnchor constraintEqualToConstant:41],[top.heightAnchor constraintEqualToConstant:40],[image.heightAnchor constraintEqualToAnchor:image.widthAnchor multiplier:(760.0/900.0)]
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
    if(active){UIBackgroundConfiguration *bg=[UIBackgroundConfiguration clearConfiguration];bg.cornerRadius=25;bg.image=rs_crystal_surface(accent,YES,7);bg.imageContentMode=UIViewContentModeScaleToFill;bg.strokeColor=rs_gold();bg.strokeWidth=1;cfg.background=bg;}
    return [UIButton buttonWithConfiguration:cfg primaryAction:[UIAction actionWithHandler:^(UIAction *__unused a){if(action)action();}]];
}
