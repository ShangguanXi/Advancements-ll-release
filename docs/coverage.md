# 进度覆盖率报告

由 `tools/gen_advancements.py` 生成(2026-11-06,JE 基线 `26.3-snapshot-3.jar`)。

- **数据**:完整 = id 全部对上;改编 = 条件按基岩改写过、或去掉了基岩没有的部分;跳过 = 基岩里做不到,这条条件已从数据里去掉。
- **实现**:`src/server/triggers/` 里有这个触发器的实现就算已实现。

## 汇总

| 分页 | 进度 | 条件 | 完整 | 改编 | 跳过 | 已实现 |
|---|---|---|---|---|---|---|
| story | 16 | 22 | 22 | 0 | 0 | 22 |
| nether | 23 | 31 | 30 | 1 | 0 | 31 |
| end | 9 | 9 | 9 | 0 | 0 | 9 |
| adventure | 47 | 216 | 184 | 32 | 0 | 216 |
| husbandry | 31 | 129 | 127 | 2 | 0 | 129 |
| **合计** | 126 | 407 | 372 | 35 | 0 | 407 |

## 触发器

| 触发器 | 级 | 条件 | 其中跳过 | 实现 |
|---|---|---|---|---|
| player_killed_entity | A | 89 |  | ✔ |
| location | A | 67 |  | ✔ |
| changed_dimension | A | 4 |  | ✔ |
| construct_beacon | A | 2 |  | ✔ |
| enchanted_item | A | 1 |  | ✔ |
| enter_block | A | 1 |  | ✔ |
| entity_killed_player | A | 1 |  | ✔ |
| levitation | A | 1 |  | ✔ |
| nether_travel | A | 1 |  | ✔ |
| shot_crossbow | A | 1 |  | ✔ |
| slept_in_bed | A | 1 |  | ✔ |
| slide_down_block | A | 1 |  | ✔ |
| started_riding | A | 1 |  | ✔ |
| target_hit | A | 1 |  | ✔ |
| consume_item | B | 41 |  | ✔ |
| inventory_changed | B | 28 |  | ✔ |
| bred_animals | B | 27 |  | ✔ |
| recipe_crafted | B | 27 |  | ✔ |
| tame_animal | B | 21 |  | ✔ |
| placed_block | B | 15 |  | ✔ |
| item_used_on_block | B | 10 |  | ✔ |
| player_generates_container_loot | B | 10 |  | ✔ |
| player_interacted_with_entity | B | 8 |  | ✔ |
| filled_bucket | B | 6 |  | ✔ |
| fishing_rod_hooked | B | 4 |  | ✔ |
| effects_changed | B | 3 |  | ✔ |
| player_hurt_entity | B | 3 |  | ✔ |
| summoned_entity | B | 3 |  | ✔ |
| using_item | B | 3 |  | ✔ |
| villager_trade | B | 2 |  | ✔ |
| bee_nest_destroyed | B | 1 |  | ✔ |
| brewed_potion | B | 1 |  | ✔ |
| crafter_recipe_crafted | B | 1 |  | ✔ |
| fall_from_height | B | 1 |  | ✔ |
| hero_of_the_village | B | 1 |  | ✔ |
| item_durability_changed | B | 1 |  | ✔ |
| player_sheared_equipment | B | 1 |  | ✔ |
| ride_entity_in_lava | B | 1 |  | ✔ |
| spear_mobs | B | 1 |  | ✔ |
| used_totem | B | 1 |  | ✔ |
| killed_by_arrow | C | 3 |  | ✔ |
| thrown_item_picked_up_by_entity | C | 2 |  | ✔ |
| allay_drop_item_on_block | C | 1 |  | ✔ |
| avoid_vibration | C | 1 |  | ✔ |
| channeled_lightning | C | 1 |  | ✔ |
| cured_zombie_villager | C | 1 |  | ✔ |
| entity_hurt_player | C | 1 |  | ✔ |
| fall_after_explosion | C | 1 |  | ✔ |
| kill_mob_near_sculk_catalyst | C | 1 |  | ✔ |
| lightning_strike | C | 1 |  | ✔ |
| thrown_item_picked_up_by_player | C | 1 |  | ✔ |

## 需要注意的条件

改编和跳过的条件,按进度列出。

| 进度 | 条件 | 触发器 | 数据 | 说明 |
|---|---|---|---|---|
| 正中靶心<br>`adventure/bullseye` | bullseye | target_hit | 改编 | 按用户要求放宽:信号强度 10 以上就算(JE 要正中靶心,强度 15) |
| 精修细补<br>`adventure/craft_decorated_pot_using_only_sherds` | pot_crafted_using_only_sherds | recipe_crafted | 改编 | 基岩的饰纹陶罐不是普通配方,运行时按合成出的陶罐和材料判断 |
| 移心接木<br>`adventure/heart_transplanter` | place_pale_oak_log | placed_block | 完整 | 状态 axis 换成基岩的 pillar_axis |
| 知识就是力量<br>`adventure/read_power_of_chiseled_bookshelf` | chiseled_bookshelf | placed_block | 改编 | 状态 facing 换成基岩的 minecraft:cardinal_direction；比较器朝向在基岩是 cardinal_direction,方向语义要实机核对 |
| 知识就是力量<br>`adventure/read_power_of_chiseled_bookshelf` | comparator | placed_block | 改编 | 状态 facing 换成基岩的 minecraft:cardinal_direction；比较器朝向在基岩是 cardinal_direction,方向语义要实机核对 |
| 探古寻源<br>`adventure/salvage_sherd` | desert_pyramid | player_generates_container_loot | 完整 | 战利品表换成基岩的 loot_tables/entities/desert_pyramid_brushable_block |
| 探古寻源<br>`adventure/salvage_sherd` | desert_well | player_generates_container_loot | 完整 | 战利品表换成基岩的 loot_tables/entities/desert_well_brushable_block |
| 探古寻源<br>`adventure/salvage_sherd` | ocean_ruin_cold | player_generates_container_loot | 完整 | 战利品表换成基岩的 loot_tables/entities/cold_ocean_ruins_brushable_block |
| 探古寻源<br>`adventure/salvage_sherd` | ocean_ruin_warm | player_generates_container_loot | 完整 | 战利品表换成基岩的 loot_tables/entities/warm_ocean_ruins_brushable_block |
| 探古寻源<br>`adventure/salvage_sherd` | trail_ruins_common | player_generates_container_loot | 完整 | 战利品表换成基岩的 loot_tables/entities/trail_ruins_brushable_block_common |
| 探古寻源<br>`adventure/salvage_sherd` | trail_ruins_rare | player_generates_container_loot | 完整 | 战利品表换成基岩的 loot_tables/entities/trail_ruins_brushable_block_rare |
| 瞄准目标<br>`adventure/shoot_arrow` | shot_arrow | player_hurt_entity | 改编 | 基岩没有 spectral_arrow |
| 匠心独具<br>`adventure/trim_with_all_exclusive_armor_patterns` | armor_trimmed_minecraft:rib_armor_trim_smithing_template_smithing_trim | recipe_crafted | 改编 | 基岩的盔甲纹饰只有一个通用配方,改按锻造用的纹饰模板判断 |
| 匠心独具<br>`adventure/trim_with_all_exclusive_armor_patterns` | armor_trimmed_minecraft:silence_armor_trim_smithing_template_smithing_trim | recipe_crafted | 改编 | 基岩的盔甲纹饰只有一个通用配方,改按锻造用的纹饰模板判断 |
| 匠心独具<br>`adventure/trim_with_all_exclusive_armor_patterns` | armor_trimmed_minecraft:snout_armor_trim_smithing_template_smithing_trim | recipe_crafted | 改编 | 基岩的盔甲纹饰只有一个通用配方,改按锻造用的纹饰模板判断 |
| 匠心独具<br>`adventure/trim_with_all_exclusive_armor_patterns` | armor_trimmed_minecraft:spire_armor_trim_smithing_template_smithing_trim | recipe_crafted | 改编 | 基岩的盔甲纹饰只有一个通用配方,改按锻造用的纹饰模板判断 |
| 匠心独具<br>`adventure/trim_with_all_exclusive_armor_patterns` | armor_trimmed_minecraft:tide_armor_trim_smithing_template_smithing_trim | recipe_crafted | 改编 | 基岩的盔甲纹饰只有一个通用配方,改按锻造用的纹饰模板判断 |
| 匠心独具<br>`adventure/trim_with_all_exclusive_armor_patterns` | armor_trimmed_minecraft:vex_armor_trim_smithing_template_smithing_trim | recipe_crafted | 改编 | 基岩的盔甲纹饰只有一个通用配方,改按锻造用的纹饰模板判断 |
| 匠心独具<br>`adventure/trim_with_all_exclusive_armor_patterns` | armor_trimmed_minecraft:ward_armor_trim_smithing_template_smithing_trim | recipe_crafted | 改编 | 基岩的盔甲纹饰只有一个通用配方,改按锻造用的纹饰模板判断 |
| 匠心独具<br>`adventure/trim_with_all_exclusive_armor_patterns` | armor_trimmed_minecraft:wayfinder_armor_trim_smithing_template_smithing_trim | recipe_crafted | 改编 | 基岩的盔甲纹饰只有一个通用配方,改按锻造用的纹饰模板判断 |
| 旧貌锻新颜<br>`adventure/trim_with_any_armor_pattern` | armor_trimmed_minecraft:bolt_armor_trim_smithing_template_smithing_trim | recipe_crafted | 改编 | 基岩的盔甲纹饰只有一个通用配方,改按锻造用的纹饰模板判断 |
| 旧貌锻新颜<br>`adventure/trim_with_any_armor_pattern` | armor_trimmed_minecraft:coast_armor_trim_smithing_template_smithing_trim | recipe_crafted | 改编 | 基岩的盔甲纹饰只有一个通用配方,改按锻造用的纹饰模板判断 |
| 旧貌锻新颜<br>`adventure/trim_with_any_armor_pattern` | armor_trimmed_minecraft:dune_armor_trim_smithing_template_smithing_trim | recipe_crafted | 改编 | 基岩的盔甲纹饰只有一个通用配方,改按锻造用的纹饰模板判断 |
| 旧貌锻新颜<br>`adventure/trim_with_any_armor_pattern` | armor_trimmed_minecraft:eye_armor_trim_smithing_template_smithing_trim | recipe_crafted | 改编 | 基岩的盔甲纹饰只有一个通用配方,改按锻造用的纹饰模板判断 |
| 旧貌锻新颜<br>`adventure/trim_with_any_armor_pattern` | armor_trimmed_minecraft:flow_armor_trim_smithing_template_smithing_trim | recipe_crafted | 改编 | 基岩的盔甲纹饰只有一个通用配方,改按锻造用的纹饰模板判断 |
| 旧貌锻新颜<br>`adventure/trim_with_any_armor_pattern` | armor_trimmed_minecraft:host_armor_trim_smithing_template_smithing_trim | recipe_crafted | 改编 | 基岩的盔甲纹饰只有一个通用配方,改按锻造用的纹饰模板判断 |
| 旧貌锻新颜<br>`adventure/trim_with_any_armor_pattern` | armor_trimmed_minecraft:raiser_armor_trim_smithing_template_smithing_trim | recipe_crafted | 改编 | 基岩的盔甲纹饰只有一个通用配方,改按锻造用的纹饰模板判断 |
| 旧貌锻新颜<br>`adventure/trim_with_any_armor_pattern` | armor_trimmed_minecraft:rib_armor_trim_smithing_template_smithing_trim | recipe_crafted | 改编 | 基岩的盔甲纹饰只有一个通用配方,改按锻造用的纹饰模板判断 |
| 旧貌锻新颜<br>`adventure/trim_with_any_armor_pattern` | armor_trimmed_minecraft:sentry_armor_trim_smithing_template_smithing_trim | recipe_crafted | 改编 | 基岩的盔甲纹饰只有一个通用配方,改按锻造用的纹饰模板判断 |
| 旧貌锻新颜<br>`adventure/trim_with_any_armor_pattern` | armor_trimmed_minecraft:shaper_armor_trim_smithing_template_smithing_trim | recipe_crafted | 改编 | 基岩的盔甲纹饰只有一个通用配方,改按锻造用的纹饰模板判断 |
| 旧貌锻新颜<br>`adventure/trim_with_any_armor_pattern` | armor_trimmed_minecraft:silence_armor_trim_smithing_template_smithing_trim | recipe_crafted | 改编 | 基岩的盔甲纹饰只有一个通用配方,改按锻造用的纹饰模板判断 |
| 旧貌锻新颜<br>`adventure/trim_with_any_armor_pattern` | armor_trimmed_minecraft:snout_armor_trim_smithing_template_smithing_trim | recipe_crafted | 改编 | 基岩的盔甲纹饰只有一个通用配方,改按锻造用的纹饰模板判断 |
| 旧貌锻新颜<br>`adventure/trim_with_any_armor_pattern` | armor_trimmed_minecraft:spire_armor_trim_smithing_template_smithing_trim | recipe_crafted | 改编 | 基岩的盔甲纹饰只有一个通用配方,改按锻造用的纹饰模板判断 |
| 旧貌锻新颜<br>`adventure/trim_with_any_armor_pattern` | armor_trimmed_minecraft:tide_armor_trim_smithing_template_smithing_trim | recipe_crafted | 改编 | 基岩的盔甲纹饰只有一个通用配方,改按锻造用的纹饰模板判断 |
| 旧貌锻新颜<br>`adventure/trim_with_any_armor_pattern` | armor_trimmed_minecraft:vex_armor_trim_smithing_template_smithing_trim | recipe_crafted | 改编 | 基岩的盔甲纹饰只有一个通用配方,改按锻造用的纹饰模板判断 |
| 旧貌锻新颜<br>`adventure/trim_with_any_armor_pattern` | armor_trimmed_minecraft:ward_armor_trim_smithing_template_smithing_trim | recipe_crafted | 改编 | 基岩的盔甲纹饰只有一个通用配方,改按锻造用的纹饰模板判断 |
| 旧貌锻新颜<br>`adventure/trim_with_any_armor_pattern` | armor_trimmed_minecraft:wayfinder_armor_trim_smithing_template_smithing_trim | recipe_crafted | 改编 | 基岩的盔甲纹饰只有一个通用配方,改按锻造用的纹饰模板判断 |
| 旧貌锻新颜<br>`adventure/trim_with_any_armor_pattern` | armor_trimmed_minecraft:wild_armor_trim_smithing_template_smithing_trim | recipe_crafted | 改编 | 基岩的盔甲纹饰只有一个通用配方,改按锻造用的纹饰模板判断 |
| 自我放逐<br>`adventure/voluntary_exile` | voluntary_exile | player_killed_entity | 改编 | 不祥旗帜在基岩按旗帜类型判断,不比图案；基岩没有 illusioner |
| 眼前一亮！<br>`husbandry/make_a_sign_glow` | make_a_sign_glow | item_used_on_block | 改编 | 基岩没有 poplar_sign；基岩没有 poplar_wall_sign；基岩没有 poplar_hanging_sign；基岩没有 poplar_wall_hanging_sign |
| 补水保湿！<br>`husbandry/place_dried_ghast_in_water` | place_dried_ghast_in_water | placed_block | 改编 | dried_ghast 的 waterlogged 在基岩不是方块状态,运行时单独判断 |
| 为什么会变成这样呢？<br>`nether/all_effects` | all_effects | effects_changed | 改编 | 基岩没有 dolphins_grace；基岩没有 glowing |
| 锚没有九条命<br>`nether/charge_respawn_anchor` | charge_respawn_anchor | item_used_on_block | 完整 | 状态 charges 换成基岩的 respawn_anchor_charge |

## 生成器警告

- adventure/craft_decorated_pot_using_only_sherds 的图标带组件 ['minecraft:pot_decorations'],基岩只取物品本身
- adventure/hero_of_the_village 的图标带组件 ['minecraft:banner_patterns', 'minecraft:item_name', 'minecraft:rarity', 'minecraft:tooltip_display'],基岩只取物品本身
- adventure/voluntary_exile 的图标带组件 ['minecraft:banner_patterns', 'minecraft:item_name', 'minecraft:rarity', 'minecraft:tooltip_display'],基岩只取物品本身
