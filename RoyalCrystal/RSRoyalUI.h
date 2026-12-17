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
    view.layer.borderColor = [accent colorWithAlphaComponent:0.62].CGColor;
    view.clipsToBounds = YES;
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
    cfg.image = [UIImage systemImageNamed:symbol withConfiguration:[UIImageSymbolConfiguration configurationWithPointSize:featured?26:18 weight:UIImageSymbolWeightSemibold]];
    cfg.imagePadding = featured?14:7;
    cfg.contentInsets = NSDirectionalEdgeInsetsMake(10, 13, 10, 13);
    cfg.baseForegroundColor = UIColor.whiteColor;
    cfg.titleTextAttributesTransformer = ^NSDictionary *(NSDictionary *incoming) {
        NSMutableDictionary *a = [incoming mutableCopy]; a[NSFontAttributeName] = [UIFont systemFontOfSize:featured?22:15 weight:UIFontWeightBold]; return a;
    };
    cfg.subtitleTextAttributesTransformer = ^NSDictionary *(NSDictionary *incoming) {
        NSMutableDictionary *a = [incoming mutableCopy]; a[NSFontAttributeName] = [UIFont systemFontOfSize:11 weight:UIFontWeightMedium]; a[NSForegroundColorAttributeName] = [UIColor.whiteColor colorWithAlphaComponent:0.76]; return a;
    };
    UIBackgroundConfiguration *background = [UIBackgroundConfiguration clearConfiguration];
    background.backgroundColor = [rs_hex(0x0A223A) colorWithAlphaComponent:0.94];
    background.strokeColor = accent;
    background.strokeWidth = featured?2:1;
    background.cornerRadius = 19;
    cfg.background = background;
    UIButton *b = [UIButton buttonWithConfiguration:cfg primaryAction:[UIAction actionWithHandler:^(UIAction *__unused a) { if (action) action(); }]];
    b.contentHorizontalAlignment = UIControlContentHorizontalAlignmentLeading;
    b.accessibilityLabel = title;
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
    bg.backgroundColor = [color colorWithAlphaComponent:0.08];
    bg.strokeColor = [color colorWithAlphaComponent:0.42];
    bg.strokeWidth = 0.7; bg.cornerRadius = 12; cfg.background = bg;
    UIButton *b = [UIButton buttonWithConfiguration:cfg primaryAction:[UIAction actionWithHandler:^(UIAction *__unused a) {
        NSURL *destination = [NSURL URLWithString:url]; if (destination) [UIApplication.sharedApplication openURL:destination options:@{} completionHandler:nil];
    }]];
    b.accessibilityLabel = title; return b;
}
static UIImage *rs_particle(BOOL isRain) {
    CGSize s = isRain ? CGSizeMake(4,18) : CGSizeMake(15,15);
    UIGraphicsImageRenderer *renderer = [[UIGraphicsImageRenderer alloc] initWithSize:s];
    return [renderer imageWithActions:^(UIGraphicsImageRendererContext *ctx) {
        CGContextRef c = ctx.CGContext;
        CGContextSetStrokeColorWithColor(c, UIColor.whiteColor.CGColor);
        CGContextSetLineWidth(c, 1.25);
        CGContextSetLineCap(c,kCGLineCapRound);
        if (isRain) {
            CGContextMoveToPoint(c,2,1); CGContextAddLineToPoint(c,2,17); CGContextStrokePath(c);
        } else {
            for (int i=0;i<3;i++) {
                CGFloat a=i*M_PI/3;
                CGContextMoveToPoint(c,7.5-6*cos(a),7.5-6*sin(a)); CGContextAddLineToPoint(c,7.5+6*cos(a),7.5+6*sin(a));
            }
            CGContextStrokePath(c);
        }
    }];
}

/* Lightweight decorative layer. No input or filesystem functions are involved. */
@interface RSRoyalAtmosphere : UIView
@end
@implementation RSRoyalAtmosphere {
    CAEmitterLayer *_snow;
    CAEmitterLayer *_rain;
    CAShapeLayer *_bolt;
}
- (instancetype)initWithFrame:(CGRect)frame {
    if ((self=[super initWithFrame:frame])) {
        self.userInteractionEnabled=NO; self.accessibilityElementsHidden=YES; self.clipsToBounds=YES;
        if (UIAccessibilityIsReduceMotionEnabled()) return self;
        for (NSNumber *r in @[@NO,@YES]) {
            BOOL rain=r.boolValue;
            if (!rs_enabled(rain?@"RSRoyalRain":@"RSRoyalSnow",YES)) continue;
            CAEmitterLayer *layer=[CAEmitterLayer layer]; layer.emitterShape=kCAEmitterLayerLine;
            CAEmitterCell *cell=[CAEmitterCell emitterCell];
            cell.contents=(__bridge id)rs_particle(rain).CGImage;
            cell.birthRate=rain?9:6; cell.lifetime=12; cell.velocity=rain?75:25; cell.velocityRange=12;
            cell.emissionLongitude=M_PI_2; cell.emissionRange=0.09; cell.alphaSpeed=-0.025;
            cell.color=[(rain?rs_hex(0x6EDCFF):UIColor.whiteColor) colorWithAlphaComponent:rain?0.48:0.70].CGColor;
            cell.scale=rain?0.55:0.53; cell.scaleRange=0.24; cell.spinRange=rain?0:0.45;
            layer.emitterCells=@[cell]; [self.layer addSublayer:layer]; if(rain)_rain=layer; else _snow=layer;
        }
        if (rs_enabled(@"RSRoyalLightning",NO)) {
            _bolt=[CAShapeLayer layer]; _bolt.strokeColor=rs_hex(0x3A9FFF).CGColor; _bolt.fillColor=UIColor.clearColor.CGColor; _bolt.lineWidth=1.8; _bolt.opacity=0.22;
            CABasicAnimation *pulse=[CABasicAnimation animationWithKeyPath:@"opacity"]; pulse.fromValue=@0.12; pulse.toValue=@0.45; pulse.duration=3; pulse.autoreverses=YES; pulse.repeatCount=HUGE_VALF;
            [_bolt addAnimation:pulse forKey:@"rsPulse"]; [self.layer addSublayer:_bolt];
        }
    }
    return self;
}
- (void)layoutSubviews {
    [super layoutSubviews];
    for(CAEmitterLayer *e in @[_snow?:[CAEmitterLayer layer],_rain?:[CAEmitterLayer layer]]) {
        e.frame=self.bounds; e.emitterPosition=CGPointMake(CGRectGetMidX(self.bounds),-5); e.emitterSize=CGSizeMake(self.bounds.size.width,1);
    }
    if (_bolt) {
        _bolt.frame=self.bounds;
        UIBezierPath *path=[UIBezierPath bezierPath]; CGFloat w=self.bounds.size.width,h=self.bounds.size.height;
        [path moveToPoint:CGPointMake(w*0.77,0)]; [path addLineToPoint:CGPointMake(w*0.55,h*0.28)]; [path addLineToPoint:CGPointMake(w*0.73,h*0.30)]; [path addLineToPoint:CGPointMake(w*0.45,h*0.62)]; _bolt.path=path.CGPath;
    }
}
@end

static UIView *rs_hero(NSString *device, UIColor *accent, void (^settings)(void), void (^news)(void)) {
    UIView *hero=[UIView new]; rs_glass(hero,accent,24);
    UIImage *art=[UIImage imageNamed:@"RSRoyalHero.jpg"];
    UIImageView *image=[[UIImageView alloc] initWithImage:art]; image.contentMode=UIViewContentModeScaleAspectFill; image.clipsToBounds=YES;
    image.translatesAutoresizingMaskIntoConstraints=NO; [hero addSubview:image];
    UIView *shade=[UIView new]; shade.backgroundColor=[UIColor.blackColor colorWithAlphaComponent:0.16]; shade.translatesAutoresizingMaskIntoConstraints=NO; [hero addSubview:shade];
    RSRoyalAtmosphere *fx=[RSRoyalAtmosphere new]; fx.translatesAutoresizingMaskIntoConstraints=NO; [hero addSubview:fx];
    [NSLayoutConstraint activateConstraints:@[
        [image.topAnchor constraintEqualToAnchor:hero.topAnchor],[image.bottomAnchor constraintEqualToAnchor:hero.bottomAnchor],
        [image.leadingAnchor constraintEqualToAnchor:hero.leadingAnchor],[image.trailingAnchor constraintEqualToAnchor:hero.trailingAnchor],
        [shade.topAnchor constraintEqualToAnchor:hero.topAnchor],[shade.bottomAnchor constraintEqualToAnchor:hero.bottomAnchor],
        [shade.leadingAnchor constraintEqualToAnchor:hero.leadingAnchor],[shade.trailingAnchor constraintEqualToAnchor:hero.trailingAnchor],
        [fx.topAnchor constraintEqualToAnchor:hero.topAnchor],[fx.bottomAnchor constraintEqualToAnchor:hero.bottomAnchor],
        [fx.leadingAnchor constraintEqualToAnchor:hero.leadingAnchor],[fx.trailingAnchor constraintEqualToAnchor:hero.trailingAnchor],
    ]];
    UILabel *title=rs_label(@"RANDY MOD RS",29,UIFontWeightHeavy); title.textAlignment=NSTextAlignmentCenter; title.textColor=UIColor.whiteColor;
    UILabel *desc=rs_label(device,12,UIFontWeightMedium); desc.textAlignment=NSTextAlignmentCenter;
    UIStackView *captions=rs_stack(@[title,desc],YES,4); captions.translatesAutoresizingMaskIntoConstraints=NO;
    UIView *strip=[UIView new]; strip.backgroundColor=[UIColor.blackColor colorWithAlphaComponent:0.72]; strip.translatesAutoresizingMaskIntoConstraints=NO; [hero addSubview:strip]; [strip addSubview:captions];
    UIButton *newsButton=rs_card(@"Novedades",@"",@"bell",rs_gold(),NO,news);
    UIButton *gear=rs_card(@"",@"",@"gearshape.fill",accent,NO,settings);
    UIStackView *top=rs_stack(@[newsButton,gear],NO,7); top.translatesAutoresizingMaskIntoConstraints=NO;[hero addSubview:top]; gear.accessibilityLabel=@"Ajustes";
    [NSLayoutConstraint activateConstraints:@[
        [strip.leadingAnchor constraintEqualToAnchor:hero.leadingAnchor],[strip.trailingAnchor constraintEqualToAnchor:hero.trailingAnchor],[strip.bottomAnchor constraintEqualToAnchor:hero.bottomAnchor],
        [captions.topAnchor constraintEqualToAnchor:strip.topAnchor constant:10],[captions.bottomAnchor constraintEqualToAnchor:strip.bottomAnchor constant:-10],
        [captions.leadingAnchor constraintEqualToAnchor:strip.leadingAnchor constant:10],[captions.trailingAnchor constraintEqualToAnchor:strip.trailingAnchor constant:-10],
        [top.trailingAnchor constraintEqualToAnchor:hero.trailingAnchor constant:-10],[top.topAnchor constraintEqualToAnchor:hero.topAnchor constant:10],
        [gear.widthAnchor constraintEqualToConstant:42],[top.heightAnchor constraintEqualToConstant:44]
    ]]; return hero;
}
