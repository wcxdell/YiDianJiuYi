//
//  Static.h
//  Mobile Medical Treatment
//
//  Created by 王长旭 on 15/9/21.
//  Copyright (c) 2015年 appel. All rights reserved.
//

#import <Foundation/Foundation.h>

#import "ConnectionConfiguration.h"
#define USERID @"userId"
#define PASSWORD @"passWord" // legacy storage key, removed on launch
#define SERVER [ConnectionConfiguration domain]
#define HOSTNAME [ConnectionConfiguration domain]

@interface Static : NSObject

+(NSString *)getCurrentTime;

@end
