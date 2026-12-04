# 触发器参考

适用于 Advancements 1.0.0。返回[接入指南](data-driven.md)，条件类型见[谓词参考](predicates.md)。

## 读表方式

下表完整列出当前内置的 51 种触发器。表内 ID 省略 `minecraft:` 前缀，实际 JSON 必须补上。例如 `inventory_changed` 写成 `"trigger": "minecraft:inventory_changed"`。

表中“条件”是 `conditions` 对象允许的字段；**没有列出的字段不受支持**。除 `player_generates_container_loot.loot_table` 外，下表字段均可省略；省略表示不加该项过滤，而不是跳过对事件本身的要求。

类型缩写：

| 记号 | 类型 |
| --- | --- |
| `I` | 物品谓词对象 |
| `E` | 实体条件数组；`player` 也使用这种数组，判断对象为玩家 |
| `B` | 方块条件数组 |
| `L` | 位置谓词对象 |
| `D` | 距离谓词对象 |
| `H` | 伤害谓词对象 |
| `S` | 伤害来源谓词对象 |
| `R` | 整数范围：整数或 `{"min": ..., "max": ...}`，含边界 |
| `[]` | 该类型的数组，如 `I[]` 为多个物品谓词 |

`E[]` 是“实体条件数组的数组”。例如 `victims` 中的每一项，本身又是一组 `entity_properties` 条件，而不是直接填写实体 ID。

## 全部触发器

| ID（补 `minecraft:`） | conditions 字段 | 触发时机与边界 |
| --- | --- | --- |
| `allay_drop_item_on_block` | `location: B`、`player: E` | 悦灵投出物品，在附近 2 格找音符盒，归给悦灵主人；近似投递判断。`match_tool` 看送出的物品 |
| `avoid_vibration` | `player: E` | 在振动监听半径内，潜行玩家发出被忽略的移动、落地、射击、游泳、使用物品等事件；悦灵监听不算 |
| `bee_nest_destroyed` | `block: 字符串`、`item: I`、`num_bees_inside: R`、`player: E` | 玩家破坏蜂巢或蜂箱；工具和蜜蜂数量取破坏前；创造模式不算 |
| `bred_animals` | `parent: E`、`partner: E`、`child: E`、`player: E` | 繁殖出幼崽；父母条件允许交换配对，玩家取求爱来源；下蛋动物不保证有可匹配的幼崽实体 |
| `brewed_potion` | 无，只能空对象或省略 | 从酿造台成品格成功取出药水；不支持 `potion` 或 `player` |
| `changed_dimension` | `from: 字符串`、`to: 字符串`、`player: E` | 玩家切换维度；使用 `minecraft:overworld`、`minecraft:nether`、`minecraft:the_end` |
| `channeled_lightning` | `victims: E[]`、`player: E` | 三叉戟命中后 3 秒、附近 4 格的雷击归给该玩家；每次仅匹配一个被劈实体，victims 多于一项不会满足；归属为近似判断 |
| `construct_beacon` | `level: R`、`player: E` | 信标从未激活变成激活，发给附近玩家；已激活后继续加高层数不触发 |
| `consume_item` | `item: I`、`player: E` | 吃喝完成，判断消耗前物品；弓、弩、望远镜等非吃喝用途被排除 |
| `crafter_recipe_crafted` | `recipe_id: 字符串`、`player: E` | 合成器产出物品，发给 17 格内玩家；这里 `recipe_id` 实际比较成品 ID，不支持 `ingredients` |
| `cured_zombie_villager` | `player: E` | 玩家喂金苹果成功后跟踪僵尸村民消失、原地出现村民；不支持 `zombie` / `villager` 过滤 |
| `effects_changed` | `effects: 对象`、`source: E`、`player: E` | 轮询效果是否存在的变化；详见下文，不支持等级、时长过滤 |
| `enchanted_item` | `item: I`、`player: E` | 附魔台附魔；不支持花费等级 `levels` |
| `enter_block` | `block: 字符串` | 当前仅末地折跃门接触事件，使用 `minecraft:end_gateway`；不支持通用任意方块接触、状态或 `player` |
| `entity_hurt_player` | `damage: H`、`player: E` | 玩家受伤，包括盾挡；`blocked` 由受伤前举盾且未掉血近似判断 |
| `entity_killed_player` | `entity: E`、`killing_blow: S`、`player: E` | 玩家被实体杀死；`entity` 是凶手，不包含无实体来源的环境死亡 |
| `fall_after_explosion` | `start_position: L`、`distance: D`、`cause: 特殊数组`、`player: E` | 爆炸冲击后开始下落；冲击记录最多保留 5 秒；`cause` 仅比较实体类型 |
| `fall_from_height` | `start_position: L`、`distance: D`、`player: E` | 下落结束且玩家存活；起点到结束点距离，含水中、开始飞行等结束情况；不是伤害值判断 |
| `filled_bucket` | `item: I`、`player: E` | 装液体或收集鱼、美西螈、蝌蚪后，比较背包新增的成品桶；牛奶桶不算 |
| `fishing_rod_hooked` | `rod: I`、`item: I`、`player: E` | 收竿时比较鱼钩附近新增掉落物；`item` 任意一件满足即可；不支持 `entity` |
| `hero_of_the_village` | `player: E` | 玩家刚获得村庄英雄效果；用效果新增近似袭击胜利 |
| `inventory_changed` | `items: I[]`、`player: E` | 背包物品变化；单谓词只看变化物品，多谓词扫描背包，各项都要匹配；不支持 `slots` |
| `item_durability_changed` | `item: I`、`player: E` | 每 tick 检查双手与护甲，同一物品损耗值变大才算；不含修复，不支持 `durability` / `delta` |
| `item_used_on_block` | `location: B`、`player: E` | 对方块使用物品成功；位置判断使用后的方块，`match_tool` 使用操作前物品 |
| `kill_mob_near_sculk_catalyst` | `entity: E`、`player: E` | 击杀点 8 格球形范围内有幽匿催发体；`entity` 是被杀实体 |
| `killed_by_arrow` | `fired_from_weapon: I`、`victims: E[]`、`unique_entity_types: R`、`player: E` | 按同一弹射物累计击杀；多项 victims 分别匹配不同受害者；武器记录主要来自弩的射击链路 |
| `levitation` | `distance: D`、`duration: R`、`player: E` | 飘浮期间每 tick 判断；距离从开始飘浮处算，duration 单位为 tick |
| `lightning_strike` | `lightning: 特殊数组`、`bystander: E`、`player: E` | 当前只监听避雷针被劈，不是任意自然闪电；点燃方块数按 0，详见下文 |
| `location` | `player: E` | 每 20 tick 检查一次玩家；位置、群系等须放进玩家实体谓词，不能直接写在 conditions 下 |
| `nether_travel` | `distance: D`、`player: E` | 从下界返回主世界，比较进入下界前和返回后的两个主世界位置；不支持 `start_position` |
| `placed_block` | `location: B`、`player: E` | 玩家放置方块；`match_tool` 取主手物品的当前值，不保证保留已消耗前的放置物品 |
| `player_generates_container_loot` | **`loot_table: 字符串` 必填** | 玩家开启尚未生成战利品的容器；只支持此字段，填写基岩路径，不支持 `player` |
| `player_hurt_entity` | `entity: E`、`damage: H`、`player: E` | 玩家伤害实体；`entity` 是受害者 |
| `player_interacted_with_entity` | `item: I`、`entity: E`、`player: E` | 实体交互成功；item 取实际交互手的操作前物品；对方副手改变也视为成功，以适配猪灵 |
| `player_killed_entity` | `entity: E`、`killing_blow: S`、`player: E` | 玩家击杀实体；entity 是受害者 |
| `player_sheared_equipment` | `item: I`、`entity: E`、`player: E` | 用剪刀交互后，实体 body 装备从有变无；item 判断被剪下的装备，不是剪刀 |
| `recipe_crafted` | `recipe_id: 字符串`、`ingredients: I[]`、`player: E` | 玩家成功取走合成结果；每条材料谓词匹配不同材料记录；支持范围及特殊 ID 见下文 |
| `ride_entity_in_lava` | `distance: D`、`player: E` | 骑乘坐骑在岩浆中移动，起点取本次进入岩浆位置；脚下方块近似检测；不支持 `start_position` |
| `shot_crossbow` | `item: I`、`player: E` | 弩真正发射时触发，装填不算；item 是发射的弩 |
| `slept_in_bed` | `player: E` | 成功开始在床上睡觉 |
| `slide_down_block` | `block: 字符串`、`player: E` | 当前只监听蜂蜜块滑落，使用 `minecraft:honey_block` |
| `spear_mobs` | `count: R`、`player: E` | 主手拿矛近战伤害的不同生物数；相邻命中间隔不超过 1 秒视为同次，近似刺击 |
| `started_riding` | `player: E` | 玩家成功开始骑乘；坐骑条件写进玩家的 `minecraft:vehicle` |
| `summoned_entity` | `entity: E`、`player: E` | 搭建铁傀儡、雪傀儡、凋灵或复活末影龙，按对应附近范围归给玩家；不是通用 `/summon` 监听 |
| `tame_animal` | `entity: E`、`player: E` | 动物驯服，包括猫狗鹦鹉和马类；entity 是被驯服实体 |
| `target_hit` | `signal_strength: R`、`projectile: E`、`player: E` | 弹射物命中标靶，信号按命中点计算；内置“正中靶心”数据放宽到至少 10，可自行要求 15 |
| `thrown_item_picked_up_by_entity` | `item: I`、`entity: E`、`player: E` | 玩家投出的物品被实体拾取；entity 是拾取者 |
| `thrown_item_picked_up_by_player` | `item: I`、`entity: E`、`player: E` | 玩家拾取有投掷来源记录的物品；entity 是投出者，来源实体必须仍能找到 |
| `used_totem` | `item: I`、`player: E` | 成功消耗不死图腾；不是仅持有图腾 |
| `using_item` | `item: I`、`player: E` | 每 tick 检查正在使用的物品；望远镜可结合玩家 `looking_at` |
| `villager_trade` | `villager: E`、`player: E` | 村民交易通知；玩家来源有最近玩家回退判断；不支持交易成品 `item` |

## 容易混淆的行为

### 背包数量不是历史累计

```json
{
  "trigger": "minecraft:inventory_changed",
  "conditions": {
    "items": [{ "items": "minecraft:diamond", "count": { "min": 16 } }]
  }
}
```

表示匹配物品堆叠至少 16 个，不表示累计获得过 16 颗，也不跨多个槽位合计数量。单个 items 谓词只判断此次变化的物品。若有多个 items 谓词，每项都必须在背包中找到匹配物品；同一物品堆叠可能满足多个谓词，不应借此统计不同堆叠数量。

criteria 本身只有完成或未完成，不会自动累计事件次数。需要“做 10 次某操作”时，不能只添加 `count: 10`；除非该触发器明确支持 count，否则会编译失败。

### 位置触发器的正确嵌套

```json
{
  "trigger": "minecraft:location",
  "conditions": {
    "player": [
      {
        "condition": "minecraft:entity_properties",
        "entity": "this",
        "predicate": {
          "minecraft:location": {
            "dimension": "minecraft:nether",
            "position": { "y": { "min": 64 } }
          }
        }
      }
    ]
  }
}
```

这表示玩家位于下界且脚部高度至少 64；`conditions.location` 不是此触发器支持的字段。

### 效果变化

```json
{
  "trigger": "minecraft:effects_changed",
  "conditions": {
    "effects": {
      "minecraft:speed": {},
      "minecraft:regeneration": {}
    }
  }
}
```

要求判断时这两种效果都存在。每个效果值只能是空对象 `{}`。轮询主要比较效果存在与否，不会因为已有同种效果刷新持续时间或等级就一定触发。带 `source` 的条件目前只有“美西螈帮助战斗后给玩家增益”这条来源链路。

接受的效果名（可带 `minecraft:`）为：`speed`、`slowness`、`haste`、`mining_fatigue`、`strength`、`instant_health`、`instant_damage`、`jump_boost`、`nausea`、`regeneration`、`resistance`、`fire_resistance`、`water_breathing`、`invisibility`、`blindness`、`night_vision`、`hunger`、`weakness`、`poison`、`wither`、`health_boost`、`absorption`、`saturation`、`levitation`、`fatal_poison`、`conduit_power`、`slow_falling`、`bad_omen`、`village_hero`、`darkness`、`trial_omen`、`wind_charged`、`weaving`、`oozing`、`infested`、`raid_omen`、`breath_of_the_nautilus`。瞬时效果可能无法由每 tick 轮询捕获，不能只凭名称存在于映射表就保证可稳定观测。

### 合成和战利品 ID

`recipe_crafted` 监听工作台／普通合成请求及锻造台的成功结果，不包含熔炉、酿造等所有加工站。锻造纹饰使用 `minecraft:smithing_armor_trim`，其他锻造使用 `minecraft:smithing_transform`，饰纹陶罐使用 `advancements:decorated_pot`，其余按游戏配方 ID。

`crafter_recipe_crafted` 的 recipe_id 当前取**成品物品 ID**，例如 `minecraft:crafter`，与玩家合成触发器不同。

`player_generates_container_loot` 比较基岩战利品路径，例如 `loot_tables/chests/nether_bridge`，可省略 `.json`；不能写 Java 的 `minecraft:chests/nether_bridge`。已经生成过战利品的箱子再次打开不会重新触发生成事件。

### 爆炸来源 cause

只支持 `entity_properties` 列表里的实体类型，不支持距离、装备、flags 等其他来源谓词：

```json
{
  "trigger": "minecraft:fall_after_explosion",
  "conditions": {
    "cause": [
      {
        "condition": "minecraft:entity_properties",
        "entity": "this",
        "predicate": { "minecraft:entity_type": "minecraft:wind_charge_projectile" }
      }
    ],
    "distance": { "y": { "min": 7 } }
  }
}
```

上例 ID 应以目标游戏实际产生的来源为准；不要把条件改成任何 Java 版同名实体就假定会匹配。distance 比较冲击点和开始下落处，不是最后落地处。

### 闪电 lightning

此字段是专用实体条件数组，只接受 `minecraft:entity_properties`，其中 predicate 只接受 `minecraft:distance` 和 `minecraft:type_specific/lightning.blocks_set_on_fire`：

```json
{
  "trigger": "minecraft:lightning_strike",
  "conditions": {
    "lightning": [
      {
        "condition": "minecraft:entity_properties",
        "entity": "this",
        "predicate": {
          "minecraft:distance": { "absolute": { "max": 30 } },
          "minecraft:type_specific/lightning": { "blocks_set_on_fire": 0 }
        }
      }
    ]
  }
}
```

只在避雷针被劈时检查，点燃数固定为 0。玩家需在同维度、闪电位置 256 格内；bystander 从附近非玩家存活实体中筛选。不要把 lightning 当成通用 `E` 使用 `any_of` 或其他实体属性。

## 不受支持的触发器

例如 `minecraft:tick`、`minecraft:impossible`、`minecraft:recipe_unlocked` 等都不在本版本的自动注册表内。未知 `minecraft:` ID 不会获得自动监听，但定义可被加载，且仍可通过 `/advancement` 或 C++ API 的 `award` 管理。合法非 `minecraft` 自定义触发器可通过 [C++ API](cpp-api.md) 注册并发送事件；`conditions` 的校验与匹配由提供方负责。
