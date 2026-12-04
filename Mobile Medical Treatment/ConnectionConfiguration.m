#import "ConnectionConfiguration.h"
@implementation ConnectionConfiguration
+ (NSString *)host { return [[NSBundle mainBundle] objectForInfoDictionaryKey:@"XMPPHost"] ?: @""; }
+ (NSString *)domain { return [[NSBundle mainBundle] objectForInfoDictionaryKey:@"XMPPDomain"] ?: [self host]; }
+ (UInt16)port { NSInteger port = [[[NSBundle mainBundle] objectForInfoDictionaryKey:@"XMPPPort"] integerValue]; return port > 0 && port <= 65535 ? (UInt16)port : 5222; }
+ (NSString *)JIDForAccount:(NSString *)account {
    NSString *value = [account stringByTrimmingCharactersInSet:[NSCharacterSet whitespaceAndNewlineCharacterSet]];
    if (!value.length) return nil;
    return [value rangeOfString:@"@"].location == NSNotFound ? [NSString stringWithFormat:@"%@@%@", value, [self domain]] : value;
}
@end
