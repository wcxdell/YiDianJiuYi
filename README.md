# 一点就医 · YiDianJiuYi

基于 Objective-C、UIKit、Core Data 与 XMPPFramework 的移动医疗学习项目，包含消息、挂号、咨询、好友和个人中心界面。仓库保存了早期 iOS 应用的开发实践，适合阅读界面组织、即时通信回调和本地消息存储代码。

## 功能与项目状态

- 登录界面收集账号和密码，通过 XMPP 建立连接并认证。
- 消息和好友页面使用 XMPP 消息、在线状态与 roster 回调。
- 聊天页面展示本地记录并发送文本；历史消息由 Core Data 管理。
- 挂号、咨询及个人中心包含界面原型，不能据此认为线上医疗业务已经实现。
- 注册、修改密码等页面仍需接入实际服务。仓库没有附带 XMPP 服务端或可直接使用的账号。

此项目与 `wcxdell/ios` 中的早期界面示例不同：本仓库包含更多消息、好友及持久化代码。

## 快速开始

```sh
git clone https://github.com/wcxdell/YiDianJiuYi.git
cd YiDianJiuYi
open "Mobile Medical Treatment.xcodeproj"
```

在 macOS 上使用 Xcode 打开工程，选择应用 target。模拟器运行无需真机签名；真机运行需设置自己的开发团队。工程包含历史构建配置、XIB、第三方源码及静态库，现代 Xcode 可能需要调整部署版本、搜索路径、签名和 SDK 兼容设置。本次维护按要求没有执行构建、测试或运行验证。

## 配置 XMPP 服务

在应用 target 使用的 `Mobile Medical Treatment/Info.plist` 中配置：

| 键 | 类型 | 含义 |
| --- | --- | --- |
| `XMPPHost` | String | TCP 连接的服务器域名，例如 `chat.example.com` |
| `XMPPDomain` | String | XMPP 账号所属域名，例如 `example.com`；省略时使用 XMPPHost |
| `XMPPPort` | Number | 连接端口，省略或超出范围时使用 5222 |

示例域名仅说明格式，必须替换为你控制的服务。服务器需要支持 STARTTLS，并提供可被设备信任、适用于配置主机的证书。不要通过关闭证书检查来处理连接错误。

账号可以填写本地名称（如 `alice`，自动补全为 `alice@example.com`），也可以填写完整 JID。TCP 主机与账号域名由 `ConnectionConfiguration` 分别处理，不再在认证前临时替换 JID。

## 架构

| 组件 | 职责 |
| --- | --- |
| `ConnectionConfiguration.h/.m` | 读取连接配置、端口默认值和账号转 JID |
| `LoginViewController` | 收集输入、清空密码字段、启动登录请求 |
| `AppDelegate.mm` | XMPP 生命周期、认证回调、上线与主界面切换、Core Data 栈 |
| `LoginUser` | 保存当前用户名称和 JID 的内存状态 |
| `FriendsViewController` 等 | 好友、搜索和资料界面 |
| `ChatViewController` | 当前会话展示、文本发送和消息回调 |
| `ChatMessages`、`Medical.xcdatamodeld` | 本地聊天记录模型 |
| `Core/`、`Extensions/` 等 | 随仓库保存的 XMPPFramework 及相关依赖 |
| `inc/`、`lib/`、`mapapi.bundle/` | 历史第三方 SDK 资源，需自行确认版本与授权 |

`Static` 中保留旧宏名称供现有页面使用，但服务器域名的实际来源已经集中到配置类。后续可进一步把 AppDelegate 中的 XMPP 会话和 Core Data 栈提取为独立服务；本轮保留现有页面的调用入口以控制改动范围。

## 登录请求流

1. 用户在登录页填写账号与密码。
2. 登录页结束键盘输入，清空密码字段，将输入交给 `connectWithAccount:password:`。
3. 应用创建或复用 XMPPStream，检查服务配置、JID 与凭据。
4. 使用配置主机和端口连接，设置 30 秒超时并要求 STARTTLS。
5. 连接成功后，使用原始 JID 发起密码认证。
6. 认证成功后清理待认证密码、发送在线状态、激活 roster，并进入主界面。
7. 认证失败或断线时清理待认证密码并提示；再次登录需重新输入密码。

旧的无参数 `connect` 入口保留但返回 NO，避免隐式读取历史密码。新接入方应调用显式传入凭据的方法。

## 凭据与本地数据

本轮移除了登录按钮中的固定账号和密码。启动时删除旧版本存入 NSUserDefaults 的密码键；新登录不把密码写入 NSUserDefaults，也未增加自动登录或 Keychain 持久保存。待认证密码只在内存中持有，并在成功、失败和断线路径释放引用。Objective-C 字符串与第三方认证实现可能产生副本，因此释放引用不等同于保证内存已擦除。

本项目使用 XMPP 密码认证，没有 OAuth access token、refresh token 或 JWT 管理流程。聊天数据库与用户会话不是同一层：当前本地聊天数据没有实现完整的多账号隔离及加密存储，不应直接用于真实患者数据。

## 本轮改动

- 将服务器地址、账号域名和端口集中到配置层，移除固定远程 IP。
- 使用用户输入登录，清理旧的明文偏好设置密码。
- 复用 XMPPStream，避免重复创建连接对象；配置有限超时和必需的 STARTTLS。
- 修复认证阶段切换 JID 域名及成功回调调用方式。
- 消息渲染回调只读取数组，收到消息时按当前会话精确筛选，避免反复过滤导致数据丢失。
- 历史记录按时间排序；仅在已认证状态发起发送。
- 页面代理使用 weak，清理键盘通知观察者；用户状态变量收回实现文件。

## 已知限制

- 历史 XMPP 依赖和第三方静态库没有升级，兼容性与安全性仍需单独评估。
- AppDelegate 仍承担多个服务职责，尚未完成全面服务化改造。
- 没有自动重连、发送确认、可靠离线队列或完整的多账号消息隔离。
- 注册、挂号和医疗后台能力不能仅凭界面使用，需配套服务实现。
- 本轮没有测试或构建验证，不承诺可直接运行于当前 Xcode 和 iOS。

## 贡献与许可

提交问题时注明页面、系统版本、服务配置类型和复现步骤，避免附带真实密码、患者信息或完整私密聊天日志。第三方源码和资源的原有版权与许可证继续适用；对外分发前应分别确认各依赖和素材授权。
