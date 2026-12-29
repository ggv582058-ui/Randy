#pragma once
#include <CoreGraphics/CoreGraphics.h>
// Apply in the sprite's own coordinates. Transparent endpoints prevent the
// cached glow from revealing its rectangular CALayer bounds while it moves.
static inline void rs40_feather_sprite(CGContextRef c, CGSize size) {
    CGContextSaveGState(c);
    CGContextSetBlendMode(c,kCGBlendModeDestinationIn);
    CGColorSpaceRef gray=CGColorSpaceCreateDeviceGray();
    const CGFloat colors[]={1,0, 1,1, 1,1, 1,0};
    const CGFloat stops[]={0,.09,.91,1};
    CGGradientRef fade=CGGradientCreateWithColorComponents(gray,colors,stops,4);
    CGContextDrawLinearGradient(c,fade,CGPointZero,CGPointMake(0,size.height),kCGGradientDrawsBeforeStartLocation|kCGGradientDrawsAfterEndLocation);
    CGContextDrawLinearGradient(c,fade,CGPointZero,CGPointMake(size.width,0),kCGGradientDrawsBeforeStartLocation|kCGGradientDrawsAfterEndLocation);
    CGGradientRelease(fade);CGColorSpaceRelease(gray);
    CGContextClearRect(c,CGRectMake(0,0,size.width,1));
    CGContextClearRect(c,CGRectMake(0,size.height-1,size.width,1));
    CGContextClearRect(c,CGRectMake(0,0,1,size.height));
    CGContextClearRect(c,CGRectMake(size.width-1,0,1,size.height));
    CGContextRestoreGState(c);
}
