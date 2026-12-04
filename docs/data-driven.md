# 数据驱动接入指南

适用于 Advancements 1.0.0 / Minecraft Bedrock 26.60.5 / LeviLamina 客户端 26.60.0。本文描述当前实现，不代表完整支持 Java 版数据包规范。

配套文档：[触发器](triggers.md) · [谓词](predicates.md) · [示例](../examples/README.md) · [C++ API](cpp-api.md) · [发布说明](../README.md)。

## 1. 数据放在哪里

Advancements 启用时会遍历 LeviLamina 已登记的其他模组，并读取它们的 `getDataDir()`。默认目录结构是：

```text
mods/
└─ YourMod/
   ├─ manifest.json
   ├─ YourMod.dll
   ├─ data/
   │  └─ demo/
   │     └─ advancements/
   │        ├─ start.json
   │        └─ adventure/
   │           └─ first_diamond.json
   └─ resource_packs/     # 如有自定义图标、背景或翻译
```

这里的 YourMod 必须是已经登记、加载的 LeviLamina 模组。仅在 `mods` 下创建一个任意文件夹，或放入 Java 版 `pack.mcmeta`，不会自动登记成模组。本功能也不扫描世界的 Java 版 `datapacks` 目录。

命名规则：

- `data/demo/advancements/start.json` → `demo:start`。
- `data/demo/advancements/adventure/first_diamond.json` → `demo:adventure/first_diamond`。
- 命名空间只允许小写 `a-z`、数字、`_`、`.`、`-`，不能为空。
- 路径相对于 `advancements` 目录，去掉 `.json`，目录分隔符统一为 `/`。建议路径同样使用小写字母、数字、`_`、`.`、`-` 和 `/`。
- 文件采用 UTF-8、严格 JSON，不写注释或尾随逗号；扩展名使用小写 `.json`。

内置进度位于 `mods/Advancements/data/advancements/`，固定使用 `minecraft` 命名空间。不要把自定义内容直接改进内置文件，否则升级可能覆盖它。

## 2. 最小可用示例

在你的模组中创建 `data/demo/advancements/first_diamond.json`：

```json
{
  "parent": "minecraft:story/root",
  "display": {
    "icon": { "id": "minecraft:diamond" },
    "title": { "text": "第一颗钻石" },
    "description": { "text": "获得一颗钻石" },
    "frame": "task"
  },
  "criteria": {
    "has_diamond": {
      "trigger": "minecraft:inventory_changed",
      "conditions": {
        "items": [
          { "items": "minecraft:diamond", "count": { "min": 1 } }
        ]
      }
    }
  },
  "rewards": { "experience": 10 }
}
```

完全重启游戏，进入世界，在背包发生物品变化时满足条件即可完成。它会接在内置 Minecraft 分页的根进度下面。若背包里原本就有钻石，移动或重新获取钻石以产生背包变化事件；加载定义并不等于主动扫描所有条件。

调试命令：

```text
/advancement grant @s only demo:first_diamond
/advancement revoke @s only demo:first_diamond
/advancement grant @s only demo:first_diamond has_diamond
```

命令授予可以验证定义、显示和奖励链路，不能证明自动触发条件写对了。撤销后应再通过实际游戏行为验证。

## 3. 进度对象

| 字段 | 类型 | 必填 / 默认 | 说明 |
| --- | --- | --- | --- |
| `parent` | 字符串 | 可选 | 完整父进度 ID，可跨命名空间；省略表示根进度 |
| `display` | 对象 | 可选 | 图标、标题和显示行为；省略时不绘制该节点 |
| `criteria` | 非空对象 | 必填 | 键是条件名，值是触发器定义 |
| `requirements` | 二维字符串数组 | 默认全部条件都需要 | 外层各组为 AND，内层各条件为 OR |
| `rewards` | 对象 | 可选 | 当前只处理 `experience` 整数 |

没有 `format_version`、`pack_format` 或文件内 `id` 字段；ID 来自目录和文件名。不要依赖未知字段被忽略：顶层和显示对象并非严格 schema 校验，拼错字段有时只会退回默认值；触发器和谓词中的未知字段通常会导致该条件编译失败。

父进度必须存在。父节点缺失的进度及其后代会被移除并记录错误。请使用无环的父子树。父子关系用于分组、布局和可见性，**不要求先完成父进度才会判断子进度条件**。

### display

| 字段 | 类型 | 默认 | 说明 |
| --- | --- | --- | --- |
| `icon` | 对象 | 必填 | `id` 为已注册的基岩物品 ID，`aux` 为可选整数，默认 0 |
| `title` | 文本 | 必填 | 标题，支持形式见下文 |
| `description` | 文本 | 必填 | 描述，支持形式见下文 |
| `frame` | 字符串 | `task` | 仅 `task`、`goal`、`challenge` |
| `background` | 字符串 | 内置石质背景 | 根进度的背景纹理路径；子节点设置不改变分页背景 |
| `show_toast` | 布尔值 | `true` | 完成时显示提示并走对应提示音逻辑 |
| `announce_to_chat` | 布尔值 | `true` | 完成时向世界内玩家聊天播报 |
| `hidden` | 布尔值 | `false` | 按进度树可见性规则隐藏未完成节点，不是禁用条件 |

文本支持以下三种形式：

```json
{
  "literal_string": "直接文字",
  "literal_component": { "text": "直接文字" },
  "translated_component": { "translate": "advancements.demo.first_diamond.title" }
}
```

上面是三种文本值的对照，不是进度字段。暂不支持完整 Java 文本组件的数组拼接、`extra`、`with` 参数及样式对象。翻译键必须由实际加载的基岩资源包提供，例如 `texts/zh_CN.lang` 中：

```text
advancements.demo.first_diamond.title=第一颗钻石
advancements.demo.first_diamond.description=获得一颗钻石
```

图标用物品 ID，不是 PNG 路径。背景才使用纹理路径，例如 `textures/ui/advancements/backgrounds/stone_tiled`，不带 `.png`；自定义背景必须随资源包提供。界面把背景按 256×768 逻辑尺寸循环绘制；如要保留小纹理的原始花纹比例，请先自行预拼成该尺寸。

### criteria 与 requirements

```json
{
  "criteria": {
    "eat_apple": {
      "trigger": "minecraft:consume_item",
      "conditions": { "item": { "items": "minecraft:apple" } }
    },
    "eat_bread": {
      "trigger": "minecraft:consume_item",
      "conditions": { "item": { "items": "minecraft:bread" } }
    }
  },
  "requirements": [["eat_apple", "eat_bread"]]
}
```

这是省略了显示字段的有效逻辑进度：吃苹果或面包，任意一项即可完成。改为 `[["eat_apple"], ["eat_bread"]]` 则要求两项都完成；省略 `requirements` 也要求两项都完成。条件可在不同时间完成并持久保存。

每组必须非空，只引用 `criteria` 中实际存在的名字。建议明确覆盖全部条件，避免未参与完成判定的条件给维护带来歧义。更改条件名会影响旧存档中按名字保存的完成记录。

每条 criterion 必须包含完整的 `trigger` ID。`conditions` 省略时等同 `{}`，但各触发器的实际事件来源和限制仍然适用。支持列表见[触发器参考](triggers.md)。

### rewards

只支持 `{"experience": 10}` 这样的正整数经验奖励，数值是经验点数，不是等级。`loot`、`recipes`、`function`、执行命令或自定义奖励回调没有实现。未配置或值不大于 0 时不发放经验。

奖励在整个进度从未完成变为完成时发放，不是每个 criterion 各发一次。撤销不会收回已发的经验；撤销后再次完成会再次发奖。读入已完成存档不会重新发奖。

## 4. ID、标签和 Java 版兼容范围

- 直接使用游戏中已注册的基岩版物品、方块、实体和配方 ID。自定义模组 ID 也必须能被相应游戏行为和谓词实际识别。
- 运行时不会执行 `tools/gen_advancements.py`，不会自动把 Java ID 换成基岩 ID。
- 不解析外部标签、`#minecraft:...`、Java 数据包谓词文件或战利品条件引用；需要把候选 ID 展开成文档支持的列表。
- 格式采用本项目使用的新版 Java 组件式实体谓词，例如 `minecraft:entity_type`；旧式 `{"type":"minecraft:zombie"}` 不能直接替代。
- 常见差异：村民使用 `minecraft:villager_v2`；下界维度用 `minecraft:nether`；效果名称使用本模组的映射表，例如 `village_hero`，不是 Java 的 `hero_of_the_village`。
- `minecraft:impossible` 没有注册自动触发实现。可以用它定义仅由 `/advancement` 或 C++ API 的 `award` 授予的条件，但加载汇总会把它计为未实现触发器；它不是公开的 C++ 回调入口。

## 5. 加载、重复 ID 和更新

1. 先加载 Advancements 自带的 `minecraft` 进度。
2. 按其他模组名称排序，再按命名空间和文件路径排序加载。
3. 重复进度 ID 记录警告，保留先加载的定义；后来的内容不会合并，也不会覆盖内置进度。
4. 建立进度树并编译条件。未知的 `minecraft:` 触发器或谓词不受支持的 criterion 不登记自动监听；有效的其他条件仍可工作。合法非 `minecraft` 自定义触发器的对象条件保留休眠监听，等待 [C++ API](cpp-api.md) 的提供方注册和发送事件。

使用自己模组的命名空间，避免覆盖关系。修改 JSON 后完全重启游戏；当前没有进度数据热重载命令，退出世界再进入也不会重新读取定义文件。

保持进度 ID 和条件名稳定有利于兼容已有存档。玩家数据按世界、UUID、进度 ID、条件名保存；改名不是自动迁移。

## 6. 界面与使用范围

当前界面每组按 JE 的方式沿四边布置分页：上方 8 个、下方 8 个、左侧 5 个、右侧 5 个，共 26 个可点击位置。创建带 display、没有 parent 的根进度即可建立独立分页；已有可见的五个内置分页优先，其余可见根按 ID 排序，再每 26 个分为一组。悬停分页可查看名称，窗口标题随选中分页切换。

超过 26 个可见根时，整个面板下方自动显示上一页 `<`、当前组／总组数和下一页 `>`，与底边分页图标分开；所有根都保留，不再截断为前 26 个。第一页不能再向前，最后一页不能再向后，不循环跳转。首次进入一组默认选中其第一个分页；本次打开界面期间返回该组会恢复之前选中的根和画布滚动位置。关闭后重新打开会根据上次选中的根 ID 定位到所在组。

例如 27 个可见根分为 2 组（26 + 1），52 个分为 2 组（26 + 26），53 个分为 3 组（26 + 26 + 1）。不超过 26 个时隐藏组导航。翻组只更换当前界面数据，不重建屏幕。

每个进度分页的固定网格容量仍为 64 个节点、320 段连线，容量包含该页的内置内容，超出时无法完整呈现。可见性会随完成状态变化，不保证新加节点立即出现；`hidden: true` 的节点尤其如此。自定义根可以复用已加载的内置背景，或随资源包提供自己的背景。

完整进度界面和本地消息同步面向客户端房主；当前没有跨远程客户端同步自定义进度树的公开网络协议，C++ 接口见 [SDK 文档](cpp-api.md)。

## 7. 排错顺序

| 现象 | 先检查 |
| --- | --- |
| 没有“模组 … 带了进度 … 个”日志 | 模组是否已登记、是否在启用时可见，路径是否为 `data/<命名空间>/advancements` |
| “进度数据有问题” | JSON 语法、命名空间、显示必填项、父 ID、重复 ID、requirements 引用 |
| “条件暂不支持” | 按[触发器](triggers.md)和[谓词](predicates.md)逐项核对字段与类型 |
| 已加载但不显示 | 可见性、父节点、`display`、是否位于其他分页组，以及单个分页的网格容量 |
| 命令能授予，游戏行为不触发 | ID 是否为基岩 ID、是否发生了对应事件、该触发器的实现范围和近似限制 |
| 更新数据后仍旧行为 | 完全退出并重启游戏 |
| 耐久条件没有触发 | 使用生存模式；创造模式不掉耐久 |

在 `mods/Advancements/config/probe.json` 中开启 `trace`，重启后复现，再检查 `mods/Advancements/probe.log`。启动日志只展示前 20 条“条件暂不支持”详情，剩余数量会汇总；逐批修正后重启可继续定位。

## 8. 可复制示例

[examples/data/demo/advancements](../examples/data/demo/advancements/) 包含入门分支、钻石收集、击杀僵尸、到达下界和独立分页五个 JSON。把其中的 `data/demo` 合并到你自己的模组数据目录，不要直接覆盖 Advancements 自带的 `data/advancements`。
