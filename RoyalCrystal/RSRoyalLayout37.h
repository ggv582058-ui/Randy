#pragma once
#import <UIKit/UIKit.h>
#import <QuartzCore/QuartzCore.h>
#include <math.h>
#define RS37_FN static __attribute__((unused))
RS37_FN UIColor *rs37_rgb(unsigned int n){return [UIColor colorWithRed:((n>>16)&255)/255.0 green:((n>>8)&255)/255.0 blue:(n&255)/255.0 alpha:1];}
RS37_FN UILabel *rs37_text(NSString *s,CGFloat size,UIColor *color){UILabel *l=[UILabel new];l.text=s;l.font=[UIFont systemFontOfSize:size weight:UIFontWeightSemibold];l.textColor=color;l.numberOfLines=0;return l;}
RS37_FN UIStackView *rs37_stack(NSArray<UIView *> *v,BOOL vertical,CGFloat space){UIStackView *s=[[UIStackView alloc]initWithArrangedSubviews:v];s.axis=vertical?UILayoutConstraintAxisVertical:UILayoutConstraintAxisHorizontal;s.spacing=space;return s;}
RS37_FN UIImageView *rs37_icon(NSString *name,CGFloat size,UIColor *color){UIImageView *v=[[UIImageView alloc]initWithImage:[UIImage systemImageNamed:name withConfiguration:[UIImageSymbolConfiguration configurationWithPointSize:size weight:UIImageSymbolWeightSemibold]]];v.tintColor=color;v.contentMode=UIViewContentModeScaleAspectFit;[v.widthAnchor constraintEqualToConstant:size+4].active=YES;[v.heightAnchor constraintEqualToConstant:size+4].active=YES;return v;}

// One quiet background for the complete viewport. Artwork is confined to the
// banner, so status bars, safe areas and scrolling content share the same navy.
@interface RSRoyalBackdrop37 : UIView
@end
@implementation RSRoyalBackdrop37
- (instancetype)initWithFrame:(CGRect)frame{if((self=[super initWithFrame:frame])){self.userInteractionEnabled=NO;self.opaque=YES;self.contentMode=UIViewContentModeRedraw;}return self;}
- (void)drawRect:(CGRect)rect{
    [rs37_rgb(0x020D1B)setFill];UIRectFill(rect);
    CGContextRef c=UIGraphicsGetCurrentContext();CGFloat w=self.bounds.size.width,h=self.bounds.size.height;
    CGColorSpaceRef cs=CGColorSpaceCreateDeviceRGB();
    NSArray *colors=@[(id)[rs37_rgb(0x0878A9)colorWithAlphaComponent:.23].CGColor,(id)UIColor.clearColor.CGColor];CGFloat stops[]={0,1};CGGradientRef g=CGGradientCreateWithColors(cs,(__bridge CFArrayRef)colors,stops);
    CGContextDrawRadialGradient(c,g,CGPointMake(w*.96,h*.48),0,CGPointMake(w*.96,h*.48),w*.86,0);CGGradientRelease(g);CGColorSpaceRelease(cs);
    CGContextSetLineWidth(c,.55);CGContextSetStrokeColorWithColor(c,[rs37_rgb(0x38BFEF)colorWithAlphaComponent:.13].CGColor);
    for(int side=0;side<2;side++){CGFloat x=side?w-8:8;CGContextMoveToPoint(c,x,170);CGContextAddLineToPoint(c,x,h-90);CGContextStrokePath(c);}
}
@end

@interface RSRoyalPanel37 : UIView
@property(nonatomic,strong) UIColor *edgeTone;
@end
@implementation RSRoyalPanel37
- (instancetype)initWithFrame:(CGRect)frame{if((self=[super initWithFrame:frame])){self.backgroundColor=UIColor.clearColor;self.opaque=NO;self.contentMode=UIViewContentModeRedraw;self.edgeTone=rs37_rgb(0x49D7FF);}return self;}
- (void)drawRect:(CGRect)rect{
    (void)rect;CGFloat w=self.bounds.size.width,h=self.bounds.size.height;if(w<12||h<12)return;
    CGContextRef c=UIGraphicsGetCurrentContext();UIBezierPath *p=[UIBezierPath bezierPath];CGFloat cut=MIN(18,h*.22);
    [p moveToPoint:CGPointMake(cut,2)];[p addLineToPoint:CGPointMake(w-cut,2)];[p addLineToPoint:CGPointMake(w-2,cut)];[p addLineToPoint:CGPointMake(w-2,h-cut)];[p addLineToPoint:CGPointMake(w-cut,h-2)];[p addLineToPoint:CGPointMake(cut,h-2)];[p addLineToPoint:CGPointMake(2,h-cut)];[p addLineToPoint:CGPointMake(2,cut)];[p closePath];
    CGContextSaveGState(c);[p addClip];CGColorSpaceRef cs=CGColorSpaceCreateDeviceRGB();NSArray *colors=@[(id)rs37_rgb(0x123A53).CGColor,(id)rs37_rgb(0x031527).CGColor,(id)rs37_rgb(0x061C30).CGColor];CGFloat stops[]={0,.28,1};CGGradientRef g=CGGradientCreateWithColors(cs,(__bridge CFArrayRef)colors,stops);CGContextDrawLinearGradient(c,g,CGPointZero,CGPointMake(w,h),0);CGGradientRelease(g);CGColorSpaceRelease(cs);
    CGContextSetFillColorWithColor(c,[UIColor.whiteColor colorWithAlphaComponent:.035].CGColor);CGContextMoveToPoint(c,0,0);CGContextAddLineToPoint(c,w*.70,0);CGContextAddLineToPoint(c,w*.30,h*.42);CGContextAddLineToPoint(c,0,h*.32);CGContextClosePath(c);CGContextFillPath(c);CGContextRestoreGState(c);
    CGContextSetShadowWithColor(c,CGSizeZero,4,[self.edgeTone colorWithAlphaComponent:.6].CGColor);[self.edgeTone setStroke];p.lineWidth=1.4;[p stroke];CGContextSetShadowWithColor(c,CGSizeZero,0,NULL);
    CGContextSetStrokeColorWithColor(c,rs37_rgb(0xF6CB73).CGColor);CGContextSetLineWidth(c,2);
    for(int i=0;i<4;i++){CGContextSaveGState(c);CGContextTranslateCTM(c,(i&1)?w:0,(i&2)?h:0);CGContextScaleCTM(c,(i&1)?-1:1,(i&2)?-1:1);CGContextMoveToPoint(c,5,MIN(h*.40,37));CGContextAddLineToPoint(c,5,cut+1);CGContextAddLineToPoint(c,cut+1,5);CGContextAddLineToPoint(c,MIN(w*.22,65),5);CGContextStrokePath(c);CGContextRestoreGState(c);}
}
@end
RS37_FN UIView *rs37_panel(NSArray<UIView *> *views,UIColor *tone){RSRoyalPanel37 *p=[RSRoyalPanel37 new];p.edgeTone=tone?:rs37_rgb(0x49D7FF);UIStackView *s=rs37_stack(views,YES,10);s.translatesAutoresizingMaskIntoConstraints=NO;[p addSubview:s];[NSLayoutConstraint activateConstraints:@[[s.topAnchor constraintEqualToAnchor:p.topAnchor constant:15],[s.bottomAnchor constraintEqualToAnchor:p.bottomAnchor constant:-15],[s.leadingAnchor constraintEqualToAnchor:p.leadingAnchor constant:15],[s.trailingAnchor constraintEqualToAnchor:p.trailingAnchor constant:-15]]];return p;}
RS37_FN UIView *rs37_badge(NSString *text,NSString *symbol,UIColor *tone){UIStackView *s=rs37_stack(@[rs37_icon(symbol,14,tone),rs37_text(text,12,tone)],NO,6);s.alignment=UIStackViewAlignmentCenter;s.layoutMarginsRelativeArrangement=YES;s.layoutMargins=UIEdgeInsetsMake(6,10,6,10);s.backgroundColor=[tone colorWithAlphaComponent:.12];s.layer.cornerRadius=10;s.layer.borderWidth=.8;s.layer.borderColor=[tone colorWithAlphaComponent:.6].CGColor;return s;}
RS37_FN UIView *rs37_section(NSString *title,NSString *symbol){UILabel *l=rs37_text(title,13,rs37_rgb(0xFFE0A0));l.font=[UIFont systemFontOfSize:13 weight:UIFontWeightBold];UIView *line=[UIView new];line.backgroundColor=[rs37_rgb(0x63DDFF)colorWithAlphaComponent:.4];[line.heightAnchor constraintEqualToConstant:1].active=YES;UIStackView *s=rs37_stack(@[rs37_icon(symbol,17,rs37_rgb(0xFFD270)),l,line],NO,8);s.alignment=UIStackViewAlignmentCenter;[l setContentCompressionResistancePriority:UILayoutPriorityRequired forAxis:UILayoutConstraintAxisHorizontal];return s;}
RS37_FN UIView *rs37_row(NSString *label,NSString *value,NSString *symbol){UILabel *a=rs37_text(label,11,rs37_rgb(0x83B5CD)),*b=rs37_text(value,12,rs37_rgb(0xE6F7FF));b.textAlignment=NSTextAlignmentRight;UIStackView *s=rs37_stack(@[rs37_icon(symbol,15,rs37_rgb(0x77DEFF)),a,b],NO,8);s.alignment=UIStackViewAlignmentCenter;[a.widthAnchor constraintEqualToConstant:79].active=YES;[s.heightAnchor constraintGreaterThanOrEqualToConstant:28].active=YES;return s;}

// The square brand artwork is a small element in a 156-point banner, not an
// entire screen. Its complete composition stays visible beside live UI text.
RS37_FN UIView *rs37_banner(NSString *title,NSString *subtitle){
    UIView *banner=[UIView new];banner.clipsToBounds=YES;[banner.heightAnchor constraintEqualToConstant:156].active=YES;
    UIImageView *dragon=[[UIImageView alloc]initWithImage:[UIImage imageNamed:@"RSRoyalHero.jpg"]];dragon.contentMode=UIViewContentModeScaleAspectFit;dragon.translatesAutoresizingMaskIntoConstraints=NO;[banner addSubview:dragon];
    UILabel *brand=rs37_text(@"ROYAL CRYSTAL",10,rs37_rgb(0x87DCF6));brand.font=[UIFont systemFontOfSize:10 weight:UIFontWeightHeavy];
    UILabel *name=rs37_text(title,26,rs37_rgb(0xFFE0A0));name.font=[UIFont fontWithName:@"Georgia-Bold" size:26]?:name.font;name.adjustsFontSizeToFitWidth=YES;name.minimumScaleFactor=.7;name.numberOfLines=2;
    UILabel *desc=rs37_text(subtitle,11,rs37_rgb(0xBDD7E7));UIStackView *copy=rs37_stack(@[brand,name,desc],YES,7);copy.translatesAutoresizingMaskIntoConstraints=NO;[banner addSubview:copy];
    [NSLayoutConstraint activateConstraints:@[[dragon.trailingAnchor constraintEqualToAnchor:banner.trailingAnchor constant:6],[dragon.centerYAnchor constraintEqualToAnchor:banner.centerYAnchor constant:-2],[dragon.widthAnchor constraintEqualToConstant:166],[dragon.heightAnchor constraintEqualToConstant:166],[copy.leadingAnchor constraintEqualToAnchor:banner.leadingAnchor constant:9],[copy.trailingAnchor constraintEqualToAnchor:dragon.leadingAnchor constant:14],[copy.centerYAnchor constraintEqualToAnchor:banner.centerYAnchor]]];
    UIView *line=[UIView new];line.backgroundColor=rs37_rgb(0xFFD270);line.translatesAutoresizingMaskIntoConstraints=NO;[banner addSubview:line];[NSLayoutConstraint activateConstraints:@[[line.leadingAnchor constraintEqualToAnchor:banner.leadingAnchor constant:8],[line.trailingAnchor constraintEqualToAnchor:banner.trailingAnchor constant:-8],[line.bottomAnchor constraintEqualToAnchor:banner.bottomAnchor],[line.heightAnchor constraintEqualToConstant:1]]];return banner;
}

RS37_FN UIView *rs37_device_panel(NSString *model,NSString *os,NSString *identifier,NSString *app){
    UIView *phone=rs37_icon(@"iphone.gen3",58,rs37_rgb(0x61D7FF));
    UIStackView *details=rs37_stack(@[rs37_row(@"Modelo",model,@"iphone"),rs37_row(@"iOS",os,@"gearshape"),rs37_row(@"ID instalación",identifier,@"lock.shield"),rs37_row(@"IPE / App",app,@"shippingbox")],YES,4);
    UIStackView *row=rs37_stack(@[phone,details],NO,10);row.alignment=UIStackViewAlignmentCenter;return rs37_panel(@[row],rs37_rgb(0x51D9FF));
}

RS37_FN UIView *rs37_license_panel(UILabel *days,UILabel *status,UILabel *expiry,UILabel *renewal,NSString *heading){
    UIStackView *number=rs37_stack(@[days,status],YES,5);UIStackView *row=rs37_stack(@[number,rs37_icon(@"checkmark.shield.fill",57,rs37_rgb(0xFFD270))],NO,12);row.alignment=UIStackViewAlignmentCenter;
    return rs37_panel(@[rs37_section(heading,@"checkmark.shield"),row,expiry,renewal],rs37_rgb(0x55CFFF));
}

@interface RSRoyalToast37 : RSRoyalPanel37
@end
@implementation RSRoyalToast37
@end
// Acknowledges a confirmed model change only. It never infers success from a
// provisional switch position, a password prompt or a failed operation.
RS37_FN void rs37_show_activation(UIView *host,BOOL active,NSString *name){
    if(!host)return;[[host viewWithTag:0x52535437]removeFromSuperview];
    UIColor *tone=active?rs37_rgb(0x53F1B2):rs37_rgb(0x8BDFFF);
    UILabel *title=rs37_text(active?@"RS MOD ACTIVADO":@"RS MOD DESACTIVADO",15,tone);title.font=[UIFont systemFontOfSize:15 weight:UIFontWeightHeavy];title.numberOfLines=1;title.adjustsFontSizeToFitWidth=YES;
    UILabel *detail=rs37_text(name.length?name:@"Estado actualizado",11,rs37_rgb(0xDFEFF9));detail.numberOfLines=1;detail.lineBreakMode=NSLineBreakByTruncatingMiddle;
    UIStackView *row=rs37_stack(@[rs37_icon(active?@"checkmark.seal.fill":@"power",26,tone),rs37_stack(@[title,detail],YES,4)],NO,10);row.alignment=UIStackViewAlignmentCenter;
    UIView *toast=rs37_panel(@[row],tone);toast.tag=0x52535437;toast.userInteractionEnabled=NO;toast.accessibilityElementsHidden=YES;toast.translatesAutoresizingMaskIntoConstraints=NO;toast.layer.zPosition=1200;[host addSubview:toast];
    [NSLayoutConstraint activateConstraints:@[[toast.topAnchor constraintEqualToAnchor:host.safeAreaLayoutGuide.topAnchor constant:6],[toast.centerXAnchor constraintEqualToAnchor:host.centerXAnchor],[toast.widthAnchor constraintEqualToAnchor:host.widthAnchor multiplier:.88]]];
    toast.alpha=0;toast.transform=CGAffineTransformMakeTranslation(0,-14);
    [UIView animateWithDuration:UIAccessibilityIsReduceMotionEnabled()?0:.22 animations:^{toast.alpha=1;toast.transform=CGAffineTransformIdentity;}];
    UIAccessibilityPostNotification(UIAccessibilityAnnouncementNotification,title.text);
    dispatch_after(dispatch_time(DISPATCH_TIME_NOW,(int64_t)(3.2*NSEC_PER_SEC)),dispatch_get_main_queue(),^{[UIView animateWithDuration:.2 animations:^{toast.alpha=0;} completion:^(BOOL done){(void)done;[toast removeFromSuperview];}];});
}
