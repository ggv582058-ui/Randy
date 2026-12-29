#pragma once
#import <Foundation/Foundation.h>
static NSString *rs40_language(void) {
    static NSString *applied;static dispatch_once_t once;dispatch_once(&once,^{applied=[[NSUserDefaults.standardUserDefaults stringForKey:@"WQLanguage"] copy];});
    NSString *code=applied;
    if(!code.length)code=NSBundle.mainBundle.preferredLocalizations.firstObject?:@"en";
    return code;
}
static NSLocale *rs40_locale(void){return [NSLocale localeWithLocaleIdentifier:rs40_language()];}
static NSString *rs40_translate(NSString *es,NSString *en) {
    NSString *code=rs40_language();
    if([code hasPrefix:@"es"])return es;
    if([code hasPrefix:@"en"])return en;
    static NSMutableDictionary *cache;static dispatch_once_t once;dispatch_once(&once,^{cache=[NSMutableDictionary new];});
    NSDictionary *strings=cache[code];
    if(!strings){NSString *path=[NSBundle.mainBundle pathForResource:@"RSRoyal" ofType:@"strings" inDirectory:nil forLocalization:code];strings=path?[NSDictionary dictionaryWithContentsOfFile:path]:nil;cache[code]=strings?:@{};}
    return [strings[en] isKindOfClass:NSString.class]?strings[en]:en;
}
static NSString *rs40_shared(NSString *text){
    static NSDictionary *pairs;static dispatch_once_t once;dispatch_once(&once,^{NSString *path=[NSBundle.mainBundle pathForResource:@"RSRoyalSource" ofType:@"json"];NSData *data=path?[NSData dataWithContentsOfFile:path]:nil;pairs=data?[NSJSONSerialization JSONObjectWithData:data options:0 error:NULL]:@{};});
    NSString *en=pairs[text];return en?rs40_translate(text,en):text;
}
