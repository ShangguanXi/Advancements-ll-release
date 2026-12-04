# C++ API 接入指南

适用于 Advancements 1.0.0、ABI v1、Minecraft Bedrock 26.60.5、LeviLamina 客户端 26.60.0。目前面向集成服务端／本地房主，没有 BDS 二进制或远程自定义树网络协议。

公开入口是 `Advancements_GetApi(1)`，返回只读函数表。SDK 只公开玩家进度查询、授予／撤销和自定义触发器；定义、图标、翻译仍用[数据驱动格式](data-driven.md)。本版不支持运行中新增、删除或热重载定义，也不导出内部树、谓词类或 `PlayerAdvancements`。

## 1. 编译与依赖

发布包内包含：

```text
Advancements/
├─ Advancements.dll
├─ sdk/
│  ├─ include/advancements/Api.h
│  └─ lib/Advancements.lib
├─ docs/cpp-api.md
└─ examples/cpp/
```

使用同版本的 Windows x64、MSVC 和 LeviLamina SDK，模组采用 `/MD`。不要定义 `ADVANCEMENTS_API_EXPORTS`，该宏只供提供方构建 DLL 使用。SDK 头文件本身只依赖 C++ 标准头文件；你若解析回调 JSON，可以自行选用 JSON 库。

在消费方 `xmake.lua` 的模组 target 内加入：

```lua
add_includedirs("third_party/advancements/sdk/include")
add_linkdirs("third_party/advancements/sdk/lib")
add_links("Advancements")
```

在自己的 `manifest.json` 中加入硬依赖，确保 DLL 按依赖顺序加载：

```json
"dependencies": [
  { "name": "Advancements", "version": ">=1.0.0 <2.0.0" }
]
```

这段是 manifest 字段片段。`tooth.json` 的 lip 安装依赖需要另外配置；模组 manifest 不会自动下载 Advancements。仅检查 `getApi() != nullptr` 不能代替安装依赖，因为系统加载消费方 DLL 时就要解析导入库引用。

```cpp
#include <advancements/Api.h>

auto const* api = advancements::getApi();
if (!api || api->abiVersion != advancements::kAbiVersion
         || api->structSize < sizeof(advancements::ApiV1)) {
    return false;
}
```

不支持的 ABI 版本返回 `nullptr`。ABI v1 表中函数的顺序和签名固定；游戏或 LeviLamina 的 ABI 变化仍需重新编译消费方，即使本接口的版本号没变。

## 2. 线程、内存和生命周期

- 查询、授予、撤销和发送触发事件必须在**服务端线程**，使用仍然在线且已完成进服初始化的**服务端 `Player*`**。客户端 LocalPlayer 与服务端玩家 UUID 相同，也不能替代。异步任务先切回服务端线程，并重新查找在线玩家，不保留跨线程／跨离线的裸指针。
- `visitAdvancements` 在定义已加载后调用，避免与模组启停并发。只读表和 `isReady()` 可在取得 API 后使用；`isReady()` 只表示模组启用完成，不表示世界或玩家已经准备好。
- `registerTrigger` 可在消费方 `load`／`enable` 中调用，**不要求 `isReady()`**。定义加载时会为有效的自定义触发器保留休眠监听，因此注册晚于 Advancements 的 `enable` 也能工作，无需重建玩家或进度树。
- 自定义触发器 ID 和 JSON 都会复制。输入文本必须是以 NUL 结尾的 UTF-8；回调收到的字符串和 `Player*` 仅在回调期间有效。不存在跨 DLL 的 `std::string`、容器、JSON 对象或内存释放要求。
- 函数表存在于 Advancements DLL 中。消费方停用／卸载前必须注销自己持有的全部 handle；注销成功后才能释放 `context` 或卸载包含回调的 DLL。注销会等待正在执行的匹配回调返回。不要在回调中等待需要注销的其他线程。
- 触发器 handle 只在本次进程中有效，不保存到存档；再次注册会产生新 handle。消费方再次启用时重新注册。Advancements 停用期间，玩家与定义操作返回 `NotReady`；注销仍然可用。
- 回调必须 `noexcept`，不得向外抛异常。回调是纯判断／只读访问，不能授予、撤销、发送事件、注册或注销触发器；这些重入调用返回 `Busy`。不要保存回调参数供之后访问。

## 3. 查询和修改

所有操作返回 `advancements::Result`。`Ok` 表示调用成功；是否产生变化看 `changed`。重复授予返回 `Ok`、`changed = 0`。可选的 `changed`／`visited` 指针可以为空；查询结构体和注册输出 handle 必须提供。输出在错误时清零。

```cpp
advancements::Progress progress{};
auto result = api->getProgress(&serverPlayer, "demo:first_diamond", &progress);
if (result == advancements::Result::Ok && progress.done) {
    // 已达成。completedRequirements / totalRequirements 对应界面的要求组进度。
}

advancements::CriterionProgress criterion{};
result = api->getCriterionProgress(&serverPlayer, "demo:first_diamond", "has_diamond", &criterion);
// criterion.obtained 判断是否完成；timeMs 为 Unix 毫秒，未完成为 0。

std::uint32_t changed = 0;
result = api->award(&serverPlayer, "demo:first_diamond", "has_diamond", &changed);
result = api->revoke(&serverPlayer, "demo:first_diamond", "has_diamond", &changed);

// criterion 传 nullptr，处理整个指定进度；不包含其祖先或后代。
result = api->award(&serverPlayer, "demo:first_diamond", nullptr, &changed);
result = api->revoke(&serverPlayer, "demo:first_diamond", nullptr, &changed);
```

进度 ID 必须带命名空间；条件名是定义 `criteria` 的键。空字符串不是“全部条件”，会返回 `InvalidArgument`。整个进度已经完成时，整项授予不再填充 OR 组中剩余条件；整项撤销会清除该进度已完成的所有条件。`changed` 统计改变的条件数，可能大于 1。

API 与 `/advancement` 走同一服务端路径：条件变化会更新监听、可见性、存档标记和下个 tick 的同步；从未完成变成完成时，按定义发经验、弹窗和聊天播报。重复授予不重复奖励，撤销不扣回经验，撤销后再次完成会重新奖励。不提供绕过奖励的“静默完成”入口。

`Progress` 中 `done` 为 0／1；`completedCriteria`／`totalCriteria` 统计条件，`completedRequirements`／`totalRequirements` 统计 AND／OR 要求组，两者不能互换。`CriterionProgress.reserved` 固定为 0，供对齐使用。

枚举已加载定义（包括无 display 的定义），按 ID 排序；根的 `parentId` 是空字符串：

```cpp
auto visitor = +[](void*, char const* id, char const* parentId) noexcept -> bool {
    // 立即复制或使用 id / parentId。
    return true; // false 提前结束，接口仍返回 Ok。
};
std::uint32_t visited = 0;
auto result = api->visitAdvancements(visitor, nullptr, &visited);
```

## 4. 自定义触发器

完整可编译代码及定义见 [examples/cpp](../examples/cpp/README.md)。流程为：

1. JSON 中使用自己的触发器 ID，例如 `cpp_demo:machine_finished`，`conditions` 必须为对象。
2. C++ 注册匹配回调，保存返回的 handle。
3. 业务事件发生时，用服务端玩家调用 `trigger` 并传事件 JSON 对象；`nullptr` 等价于 `{}`。
4. 接口只枚举该玩家还在监听的条件，逐条传入 `conditionsJson` 和 `eventJson`。收集匹配项后再授予，避免授予时改变监听集合。

```cpp
advancements::TriggerHandle handle = 0;
// match 的签名参见 Api.h，或直接使用 examples/cpp/Example.cpp。
auto result = api->registerTrigger("cpp_demo:machine_finished", match, context, &handle);

std::uint32_t changed = 0;
result = api->trigger(&serverPlayer, "cpp_demo:machine_finished", R"({"quality":3})", &changed);

// 消费方 disable / unload，释放 context 之前：
result = api->unregisterTrigger(handle);
if (result == advancements::Result::Ok) handle = 0;
```

触发器 ID 必须形如 `namespace:path`，namespace 允许 `a-z0-9_.-`，path 还允许 `/`。`minecraft` 命名空间保留，不允许替换或主动发送内置触发器；若只需手动完成条件，使用 `award`。重复注册同一个触发器返回 `AlreadyRegistered`，不会覆盖已有回调；不知道其他模组的 handle 也不应尝试注销它。

`conditions` 的字段含义、类型校验和事件匹配都由你的回调负责；不会额外套用内置物品、位置或 `player` 谓词。条件 JSON 在加载时序列化保存，键顺序、空白可能改变，不要用原始文本比较 JSON 对象。未注册的提供方不会收到回调；其条件保留休眠监听，之后注册即可继续判断。

当整个进度完成时，OR 组中尚未完成的条件也会停止监听；撤销后按当前完成情况重新登记。手动 `award` 始终可以针对某条已知条件操作，无须先注册它的触发器。

## 5. 返回值

| 值 | 意义 |
| --- | --- |
| `Ok` | 成功；用 changed 判断是否修改了任何条件 |
| `InvalidArgument` | 必填指针为空、空条件名、非法或保留的触发器 ID、零 handle |
| `NotReady` | Advancements 尚未启用完毕或已停用 |
| `PlayerUnavailable` | 尚未为该在线玩家创建服务端进度记录 |
| `WrongSide` | 传入了客户端玩家 |
| `AdvancementNotFound` | 找不到进度 ID |
| `CriterionNotFound` | 进度中没有这个条件名 |
| `AlreadyRegistered` | 触发器 ID 已有提供方 |
| `TriggerNotFound` | 没有此触发器提供方，或 handle 已过期／已注销 |
| `InvalidJson` | 事件 JSON 无效或不是对象 |
| `Busy` | 在公开回调中重入修改／枚举／发送事件；或 handle 空间已耗尽 |

接口不验证任意悬空 Player 指针或错误线程，调用方必须遵守生命周期和线程约定。完整定义和自动触发条件仍以[数据指南](data-driven.md)、[触发器](triggers.md)及[谓词](predicates.md)为准。
