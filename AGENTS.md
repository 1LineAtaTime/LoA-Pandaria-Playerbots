# oiuvbot 分支维护约定

## 合并上游时保留 `init=` 配置

上游已有配置项在配置模板和源码中均沿用上游默认值。本分支新增的玩家账号和手动品质限制使用下表约定。

`.playerbots bot`、`.npcbot` 和将来新增的初始化入口都要在服务端调用 `PlayerbotHolder::ProcessBotCommand` 的同一套检查。先验证发起者、目标和参数，再初始化角色。被拒绝的命令应保留目标原有的装备、背包、等级和天赋。

| 配置 | 默认值 | 对普通玩家的作用 |
| --- | --- | --- |
| `AiPlayerbot.AllowInitOnPlayerAccounts` | `0` | `0` 拒绝对玩家账号下的小号使用任何 `init=`。`1` 允许对自己控制、以机器人模式登录的小号使用 `init=`。 |
| `AiPlayerbot.AutoInitOnly` | `0` | `1` 时合格目标只允许 `init=auto`。`0` 时同时允许手动初始化，并执行下述手动上限。 |
| `AiPlayerbot.ManualInitMaxQuality` | `"epic"` | 只接受品质名称或其别名。普通玩家手选品质和数字评分时，生成装备都受这个品质上限限制。 |

### 手动上限的含义

- 品质从低到高为 `white/common`、`green/uncommon`、`blue/rare`、`epic/purple`、`legendary/yellow`。例如配置 `epic` 时，手选橙装会被拒绝，数字命令生成的装备也最高紫色。
- 游戏命令 `init=350` 沿用原有装备评分单位。生成装备时要同时传入请求的评分和配置的品质上限。即使评分设得很高，生成装备的品质也不能超限。
- 只开放自动初始化用 `AutoInitOnly = 1`。把数字、`auto` 或拼错的品质写入 `ManualInitMaxQuality` 时，拒绝普通玩家的手动初始化，并提示配置错误。

### 目标和自动配装

- 用**目标会话的账号 ID** 调用 `IsInRandomAccountList` 区分世界随机账号与玩家账号。玩家账号的小号也有机器人会话。开放玩家账号时要验证它有机器人会话且由发起者控制。
- 普通玩家的所有 `init=` 都要验证目标机器人会话有效、尚未登出，且发起者是当前主人。按主人等级初始化，使用身上和背包内可用装备评分最高的 12 个部位的平均值乘以 `AiPlayerbot.AutoInitEquipLevelLimitRatio`，空装时评分下限为 1。自动配装使用 `RandomGearQualityLimit`（最高史诗）和 `RandomGearScoreLimit`（正数时限制物品等级）。
- GM 权限来自发起者的 `RBAC_PERM_COMMAND_GM`。GM 沿用原有目标范围和手动配装能力。`autogear` 独立使用自己的配置，`AutoGearQualityLimit = 3` 时最高蓝装。

## 合并后的回归检查

权限和参数解析在 `modules/mod_playerbots/src/Manager/PlayerbotMgr.cpp`。同时核对 `BotFactory::InitEquipment` 的物品筛选，以及 `PlayerbotAI::HandleBotOutgoingPacket` 对受限初始化触发的 `SMSG_LEVELUP_INFO` 的处理。

1. 省略 `AutoInitOnly` 时应等同于设为 `0`，普通玩家可对自己控制的世界随机机器人使用 `init=auto` 和受品质上限限制的手动初始化。再分别打开、关闭玩家账号开关和 `AutoInitOnly`。从两个命令入口验证自家小号、他人控制的小号、真人客户端和自己控制的世界随机机器人，核对拒绝请求没有改动角色。
2. 显式设置 `AutoInitOnly = 0`，上限用 `epic` 和 `purple` 时，验证 `init=epic` 成功、`init=yellow` 被拒绝、`init=350` 生成的装备最高紫色。再改为 `rare` 重试，确认数字命令最高发蓝装。在手动模式下对他人控制的世界随机机器人执行同样的命令，应拒绝并保留原角色数据。让自己的机器人随命令改变等级，检查下一次 AI 更新保留本次配装，升级广播和法术学习仍按原配置运行。
3. 把 `350`、`auto` 或拼错的品质写入品质配置，验证普通玩家手动初始化失败且角色原样保留，`init=auto` 继续按自身配置执行。再验证 GM 的手动命令和普通玩家的 `autogear`。
