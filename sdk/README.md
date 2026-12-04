# Advancements C++ SDK

ABI v1 · Advancements 1.0.0 · Windows x64 · MSVC · LeviLamina client 26.60.0

- `include/advancements/Api.h`：唯一公开头文件，无内部头文件和 JSON 库依赖。
- `lib/Advancements.lib`：发布脚本从本次 DLL 构建生成的导入库；仅发布包内提供。
- [接入文档](../docs/cpp-api.md)：依赖、线程、生命周期、接口和返回值。
- [示例](../examples/cpp/README.md)：自定义机器完成事件、JSON 定义和调用代码。

链接导入库后，运行时需要由 LeviLamina 先加载 `Advancements.dll`。不将 SDK 中的库文件当作独立可运行模组。源代码开发者可执行 `build-release.ps1` 生成完整 SDK。
