#import <Foundation/Foundation.h>
@interface ConnectionConfiguration : NSObject
+ (NSString *)host;
+ (NSString *)domain;
+ (UInt16)port;
+ (NSString *)JIDForAccount:(NSString *)account;
@end
