# 谓词参考

适用于 Advancements 1.0.0。返回[接入指南](data-driven.md)或[触发器参考](triggers.md)。

谓词用于过滤某次游戏事件。字段位置由具体触发器决定；同名字段不一定使用相同类型，例如 `location` 触发器的 `player` 是实体条件数组，而 `placed_block` 的 `location` 是方块条件数组。

## 数值范围

```json
{
  "exact": 3,
  "at_least": { "min": 3 },
  "at_most": { "max": 10 },
  "between": { "min": 3, "max": 10 }
}
```

这些是范围写法对照，不是可直接附加到 criterion 的字段。所有边界均包含；整数条件填写整数。省略某一侧表示该侧不限，`{}` 表示不限制。不要写 `null` 或将数值写成字符串。

## 物品谓词 I

物品谓词是对象，同一对象内各条件同时满足。空对象 `{}` 匹配任何非空物品，不匹配空手。

```json
{
  "items": ["minecraft:diamond", { "id": "minecraft:diamond_sword", "aux": 0 }],
  "count": { "min": 1 },
  "components": { "minecraft:damage": 0 }
}
```

| 字段 | 类型 | 含义 |
| --- | --- | --- |
| `items` | 字符串、`{id, aux?}` 或这些值的数组 | 候选物品，任意一个匹配；aux 指定时额外按辅助值比较 |
| `count` | 整数范围 | 单个物品堆叠数量，不合计背包、不累计历史次数 |
| `components` | 对象 | 目前仅 `minecraft:damage`，值为精确整数损耗值，不是剩余耐久 |
| `predicates` | 对象 | 下述两个子谓词 |
| `advancements:ominous_banner` | 布尔值 | true 时要求物品 NBT 的 `Type` 为 1；请同时用 items 限定旗帜；false 不表示反选普通旗帜 |

`items` 中的多个候选是 OR。物品标签 `#...` 不会展开；名称按注册物品完整 ID 比较。

### 附魔子谓词

```json
{
  "items": "minecraft:diamond_pickaxe",
  "predicates": {
    "minecraft:enchantments": [
      { "enchantments": "minecraft:silk_touch", "levels": { "min": 1 } },
      { "enchantments": ["minecraft:unbreaking", "minecraft:mending"] }
    ]
  }
}
```

列表的每项都要满足；每项中的多个 enchantments 是任选一个。省略 enchantments 时，任意一种满足等级范围的附魔即可。等级需大于 0。只检查普通附魔，不支持 `minecraft:stored_enchantments`。

当前附魔名映射为（可带 `minecraft:`）：`protection`、`fire_protection`、`feather_falling`、`blast_protection`、`projectile_protection`、`thorns`、`respiration`、`depth_strider`、`aqua_affinity`、`sharpness`、`smite`、`bane_of_arthropods`、`knockback`、`fire_aspect`、`looting`、`efficiency`、`silk_touch`、`unbreaking`、`fortune`、`power`、`punch`、`flame`、`infinity`、`luck_of_the_sea`、`lure`、`frost_walker`、`mending`、`binding_curse`、`vanishing_curse`、`impaling`、`riptide`、`loyalty`、`channeling`、`multishot`、`piercing`、`quick_charge`、`soul_speed`、`swift_sneak`、`wind_burst`、`density`、`breach`、`lunge`。

唱片子谓词仅接受 `"minecraft:jukebox_playable": {}`，实际判断物品完整 ID 是否以 `minecraft:music_disc` 开头，不会读取自定义物品的完整唱片组件。

其他组件与子谓词，例如自定义 NBT、名称、lore、药水内容、染色、任意组件匹配，均未实现。

## 实体条件 E 与实体谓词

触发器的 `player`、`entity`、`villager` 等字段通常需要**数组 E**：

```json
[
  {
    "condition": "minecraft:entity_properties",
    "entity": "this",
    "predicate": {
      "minecraft:entity_type": "minecraft:zombie",
      "minecraft:flags": { "is_baby": false }
    }
  }
]
```

数组中的条件全部满足才算通过。`entity: "this"` 表示当前被这个字段判断的对象：在 `player` 字段里是玩家，在击杀触发器的 `entity` 字段里是受害者。省略 entity 默认也是 this；不支持 `killer` 等其他上下文名称。

**实体谓词本身**是上例 `predicate` 内的对象。嵌套的 `vehicle`、`passenger`、`looking_at`，以及伤害谓词的 `source_entity` / `direct_entity` 使用这个对象，不能再套 E 数组。

| 实体谓词键 | 值 | 说明 |
| --- | --- | --- |
| `minecraft:entity_type` | 字符串或字符串数组 | 按完整基岩实体 ID 比较，多个 ID 任选其一；不展开标签 |
| `minecraft:distance` | 距离谓词 D | 从触发玩家脚部到当前实体脚部的距离 |
| `minecraft:location` | 位置谓词 L | 当前实体脚部所在位置 |
| `minecraft:stepping_on` | 位置谓词 L | 脚下略偏下一格的中心位置 |
| `minecraft:equipment` | 槽位 → 物品谓词 I | 支持 head、chest、legs、feet、body、mainhand、offhand；多槽位全部满足 |
| `minecraft:flags` | 标志 → 布尔值 | 支持 is_baby、is_on_fire、is_sneaking、is_sprinting、is_swimming、is_on_ground |
| `minecraft:vehicle` | 实体谓词对象 | 当前实体必须有坐骑且坐骑匹配 |
| `minecraft:passenger` | 实体谓词对象 | 附近有至少一个实际骑在当前实体上的乘客匹配；以碰撞箱外扩 3 格搜寻，非任意远距离枚举 |
| `minecraft:type_specific/player` | `{"looking_at": 实体谓词}` | 当前实体必须是玩家；判断视线 100 格内首先命中的实体，并检查方块遮挡 |
| `minecraft:components` | 变种组件 → 整数 | 目前只接受键以 `/variant` 结尾，按 `Actor::getVariant()` 整数比较；一次只写一个变种条件 |

变种名称并不驱动不同组件的独立查询，不能据此假定支持任意 Java 实体组件。请结合实体类型并使用目标基岩实体实际的变种数值。

### 逻辑组合

E 的每个节点还支持 `minecraft:inverted`（term）、`minecraft:any_of` 和 `minecraft:all_of`（terms）：

```json
[
  {
    "condition": "minecraft:any_of",
    "terms": [
      {
        "condition": "minecraft:entity_properties",
        "predicate": { "minecraft:entity_type": "minecraft:zombie" }
      },
      {
        "condition": "minecraft:entity_properties",
        "predicate": { "minecraft:entity_type": "minecraft:skeleton" }
      }
    ]
  },
  {
    "condition": "minecraft:inverted",
    "term": {
      "condition": "minecraft:entity_properties",
      "predicate": { "minecraft:flags": { "is_baby": true } }
    }
  }
]
```

这表示僵尸或骷髅，并且不是幼年实体。`terms` 内填写条件节点对象，不是再次填写 E 数组。请提供非空 terms。

## 距离谓词 D

```json
{
  "x": { "max": 10 },
  "y": { "min": 7 },
  "horizontal": { "max": 20 },
  "absolute": { "max": 30 }
}
```

允许的键只有 `x`、`y`、`z`、`horizontal`、`absolute`，各值为数值或数值范围。轴距离使用两点坐标差的绝对值；horizontal 是 XZ 平面距离，absolute 是三维欧氏距离。因此 `y.min = 7` 本身不区分上升还是下降，方向由触发器的事件时机决定。单位为格，不是距离平方。

## 位置谓词 L

```json
{
  "dimension": "minecraft:overworld",
  "position": { "y": { "min": 64 } },
  "biomes": ["minecraft:plains"],
  "block": {
    "blocks": "minecraft:campfire",
    "state": { "extinguished": false }
  }
}
```

| 字段 | 类型 | 说明 |
| --- | --- | --- |
| `dimension` | 字符串 | overworld、nether、the_end，均使用 `minecraft:` 完整 ID；自定义维度尚无名称映射 |
| `position` | 对象 | x、y、z 各自为数值范围；未写轴不限 |
| `biomes` | 字符串或字符串数组 | 基岩群系注册名称，多个候选任选一个 |
| `structures` | 字符串或字符串数组 | 游戏生成器返回的结构名称，多个候选任选一个 |
| `smokey` | 布尔值 | 向下 5 格内点燃营火的近似烟气判断，考虑中途阻挡 |
| `block` | 对象 | `blocks` 为方块 ID 或 ID 数组，`state` 为状态条件对象 |

群系、结构、方块名比较时会去掉开头的 `minecraft:`；自定义命名空间不会被去掉。它们不会展开标签或替换 Java 名称。structures 应使用基岩生成器实际返回的名字；有疑问时结合 trace 中的“结构判定第一次返回”排查。

方块状态必须写基岩序列化状态名。state 的值可为字符串、整数、布尔值或数值范围，例如 `"respawn_anchor_charge": {"min": 1}`。不支持 Java 的通用 `waterlogged`；本模组额外支持 `"advancements:waterlogged": true` 或 false，检查该格第二层液体是否为水。

没有单独实现 `fluid`、光照、天空可见性等其他位置字段。实体位置取脚部位置；方块条件 location_check 使用方块中心加偏移，两者的坐标上下文不同。

## 方块条件 B

此类型也是数组，数组内全部节点同时满足。主要用于 `placed_block.location`、`item_used_on_block.location` 和 `allay_drop_item_on_block.location`。

```json
[
  {
    "condition": "minecraft:location_check",
    "offsetY": -1,
    "predicate": { "block": { "blocks": "minecraft:stone" } }
  },
  {
    "condition": "minecraft:match_tool",
    "predicate": { "items": "minecraft:diamond_pickaxe" }
  }
]
```

| condition | 字段 | 说明 |
| --- | --- | --- |
| `minecraft:location_check` | `predicate: L` 必填；offsetX、offsetY、offsetZ 可选整数，默认 0 | 在事件方块中心加偏移后判断位置 |
| `minecraft:block_state_property` | `block: 字符串`、`properties: 状态对象` | 等效当前格的 block / state 位置判断 |
| `minecraft:match_tool` | `predicate: I` | 判断事件提供的物品；不一定是玩家当前主手，详见各触发器 |
| `minecraft:inverted` | `term: 条件节点` | 取反 |
| `minecraft:any_of` | `terms: 非空条件节点数组` | 任意一个成立 |
| `minecraft:all_of` | `terms: 非空条件节点数组` | 全部成立 |

不支持外部战利品条件引用、随机条件、分数条件或任意 Java loot condition。

## 伤害来源谓词 S

用于击杀触发器的 `killing_blow`，以及伤害谓词 H 的 `type`：

```json
{
  "tags": [
    { "id": "minecraft:is_projectile", "expected": true },
    { "id": "minecraft:is_fire", "expected": false }
  ],
  "direct_entity": { "minecraft:entity_type": "minecraft:arrow" }
}
```

仅支持 `tags` 和 `direct_entity`。tags 是特殊的伤害类型映射，**不是通用数据包标签解析**；只接受 `minecraft:is_projectile`、`minecraft:is_explosion`、`minecraft:is_fire`、`minecraft:is_lightning`、`minecraft:mace_smash`。expected 默认 true，各项同时满足。

direct_entity 是实体谓词对象，判断直接造成伤害的实体，例如箭；不是 E 数组。未知伤害标签会导致条件编译失败。

## 伤害谓词 H

```json
{
  "dealt": { "min": 4 },
  "taken": { "min": 1 },
  "blocked": false,
  "source_entity": { "minecraft:entity_type": "minecraft:skeleton" },
  "type": { "tags": [{ "id": "minecraft:is_projectile" }] }
}
```

| 字段 | 类型 | 说明 |
| --- | --- | --- |
| `dealt` | 数值范围 | 挂钩收到的输入伤害值 |
| `taken` | 数值范围 | 实际扣除血量的差值 |
| `blocked` | 布尔值 | 是否由当前触发器认定为挡下；盾挡为近似判断 |
| `source_entity` | 实体谓词对象 | 伤害归属实体，例如射箭的骷髅，不是箭本身 |
| `type` | 伤害来源谓词 S | 标签及直接伤害实体 |

伤害数值为游戏生命值单位，通常 2 点为一颗心。`source_entity` 和 `direct_entity` 只有在相应事件能获取实体时才可匹配，不能通过空对象让不存在的来源变成存在。

## 通用边界

- 未填写的过滤项通常不限制；填写但格式错误通常导致 criterion 编译失败。请严格使用这里列出的类型，运行时不是完整的 JSON Schema 校验器。
- ID 多数在事件发生时比较，并不都在加载时验证是否已注册；拼错 ID 可能没有编译警告，却永远无法匹配。
- 条件与状态反映的是某次事件的观察值，不会补发历史事件，也不会自行执行奖励命令。
- `lightning_strike.lightning` 和 `fall_after_explosion.cause` 使用专用的受限数组，见[触发器参考](triggers.md)，不要套用全部 E 功能。
