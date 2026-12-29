#include "RSRoyalFeather40.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
static void check(size_t w,size_t h) {
    unsigned char *pixels=calloc(w*h,4);assert(pixels);
    CGColorSpaceRef rgb=CGColorSpaceCreateDeviceRGB();
    CGContextRef c=CGBitmapContextCreate(pixels,w,h,8,w*4,rgb,kCGImageAlphaPremultipliedLast|kCGBitmapByteOrder32Big);assert(c);
    CGContextSetRGBFillColor(c,.2,.8,1,1);CGContextFillRect(c,CGRectMake(0,0,w,h));
    rs40_feather_sprite(c,CGSizeMake(w,h));
    for(size_t x=0;x<w;x++){assert(pixels[x*4+3]==0);assert(pixels[((h-1)*w+x)*4+3]==0);}
    for(size_t y=0;y<h;y++){assert(pixels[(y*w)*4+3]==0);assert(pixels[(y*w+w-1)*4+3]==0);}
    assert(pixels[((h/2)*w+w/2)*4+3]>250);
    unsigned int near=pixels[((h/2)*w+2)*4+3];assert(near>0&&near<240);
    CGContextRelease(c);CGColorSpaceRelease(rgb);free(pixels);
    printf("PASS: transparent sprite edges, gradual alpha and intact center at %zux%zu\n",w,h);
}
int main(void){check(116,360);check(232,720);check(64,200);return 0;}
