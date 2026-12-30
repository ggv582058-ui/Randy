#pragma once
#import <UIKit/UIKit.h>
#import "RSRoyalLocale40.h"
#import <QuartzCore/QuartzCore.h>
#include <math.h>
#define RS37_FN static __attribute__((unused))
RS37_FN UIColor *rs37_rgb(unsigned int n){return [UIColor colorWithRed:((n>>16)&255)/255.0 green:((n>>8)&255)/255.0 blue:(n&255)/255.0 alpha:1];}
// Shared accent state is initialized by the app UI and can also be exercised
// by the isolated UIKit renderer without importing license or patch engines.
static UIColor *rs38_selectedAccent;
RS37_FN UIColor *rs38_accent(void){return rs38_selectedAccent?:rs37_rgb(0x168DFF);}
RS37_FN UIColor *rs38_mix(UIColor *a,UIColor *b,CGFloat t){CGFloat ar=0,ag=0,ab=0,aa=0,br=0,bg=0,bb=0,ba=0;[a getRed:&ar green:&ag blue:&ab alpha:&aa];[b getRed:&br green:&bg blue:&bb alpha:&ba];return [UIColor colorWithRed:ar+(br-ar)*t green:ag+(bg-ag)*t blue:ab+(bb-ab)*t alpha:1];}
RS37_FN UIColor *rs38_metal(UIColor *accent){return rs38_mix(rs37_rgb(0xFFD270),accent,.12);}
// A coordinated second color: warm champagne against cool tones, ice against ruby/amber.
RS37_FN UIColor *rs44_pair(UIColor *primary){CGFloat r=0,g=0,b=0,a=0;[primary getRed:&r green:&g blue:&b alpha:&a];return r>g*1.18&&r>b*1.05?rs37_rgb(0x75DFFF):rs37_rgb(0xF5CB7A);}
RS37_FN void rs38_apply_accent(UIColor *color){if(!color||[rs38_selectedAccent isEqual:color])return;rs38_selectedAccent=color;[NSNotificationCenter.defaultCenter postNotificationName:@"RS38AccentChanged" object:nil];}
RS37_FN UILabel *rs37_text(NSString *s,CGFloat size,UIColor *color){UILabel *l=[UILabel new];l.text=rs40_shared(s);l.font=[UIFont systemFontOfSize:size weight:UIFontWeightSemibold];l.textColor=color;l.numberOfLines=0;return l;}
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
@property(nonatomic) BOOL followsAccent;
@property(nonatomic) BOOL exclusiveGold;
@end
@implementation RSRoyalPanel37
- (instancetype)initWithFrame:(CGRect)frame{if((self=[super initWithFrame:frame])){self.backgroundColor=UIColor.clearColor;self.opaque=NO;self.contentMode=UIViewContentModeRedraw;self.edgeTone=rs37_rgb(0x49D7FF);self.followsAccent=YES;[NSNotificationCenter.defaultCenter addObserver:self selector:@selector(rs_accent38:) name:@"RS38AccentChanged" object:nil];}return self;}
- (void)dealloc{[NSNotificationCenter.defaultCenter removeObserver:self];}
- (void)rs_accent38:(NSNotification *)note{(void)note;[self setNeedsDisplay];}
- (void)drawRect:(CGRect)rect{
    UIColor *rim=self.followsAccent?rs38_accent():self.edgeTone;UIColor *pair=self.exclusiveGold?rs37_rgb(0x8FDFFF):rs44_pair(rim);
    (void)rect;CGFloat w=self.bounds.size.width,h=self.bounds.size.height;if(w<12||h<12)return;
    CGContextRef c=UIGraphicsGetCurrentContext();UIBezierPath *p=[UIBezierPath bezierPath];CGFloat cut=MIN(18,h*.22);
    [p moveToPoint:CGPointMake(cut,2)];[p addLineToPoint:CGPointMake(w-cut,2)];[p addLineToPoint:CGPointMake(w-2,cut)];[p addLineToPoint:CGPointMake(w-2,h-cut)];[p addLineToPoint:CGPointMake(w-cut,h-2)];[p addLineToPoint:CGPointMake(cut,h-2)];[p addLineToPoint:CGPointMake(2,h-cut)];[p addLineToPoint:CGPointMake(2,cut)];[p closePath];
    CGContextSaveGState(c);[p addClip];CGColorSpaceRef cs=CGColorSpaceCreateDeviceRGB();NSArray *colors=self.exclusiveGold?@[(id)rs37_rgb(0x504023).CGColor,(id)rs37_rgb(0x101E2C).CGColor,(id)rs37_rgb(0x282216).CGColor]:@[(id)rs38_mix(rs37_rgb(0x102D45),rim,.16).CGColor,(id)rs37_rgb(0x031527).CGColor,(id)rs38_mix(rs37_rgb(0x061C30),pair,.10).CGColor];CGFloat stops[]={0,.28,1};CGGradientRef g=CGGradientCreateWithColors(cs,(__bridge CFArrayRef)colors,stops);CGContextDrawLinearGradient(c,g,CGPointZero,CGPointMake(w,h),0);CGGradientRelease(g);CGColorSpaceRelease(cs);
    CGContextSetFillColorWithColor(c,[UIColor.whiteColor colorWithAlphaComponent:.035].CGColor);CGContextMoveToPoint(c,0,0);CGContextAddLineToPoint(c,w*.70,0);CGContextAddLineToPoint(c,w*.30,h*.42);CGContextAddLineToPoint(c,0,h*.32);CGContextClosePath(c);CGContextFillPath(c);CGContextRestoreGState(c);
    CGContextSetShadowWithColor(c,CGSizeZero,4,[rim colorWithAlphaComponent:.6].CGColor);[rim setStroke];p.lineWidth=2.2;[p stroke];CGContextSetShadowWithColor(c,CGSizeZero,0,NULL);
    // Separate gold outer rail and the selected companion color, with no extra views.
    UIBezierPath *inner=[p copy];
    CGContextSaveGState(c);CGContextTranslateCTM(c,4,4);CGContextScaleCTM(c,(w-8)/w,(h-8)/h);[pair setStroke];inner.lineWidth=.75;[inner stroke];CGContextRestoreGState(c);
    [rs37_rgb(0xF3C66F) setStroke];p.lineWidth=.65;[p stroke];
    CGContextSetStrokeColorWithColor(c,rs38_metal(rim).CGColor);CGContextSetLineWidth(c,3.4);
    for(int i=0;i<4;i++){CGContextSaveGState(c);CGContextTranslateCTM(c,(i&1)?w:0,(i&2)?h:0);CGContextScaleCTM(c,(i&1)?-1:1,(i&2)?-1:1);CGContextMoveToPoint(c,5,MIN(h*.40,37));CGContextAddLineToPoint(c,5,cut+1);CGContextAddLineToPoint(c,cut+1,5);CGContextAddLineToPoint(c,MIN(w*.22,65),5);CGContextStrokePath(c);CGContextRestoreGState(c);}
    CGContextSetStrokeColorWithColor(c,[rs37_rgb(0xFFE6A8)colorWithAlphaComponent:.9].CGColor);CGContextSetLineWidth(c,.65);
    CGContextMoveToPoint(c,cut+4,6);CGContextAddLineToPoint(c,MIN(w*.23,62),6);CGContextMoveToPoint(c,w-cut-4,h-6);CGContextAddLineToPoint(c,w-MIN(w*.23,62),h-6);CGContextStrokePath(c);
    CGContextSetFillColorWithColor(c,[rim colorWithAlphaComponent:.38].CGColor);CGContextMoveToPoint(c,w-17,h-5);CGContextAddLineToPoint(c,w-9,h-22);CGContextAddLineToPoint(c,w-6,h-9);CGContextClosePath(c);CGContextFillPath(c);

}
@end
RS37_FN UIView *rs37_panel(NSArray<UIView *> *views,UIColor *tone){RSRoyalPanel37 *p=[RSRoyalPanel37 new];p.edgeTone=tone?:rs37_rgb(0x49D7FF);UIStackView *s=rs37_stack(views,YES,10);s.translatesAutoresizingMaskIntoConstraints=NO;[p addSubview:s];[NSLayoutConstraint activateConstraints:@[[s.topAnchor constraintEqualToAnchor:p.topAnchor constant:15],[s.bottomAnchor constraintEqualToAnchor:p.bottomAnchor constant:-15],[s.leadingAnchor constraintEqualToAnchor:p.leadingAnchor constant:15],[s.trailingAnchor constraintEqualToAnchor:p.trailingAnchor constant:-15]]];return p;}
RS37_FN UIView *rs37_badge(NSString *text,NSString *symbol,UIColor *tone){UIStackView *s=rs37_stack(@[rs37_icon(symbol,14,tone),rs37_text(text,12,tone)],NO,6);s.alignment=UIStackViewAlignmentCenter;s.layoutMarginsRelativeArrangement=YES;s.layoutMargins=UIEdgeInsetsMake(6,10,6,10);s.backgroundColor=[tone colorWithAlphaComponent:.12];s.layer.cornerRadius=10;s.layer.borderWidth=.8;s.layer.borderColor=[tone colorWithAlphaComponent:.6].CGColor;return s;}
RS37_FN UIView *rs37_section(NSString *title,NSString *symbol){UILabel *l=rs37_text(title,13,rs37_rgb(0xFFE0A0));l.font=[UIFont systemFontOfSize:13 weight:UIFontWeightBold];UIView *line=[UIView new];line.backgroundColor=[rs37_rgb(0x63DDFF)colorWithAlphaComponent:.4];[line.heightAnchor constraintEqualToConstant:1].active=YES;UIStackView *s=rs37_stack(@[rs37_icon(symbol,17,rs37_rgb(0xFFD270)),l,line],NO,8);s.alignment=UIStackViewAlignmentCenter;[l setContentCompressionResistancePriority:UILayoutPriorityRequired forAxis:UILayoutConstraintAxisHorizontal];return s;}
RS37_FN UIView *rs37_row(NSString *label,NSString *value,NSString *symbol){UILabel *a=rs37_text(label,11,rs37_rgb(0x83B5CD)),*b=rs37_text(value,12,rs37_rgb(0xE6F7FF));b.textAlignment=NSTextAlignmentRight;UIStackView *s=rs37_stack(@[rs37_icon(symbol,15,rs37_rgb(0x77DEFF)),a,b],NO,8);s.alignment=UIStackViewAlignmentCenter;[a.widthAnchor constraintEqualToConstant:79].active=YES;[s.heightAnchor constraintGreaterThanOrEqualToConstant:28].active=YES;return s;}

// Full original dragon composition, centered and large enough to keep the
// crown, face and RS mark legible. Live captions sit below the artwork.
RS37_FN UIView *rs37_banner(NSString *title,NSString *subtitle){
    UIImageView *dragon=[[UIImageView alloc]initWithImage:[UIImage imageNamed:@"RSRoyalHero.jpg"]];dragon.contentMode=UIViewContentModeScaleAspectFit;dragon.layer.cornerRadius=15;dragon.clipsToBounds=YES;dragon.layer.borderWidth=1.4;dragon.layer.borderColor=[rs38_metal(rs38_accent())colorWithAlphaComponent:.7].CGColor;
    CGFloat ratio=dragon.image.size.width>0?dragon.image.size.height/dragon.image.size.width:1;
    [dragon.heightAnchor constraintEqualToAnchor:dragon.widthAnchor multiplier:ratio].active=YES;
    UILabel *brand=rs37_text(@"ROYAL CRYSTAL  •  RS",10,rs37_rgb(0x93E6FF));brand.textAlignment=NSTextAlignmentCenter;brand.attributedText=[[NSAttributedString alloc]initWithString:brand.text attributes:@{NSKernAttributeName:@1.6}];
    UILabel *name=rs37_text(title,25,rs37_rgb(0xFFE0A0));name.font=[UIFont fontWithName:@"Georgia-Bold" size:25]?:name.font;name.textAlignment=NSTextAlignmentCenter;name.adjustsFontSizeToFitWidth=YES;name.minimumScaleFactor=.7;
    UILabel *desc=rs37_text(subtitle,11,rs37_rgb(0xBEDAEA));desc.textAlignment=NSTextAlignmentCenter;
    return rs37_panel(@[dragon,brand,name,rs37_badge(desc.text,@"iphone",rs37_rgb(0xB9DEEE))],rs38_accent());
}
RS37_FN UIView *rs39_page_heading(NSString *title,NSString *symbol){
    UILabel *name=rs37_text(title,23,rs37_rgb(0xFFE0A0));name.font=[UIFont fontWithName:@"Georgia-Bold" size:23]?:name.font;
    UIStackView *copy=rs37_stack(@[rs37_text(@"ROYAL CRYSTAL · RS",9,rs37_rgb(0x91DFFB)),name],YES,5);
    UIStackView *row=rs37_stack(@[rs37_icon(symbol,29,rs38_metal(rs38_accent())),copy],NO,12);row.alignment=UIStackViewAlignmentCenter;return rs37_panel(@[row],rs38_accent());
}
@interface RSRoyalPhoneArt39 : UIView
@end
@implementation RSRoyalPhoneArt39
- (instancetype)initWithFrame:(CGRect)frame{if((self=[super initWithFrame:frame])){self.backgroundColor=UIColor.clearColor;self.opaque=NO;self.contentMode=UIViewContentModeRedraw;}return self;}
- (void)drawRect:(CGRect)rect{(void)rect;CGContextRef c=UIGraphicsGetCurrentContext();CGRect r=CGRectInset(self.bounds,9,4);UIBezierPath *phone=[UIBezierPath bezierPathWithRoundedRect:r cornerRadius:13];CGContextSaveGState(c);[phone addClip];CGColorSpaceRef cs=CGColorSpaceCreateDeviceRGB();NSArray *colors=@[(id)rs37_rgb(0x8FDFFF).CGColor,(id)rs37_rgb(0x14577F).CGColor,(id)rs37_rgb(0x08243D).CGColor];CGFloat stops[]={0,.5,1};CGGradientRef g=CGGradientCreateWithColors(cs,(__bridge CFArrayRef)colors,stops);CGContextDrawLinearGradient(c,g,r.origin,CGPointMake(CGRectGetMaxX(r),CGRectGetMaxY(r)),0);CGGradientRelease(g);CGColorSpaceRelease(cs);CGContextRestoreGState(c);[rs37_rgb(0x9CE8FF)setStroke];phone.lineWidth=1.3;[phone stroke];
    CGRect camera=CGRectMake(r.origin.x+5,r.origin.y+6,38,38);UIBezierPath *island=[UIBezierPath bezierPathWithRoundedRect:camera cornerRadius:9];[rs37_rgb(0x123650)setFill];[island fill];
    for(int i=0;i<3;i++){CGFloat x=camera.origin.x+5+(i==1?17:0),y=camera.origin.y+4+(i==2?18:0);CGRect lens=CGRectMake(x,y,13,13);[rs37_rgb(0x071320)setFill];CGContextFillEllipseInRect(c,lens);[rs37_rgb(0xA7E6FF)setStroke];UIBezierPath *edge=[UIBezierPath bezierPathWithOvalInRect:lens];edge.lineWidth=1;[edge stroke];[rs37_rgb(0x4C9CC7)setFill];CGContextFillEllipseInRect(c,CGRectInset(lens,4,4));}
    UIImage *mark=[UIImage systemImageNamed:@"apple.logo"];[mark drawInRect:CGRectMake(CGRectGetMidX(r)-10,CGRectGetMidY(r)+5,20,24) blendMode:kCGBlendModeScreen alpha:.5];
}
@end
RS37_FN UIView *rs39_system_card(NSString *model,NSString *os){
    RSRoyalPhoneArt39 *phone=[RSRoyalPhoneArt39 new];[phone.widthAnchor constraintEqualToConstant:86].active=YES;[phone.heightAnchor constraintEqualToConstant:132].active=YES;
    UILabel *version=rs37_text([@"iOS " stringByAppendingString:os],34,UIColor.whiteColor);version.font=[UIFont systemFontOfSize:34 weight:UIFontWeightHeavy];version.adjustsFontSizeToFitWidth=YES;version.minimumScaleFactor=.65;
    UIStackView *copy=rs37_stack(@[rs37_text(@"SISTEMA DETECTADO",10,rs37_rgb(0x96DFFF)),version,rs37_text(model,15,rs37_rgb(0xFFE0A0)),rs37_badge(@"Dispositivo actual",@"checkmark.circle.fill",rs37_rgb(0x62F3B6))],YES,7);
    UIStackView *row=rs37_stack(@[copy,phone],NO,10);row.alignment=UIStackViewAlignmentCenter;return rs37_panel(@[row,rs37_stack(@[rs37_badge(@"Sistema",@"cpu",rs37_rgb(0x7CDFFF)),rs37_badge(@"RS CRYSTAL",@"sparkle",rs37_rgb(0xFFD270))],NO,8)],rs38_accent());
}
RS37_FN UIView *rs37_device_panel(NSString *model,NSString *os,NSString *identifier,NSString *app){
    return rs37_panel(@[rs37_section(@"DATOS DEL DISPOSITIVO",@"cpu"),rs37_row(@"Modelo",model,@"iphone"),rs37_row(@"Sistema",os,@"gearshape"),rs37_row(@"ID privado",identifier,@"lock.shield"),rs37_row(@"IPE / App",app,@"shippingbox")],rs38_accent());
}
RS37_FN UIView *rs37_license_panel(UILabel *days,UILabel *status,UILabel *expiry,UILabel *renewal,NSString *heading){
    UIStackView *badge=rs37_stack(@[rs37_icon(@"checkmark.seal.fill",15,rs37_rgb(0x63F4B5)),status],NO,7);badge.alignment=UIStackViewAlignmentCenter;badge.layoutMarginsRelativeArrangement=YES;badge.layoutMargins=UIEdgeInsetsMake(6,9,6,9);badge.backgroundColor=[rs37_rgb(0x21CF91)colorWithAlphaComponent:.13];badge.layer.cornerRadius=10;badge.layer.borderWidth=.8;badge.layer.borderColor=[rs37_rgb(0x63F4B5)colorWithAlphaComponent:.6].CGColor;
    UIStackView *number=rs37_stack(@[rs37_text(@"TIEMPO DISPONIBLE",9,rs37_rgb(0x9DCBE0)),days,badge],YES,7);UIView *shield=rs37_icon(@"checkmark.shield.fill",50,rs37_rgb(0xFFD270));UIStackView *row=rs37_stack(@[number,shield],NO,10);row.alignment=UIStackViewAlignmentCenter;
    UIStackView *end=rs37_stack(@[rs37_icon(@"calendar",17,rs37_rgb(0x74DFFF)),expiry],NO,9);end.alignment=UIStackViewAlignmentCenter;
    UIStackView *next=rs37_stack(@[rs37_icon(@"arrow.triangle.2.circlepath",17,rs37_rgb(0x74DFFF)),renewal],NO,9);next.alignment=UIStackViewAlignmentCenter;
    return rs37_panel(@[rs37_section(heading,@"key.fill"),row,rs37_section(@"FECHAS DE TU LICENCIA",@"clock"),end,next],rs38_accent());
}


RS37_FN NSString *rs40_clean_name(NSString *raw){
    NSString *value=[[raw?:@"" componentsSeparatedByCharactersInSet:NSCharacterSet.controlCharacterSet]componentsJoinedByString:@""];
    value=[value stringByTrimmingCharactersInSet:NSCharacterSet.whitespaceAndNewlineCharacterSet];
    __block NSUInteger count=0,end=0;[value enumerateSubstringsInRange:NSMakeRange(0,value.length) options:NSStringEnumerationByComposedCharacterSequences usingBlock:^(NSString *part,NSRange range,NSRange enclosing,BOOL *stop){(void)part;(void)enclosing;if(count++>=24){*stop=YES;return;}end=NSMaxRange(range);}];return [value substringToIndex:end];
}
RS37_FN NSString *rs40_role(NSString *role){if([role isEqualToString:@"owner"])return @"OWNER";if([role isEqualToString:@"admin"])return @"ADMIN";if([role isEqualToString:@"vip"])return @"VIP";return rs40_translate(@"Básica",@"Basic");}
RS37_FN UIView *rs40_role_tile(NSString *kind,BOOL active,NSString *detail){UIColor *tone=active?rs37_rgb(0x65F4BE):rs37_rgb(0x84ACC6);return rs37_panel(@[rs37_stack(@[rs37_icon([kind isEqualToString:@"VIP"]?@"crown.fill":@"lock.shield.fill",20,tone),rs37_text([@"KEY " stringByAppendingString:kind],14,rs37_rgb(0xFFE0A0))],NO,8),rs37_text(detail,12,tone)],tone);}
// Shared profile layout: the spacer absorbs the free width, never the name.
RS37_FN UIStackView *rs42_verified_name(UILabel *name,UIImageView *seal){
    [name setContentHuggingPriority:UILayoutPriorityDefaultHigh forAxis:UILayoutConstraintAxisHorizontal];
    UIView *space=[UIView new];[space.heightAnchor constraintEqualToConstant:1].active=YES;[space setContentHuggingPriority:1 forAxis:UILayoutConstraintAxisHorizontal];[space setContentCompressionResistancePriority:1 forAxis:UILayoutConstraintAxisHorizontal];
    UIStackView *row=rs37_stack(@[name,seal,space],NO,6);row.alignment=UIStackViewAlignmentCenter;return row;
}
RS37_FN UIView *rs42_gold_panel(NSArray<UIView *> *views){RSRoyalPanel37 *panel=(RSRoyalPanel37 *)rs37_panel(views,rs37_rgb(0xF9CE72));panel.followsAccent=NO;panel.exclusiveGold=YES;return panel;}
RS37_FN UIView *rs42_key_tier(NSString *code,BOOL active){
    BOOL basic=[code isEqualToString:@"member"],vip=[code isEqualToString:@"vip"];
    UIColor *tone=vip?rs37_rgb(0xF9CE72):basic?rs38_accent():rs37_rgb(0xA2D9F5);
    NSString *title=basic?rs40_translate(@"KEY BÁSICA",@"BASIC KEY"):vip?@"KEY VIP":@"KEY ADMIN";
    UIImageView *icon=rs37_icon(basic?@"key.fill":vip?@"crown.fill":@"lock.shield.fill",21,tone);
    UILabel *label=rs37_text(title,11,rs37_rgb(0xFFE0A0));label.textAlignment=NSTextAlignmentCenter;
    UILabel *state=rs37_text(active?rs40_translate(@"✓ Asignada",@"✓ Assigned"):rs40_translate(@"No asignada",@"Not assigned"),10,active?rs37_rgb(0x65F4BE):rs37_rgb(0x9AB7CB));state.textAlignment=NSTextAlignmentCenter;
    UIStackView *symbol=rs37_stack(@[icon],YES,0);symbol.alignment=UIStackViewAlignmentCenter;
    return vip?rs42_gold_panel(@[symbol,label,state]):rs37_panel(@[symbol,label,state],tone);
}
// Membership decoration reads the existing server-verified rank; it grants no permissions.
@interface RSRoyalMember43 : RSRoyalPanel37
@property(nonatomic,copy) NSString *rankCode;
@property(nonatomic,strong) UILabel *rankTitle;
@property(nonatomic,strong) UILabel *membershipDetail;
@end
@implementation RSRoyalMember43
- (void)setRankCode:(NSString *)rankCode{
    _rankCode=[rankCode copy];BOOL vip=[rankCode isEqualToString:@"vip"],admin=[rankCode isEqualToString:@"admin"],owner=[rankCode isEqualToString:@"owner"];
    self.exclusiveGold=vip||owner;self.followsAccent=!(vip||admin||owner);self.edgeTone=admin?rs37_rgb(0xA7E7FF):rs37_rgb(0xFFCF6D);
    self.rankTitle.text=owner?@"OWNER · ROYAL CRYSTAL":admin?@"ADMIN · ROYAL ELITE":vip?@"VIP · ROYAL COLLECTION":@"ROYAL CRYSTAL";
    self.membershipDetail.text=vip||admin||owner?rs40_translate(@"Tu membresía incluye acceso a la colección Oro",@"Your membership includes access to the Gold collection"):rs40_translate(@"Tu espacio personal en Royal Crystal",@"Your personal space in Royal Crystal");
    [self setNeedsDisplay];
}
- (void)drawRect:(CGRect)rect{
    [super drawRect:rect];CGContextRef c=UIGraphicsGetCurrentContext();CGFloat w=self.bounds.size.width,h=self.bounds.size.height;
    UIColor *tone=[self.rankCode isEqualToString:@"admin"]?rs37_rgb(0xA7E7FF):rs37_rgb(0xFFD270);
    CGContextSaveGState(c);CGContextSetStrokeColorWithColor(c,[tone colorWithAlphaComponent:.11].CGColor);CGContextSetLineWidth(c,.6);
    for(int i=0;i<5;i++){CGFloat x=w-24-i*9;CGContextMoveToPoint(c,x,20);CGContextAddLineToPoint(c,x-48,h*.35);CGContextStrokePath(c);}
    CGContextSetFillColorWithColor(c,[tone colorWithAlphaComponent:.75].CGColor);
    for(int i=0;i<3;i++){CGFloat x=w-34-i*10,y=h-18;CGContextMoveToPoint(c,x,y-2);CGContextAddLineToPoint(c,x+2,y);CGContextAddLineToPoint(c,x,y+2);CGContextAddLineToPoint(c,x-2,y);CGContextClosePath(c);CGContextFillPath(c);}
    CGContextRestoreGState(c);
}
@end
RS37_FN RSRoyalMember43 *rs43_membership_card(UIImageView *photo,UILabel *name,UIImageView *verified,NSString *rank,NSArray<UIView *> *actions){
    RSRoyalMember43 *card=[RSRoyalMember43 new];
    UILabel *brand=rs37_text(@"RS · ROYAL MEMBERSHIP",9,rs37_rgb(0x9DDFFF));brand.attributedText=[[NSAttributedString alloc]initWithString:brand.text attributes:@{NSKernAttributeName:@1.4}];
    card.rankTitle=rs37_text(@"",11,rs37_rgb(0xFFDC91));card.rankTitle.font=[UIFont systemFontOfSize:11 weight:UIFontWeightHeavy];
    card.membershipDetail=rs37_text(@"",11,rs37_rgb(0xBAD8E6));
    photo.layer.cornerRadius=24;photo.layer.borderWidth=2;photo.layer.borderColor=rs37_rgb(0xFFCF6D).CGColor;
    UIView *portrait=[UIView new];portrait.layer.shadowColor=rs37_rgb(0xFFC65C).CGColor;portrait.layer.shadowOpacity=.35;portrait.layer.shadowRadius=9;portrait.layer.shadowOffset=CGSizeZero;
    photo.translatesAutoresizingMaskIntoConstraints=NO;[portrait addSubview:photo];[NSLayoutConstraint activateConstraints:@[[photo.leadingAnchor constraintEqualToAnchor:portrait.leadingAnchor],[photo.trailingAnchor constraintEqualToAnchor:portrait.trailingAnchor],[photo.topAnchor constraintEqualToAnchor:portrait.topAnchor],[photo.bottomAnchor constraintEqualToAnchor:portrait.bottomAnchor]]];
    UIStackView *copy=rs37_stack(@[brand,rs42_verified_name(name,verified),card.rankTitle],YES,7);
    UIStackView *identity=rs37_stack(@[portrait,copy],NO,14);identity.alignment=UIStackViewAlignmentCenter;
    NSMutableArray *parts=[NSMutableArray arrayWithObjects:identity,card.membershipDetail,nil];[parts addObjectsFromArray:actions];
    UIStackView *body=rs37_stack(parts,YES,14);body.translatesAutoresizingMaskIntoConstraints=NO;[card addSubview:body];
    [NSLayoutConstraint activateConstraints:@[[body.leadingAnchor constraintEqualToAnchor:card.leadingAnchor constant:18],[body.trailingAnchor constraintEqualToAnchor:card.trailingAnchor constant:-18],[body.topAnchor constraintEqualToAnchor:card.topAnchor constant:20],[body.bottomAnchor constraintEqualToAnchor:card.bottomAnchor constant:-22]]];
    card.rankCode=rank;return card;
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
    UIView *toast=rs37_panel(@[row],tone);((RSRoyalPanel37 *)toast).followsAccent=NO;toast.tag=0x52535437;toast.userInteractionEnabled=NO;toast.accessibilityElementsHidden=YES;toast.translatesAutoresizingMaskIntoConstraints=NO;toast.layer.zPosition=1200;[host addSubview:toast];
    [NSLayoutConstraint activateConstraints:@[[toast.topAnchor constraintEqualToAnchor:host.safeAreaLayoutGuide.topAnchor constant:6],[toast.centerXAnchor constraintEqualToAnchor:host.centerXAnchor],[toast.widthAnchor constraintEqualToAnchor:host.widthAnchor multiplier:.88]]];
    toast.alpha=0;toast.transform=CGAffineTransformMakeTranslation(0,-14);
    [UIView animateWithDuration:UIAccessibilityIsReduceMotionEnabled()?0:.22 animations:^{toast.alpha=1;toast.transform=CGAffineTransformIdentity;}];
    UIAccessibilityPostNotification(UIAccessibilityAnnouncementNotification,title.text);
    dispatch_after(dispatch_time(DISPATCH_TIME_NOW,(int64_t)(3.2*NSEC_PER_SEC)),dispatch_get_main_queue(),^{[UIView animateWithDuration:.2 animations:^{toast.alpha=0;} completion:^(BOOL done){(void)done;[toast removeFromSuperview];}];});
}

RS37_FN UIView *rs44_news_heading(NSString *title,NSString *body,NSString *date){
    UILabel *eyebrow=rs37_text(rs40_translate(@"COMUNICADO OFICIAL",@"OFFICIAL ANNOUNCEMENT"),10,rs37_rgb(0xF5CB7A));
    eyebrow.font=[UIFont systemFontOfSize:10 weight:UIFontWeightHeavy];
    UIView *gap=[UIView new];[gap.heightAnchor constraintEqualToConstant:1].active=YES;
    UILabel *time=rs37_text(date?:@"",10,rs37_rgb(0x9AB9CD));time.textAlignment=NSTextAlignmentRight;time.hidden=!date.length;
    UIStackView *meta=rs37_stack(@[rs37_icon(@"checkmark.seal.fill",13,rs37_rgb(0x74DEFF)),eyebrow,gap,time],NO,6);meta.alignment=UIStackViewAlignmentCenter;
    [eyebrow setContentCompressionResistancePriority:UILayoutPriorityRequired forAxis:UILayoutConstraintAxisHorizontal];
    UILabel *name=rs37_text(title.length?title:@"RS",27,rs37_rgb(0xFFE0A0));name.font=[UIFont fontWithName:@"Georgia-Bold" size:27]?:name.font;
    UILabel *copy=rs37_text(body?:@"",15,rs37_rgb(0xD8E9F3));copy.font=[UIFont systemFontOfSize:15 weight:UIFontWeightRegular];copy.hidden=!body.length;
    if(body.length){NSMutableParagraphStyle *p=[NSMutableParagraphStyle new];p.lineSpacing=4;copy.attributedText=[[NSAttributedString alloc]initWithString:body attributes:@{NSParagraphStyleAttributeName:p,NSFontAttributeName:copy.font,NSForegroundColorAttributeName:copy.textColor}];}
    UIView *rule=[UIView new];rule.backgroundColor=[rs44_pair(rs38_accent())colorWithAlphaComponent:.55];[rule.heightAnchor constraintEqualToConstant:1].active=YES;
    return rs37_stack(@[meta,name,rule,copy],YES,12);
}
