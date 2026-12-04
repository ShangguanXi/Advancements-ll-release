# 数据驱动示例

适用于 Advancements 1.0.0。完整格式见[接入指南](../docs/data-driven.md)。

将本目录中的 **`data/demo` 文件夹**复制到你自己已被 LeviLamina 加载的模组的 `data` 目录下，例如：

```text
mods/YourMod/data/demo/advancements/start.json
mods/YourMod/data/demo/advancements/first_diamond.json
mods/YourMod/data/demo/advancements/defeat_zombie.json
mods/YourMod/data/demo/advancements/visit_nether.json
mods/YourMod/data/demo/advancements/extra/root.json
```

示例本身不包含可运行模组的 manifest 或 DLL。不要把 examples 整个目录扔到 mods 下，加载器不会把它当成已登记模组。

| 进度 ID | 行为 |
| --- | --- |
| `demo:start` | 每 20 tick 的玩家检查使它自动完成，作为示例分支起点，不播报、不弹窗 |
| `demo:first_diamond` | 背包变化时获得钻石，奖励 10 经验点 |
| `demo:defeat_zombie` | 击杀非幼年的僵尸，奖励 10 经验点 |
| `demo:visit_nether` | 玩家处于下界，奖励 10 经验点 |
| `demo:extra/root` | 自动完成的独立根分页，演示四边分页栏的扩展入口 |

前四个进度接在内置 `minecraft:story/root` 下，最后一个独立分页没有 parent。标题、描述使用直接文字，不需要额外语言文件。完成内置根进度后再查看更容易观察该分支；父子关系本身不会阻止子进度提前完成。只想添加独立分页时，也可以单独复制 `extra/root.json`。

复制后完全重启游戏。调试可执行：

```text
/advancement grant @s from demo:start
/advancement revoke @s from demo:start
```

撤销后 `demo:start` 会在下一次位置轮询自动完成。钻石进度需重新产生相应背包变化，击杀进度需再击杀一次僵尸；进入下界的进度会在玩家仍处于下界时再次满足。命令重新授予或行为重新完成都可能再次发放经验。

实际接入时把 `demo` 改为自己的命名空间，并同步修改 JSON 里的 parent ID。请保持现有存档使用的 ID 稳定。

独立根超过 26 个可见分页后，会按排序每 26 个分成一组；使用面板下方的 `<` / `>` 查看其他组。无需在 JSON 中设置组号或分页位置。

## C++ 接入示例

需要自定义业务事件时，见 [cpp/README.md](cpp/README.md)：公开 SDK、机器完成触发器、服务端调用和配套 JSON 定义。
