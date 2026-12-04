//
//  LoginUser.m
//  Mobile Medical Treatment
//
//  Created by 王长旭 on 15/9/26.
//  Copyright (c) 2015年 appel. All rights reserved.
//

#import "LoginUser.h"

static NSString *userName;
static NSString *jid;

@implementation LoginUser
+(NSString*) userName{
    return userName;
}
+(void) setUserName:(NSString*)user{
    userName = [user copy];
}
+(NSString*) jid{
    return jid;
}
+(void)setJid:(NSString*)jjid{
    jid = [jjid copy];
}
@end
