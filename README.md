# Advancements · 进度

把 Java 版的进度系统带到 Minecraft 基岩版。包含 126 个进度、五个原版分页、进度树、完成提示、聊天播报和经验奖励，并支持其他模组通过 JSON 添加进度。

## 版本与运行环境

| 项目 | 当前发布版 |
| --- | --- |
| Advancements | 1.0.0 |
| Minecraft Bedrock | Windows x64，26.60.5 客户端（安装版本号 `1.26.60.05`） |
| LeviLamina | 客户端版 26.60.0；发布依赖范围为 `>=26.60.0 <26.70.0` |
| 使用场景 | 单人世界、由本机客户端主持的局域网世界 |

这是 LeviLamina 原生客户端模组。当前未发布 BDS 服务端版，也未实现远程客户端之间的完整进度界面同步。局域网访客可获得聊天播报和基岩原生完成提示；完整进度界面用于房主。

## 安装

1. 为对应游戏版本安装并启用客户端版 LeviLamina。
2. 从[发布页面](https://github.com/ShangguanXi/Advancements-ll-release/releases)下载 `Advancements-v1.0.0-LeviLamina-windows-26.60.zip`。
3. 解压，把整个 `Advancements` 文件夹放到该游戏安装目录的 `mods` 下，形成以下结构。
4. 完全退出游戏后重新启动，再进入世界。

```text
mods/
└─ Advancements/
   ├─ manifest.json
   ├─ Advancements.dll
   ├─ Advancements.pdb
   ├─ data/advancements/
   └─ resource_packs/Advancements/
```

资源包随模组自动加载，无需手动添加到世界资源包。保留发布包内的 PDB，便于出错时定位堆栈。

升级时退出游戏，替换发布包中的文件。保留已有 `config`；玩家进度位于世界目录中，不在模组安装目录里。

## 使用

- 默认按 **L** 打开或关闭进度界面，也可以点击暂停菜单中的“进度”。
- 可在原版键位设置中修改“进度”按键。
- 点击分页图标切换分页，按住鼠标左键拖动画布，悬停节点查看说明。
- 分页按 JE 的方式排列在窗口四边：上方 8 个、下方 8 个、左右各 5 个，共 26 个位置；悬停分页图标查看名称。
- 超过 26 个可见分页时，整个面板下方显示 `< 当前页/总页数 >`。点击左右箭头查看上一组或下一组；首尾箭头会禁用，每组会保留本次打开界面期间的选中分页及各分页画布位置。重新打开界面会定位到上次选中分页所在的组。
- 完成进度后，按该进度的设置显示提示、播报消息和发放经验。
- 中英文标题、描述随游戏语言显示。

玩家进度分别保存在 `<世界目录>/advancements/<玩家 UUID>.json`。备份世界时一并保留这个目录；更换世界不会继承另一个世界的进度。

## 管理命令

使用命令需要相应的管理员权限；本地世界通常需要开启作弊。以下示例中的 `@s` 表示执行命令的玩家。

```text
/advancement grant @s only minecraft:story/mine_diamond
/advancement revoke @s only minecraft:story/mine_diamond
/advancement grant @s everything
/advancement revoke @s everything
/advancement grant @s only <进度ID> <条件名>
/advancement grant @s from <进度ID>
/advancement grant @s through <进度ID>
/advancement grant @s until <进度ID>
```

`only` 只处理指定进度，可进一步指定一个条件；`from` 包含自己及后代；`until` 包含祖先及自己；`through` 同时包含祖先、自己和后代。以上范围也可用于 `revoke`。重新授予已经撤销的进度会重新走完成奖励和提示逻辑。

## 为其他模组添加进度

把 JSON 放进已被 LeviLamina 加载的模组的数据目录：

```text
mods/<你的模组>/data/<命名空间>/advancements/<路径>.json
```

例如 `data/demo/advancements/first_diamond.json` 会成为 `demo:first_diamond`。不需要调用 C++ 接口，现有触发器会根据游戏行为自动判断。

- [数据驱动接入指南](docs/data-driven.md)：目录、完整示例、字段、加载规则与排错。
- [触发器参考](docs/triggers.md)：51 种触发器的条件和实现限制。
- [谓词参考](docs/predicates.md)：物品、实体、位置、方块和伤害条件。
- [可复制示例](examples/README.md)：挂到现有 Minecraft 分页的一组进度。

从 1.0.0 起提供 C++ SDK（ABI v1）：可查询进度、授予／撤销条件、注册并发送自定义触发器。发布包包含公开头文件和导入库；见 [C++ API 接入指南](docs/cpp-api.md)与[完整示例](examples/cpp/README.md)。

## 已知边界

- 四边栏每组显示最多 **26 个可见分页**，通过面板下方的导航可以访问后续所有组。每个进度分页的网格容量仍为 **64 个节点、320 段连线**，请控制单个分页的规模。
- 数据格式参考 Java 版，但只支持文档列出的字段和谓词；不会在运行时转换 Java 版物品 ID、标签或配方。
- 部分行为采用基岩版适配或近似判断，例如引雷归属、悦灵投递和矛的连续命中。具体见触发器参考。
- 进度条件不等同于基岩平台成就，也不会解锁平台成就。

## 排错与反馈

界面没有出现时，先确认模组完整安装、对应客户端版 LeviLamina 已加载，并检查启动日志。暂停菜单有按钮但按键无效时，检查键位设置及 `config/probe.json` 中的 `registerKey`。

自定义进度无法完成时，查看日志中的“进度数据有问题”“条件暂不支持”和“能自动触发的条件”汇总。必要时在 `mods/Advancements/config/probe.json` 中设置 `"trace": true`，重启后复现；诊断记录位于 `mods/Advancements/probe.log`，每次启动会重写。完成排查后可关闭 trace。

反馈时附上游戏版本、LeviLamina 版本、模组版本、复现步骤、相关进度 JSON，以及日志或崩溃堆栈。

[更新记录](CHANGELOG.md)
