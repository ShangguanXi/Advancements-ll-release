# C++ 自定义触发器示例

完整接口见[接入文档](../../docs/cpp-api.md)。本目录是接入片段，需要并入自己的 LeviLamina 客户端模组。

1. 从发布包复制 `sdk` 到工程，配置包含目录 `sdk/include` 和导入库 `sdk/lib/Advancements.lib`。
2. 在模组 manifest 的 `dependencies` 中加入 `{ "name": "Advancements", "version": ">=1.0.0 <2.0.0" }`。
3. 将 `Example.h`、`Example.cpp` 加入工程；示例内部用 `nlohmann_json` 解析 JSON，该库不属于公开 SDK 的依赖。
4. 将本目录的 `data/cpp_demo` 合并到自己模组的 `data` 目录，形成 `mods/YourMod/data/cpp_demo/advancements/machine.json`。
5. 模组 `load()` 调用 `example::load()`；`disable()` 调用 `example::disable()`，并检查返回值。若支持停用后再启用，`enable()` 也调用 `example::load()`；已有 handle 时它不会重复注册。
6. 服务端机器确实完成制造时，调用：

```cpp
std::uint32_t changed = 0;
auto result = example::machineFinished(serverPlayer, 3, &changed);
```

品质 2 不满足条件；品质 3 或以上会完成 `cpp_demo:machine`，发放 5 经验并同步提示。重复发送不会重复发奖励。撤销后再次发送可以重新完成。

只复制 JSON、不加载提供此触发器的 C++ 模组，不会自动完成。该示例不会自动注入测试数据或自动调用制造事件。

在 Advancements 源码工程中，`xmake build AdvancementsSdkCheck` 会编译本示例并链接真实导入库；检查程序依赖游戏运行时，不在游戏外运行。
