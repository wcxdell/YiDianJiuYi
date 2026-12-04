//
//  AppDelegate.h
//  Mobile Medical Treatment
//
//  Created by appel on 15/9/6.
//  Copyright (c) 2015年 appel. All rights reserved.
//

#import <UIKit/UIKit.h>
//#import "BMapKit.h"
#import "XMPPFramework.h"
#import "Message.h"
#import "Static.h"

//定义颜色
#define RGBACOLOR(r, g, b, a) [UIColor colorWithRed:(r)/255.0 green:(g)/255.0 blue:(b)/255.0 alpha:(a)]

@protocol FriendsListDelegate;

@protocol MessageListDelegate;


@interface AppDelegate : UIResponder <UIApplicationDelegate, UITabBarControllerDelegate>{
    XMPPStream      *xmppStream;
    NSString        *password;
    BOOL            isOpen;
    NSMutableArray * friends;
    XMPPRoster     * xmppRoster;
    XMPPRosterCoreDataStorage * xmppRosterCoreDataStorage;
}

//Coredata
@property (readonly, strong, nonatomic) NSManagedObjectContext *managedObjectContext;
@property (readonly, strong, nonatomic) NSManagedObjectModel *managedObjectModel;
@property (readonly, strong, nonatomic) NSPersistentStoreCoordinator *persistentStoreCoordinator;

- (void)saveContext;
- (NSURL *)applicationDocumentsDirectory;



//typedef void (^UserListNewFriendsOnlineBlock)(NSString *aStr);
//typedef void (^UserListFriendsWentOfflineBlock)(NSString *aStr);

@property (weak, nonatomic) id<FriendsListDelegate> friendsListDelegate;
@property (weak, nonatomic) id<MessageListDelegate> messageListDelegate;

//@property(nonatomic,strong) UserListNewFriendsOnlineBlock userListNewFriendsOnlineBlock;
//@property(nonatomic,strong) UserListFriendsWentOfflineBlock userListFriendsWentOfflineBlock;


@property (nonatomic,readonly)XMPPStream * xmppStream;
@property (nonatomic,strong)XMPPRoster * xmppRoster;
@property (nonatomic,strong)XMPPRosterCoreDataStorage * xmppRosterCoreDataStorage;

@property (strong, nonatomic) UIWindow *window;
@property (strong, nonatomic) UINavigationController *navigationController;
@property (strong, nonatomic) UITabBarController *tabBar;

@property (nonatomic,strong) NSMutableArray * friends;

@property (nonatomic,strong)NSMutableArray * messages;

- (UITabBarItem *)itemWithTitle:(NSString *)title image:(UIImage *)image selectedImage:(UIImage *)selectedImage;
- (void)loginSuccessfulCompleteBlock:(void (^) (void))block;
- (void)fillViews:(NSInteger)i;

//是否连接
-(BOOL)connect;
- (BOOL)connectWithAccount:(NSString *)account password:(NSString *)secret;

//断开连接
-(void)disconnect;

//设置xmppStream
-(void)setupStream;

//上线
-(void)goOnline;

//下线
-(void)goOffline;



//-(void)setUserListBlocks:(UserListNewFriendsOnlineBlock )block1 otherBlock:(UserListFriendsWentOfflineBlock)block2;

@end

@protocol FriendsListDelegate <NSObject>
-(void)passValue;
@end

@protocol MessageListDelegate <NSObject>

-(void) passMessage;

@end