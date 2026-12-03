# Script Hook VI 开发指南

插件运行命令和日志用法见[项目介绍与使用方法](readme.md)。

## 构建与测试

在 Windows x64 上安装 Visual Studio 2022 的「使用 C++ 的桌面开发」工作负载、CMake 3.20 或以上版本、64 位 Python 3.9 或以上版本。从项目根目录运行以下 PowerShell 命令。

```powershell
cmake -S . -B build -G "Visual Studio 17 2022" -A x64
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
```

默认测试使用合成包和本地 SDK 宿主。要同时验证实际 Xbox 游戏包，设置 `$game` 为解包目录，重新配置并运行测试。以下命令也可以单独检查计数器示例的输出。

```powershell
$game = 'E:\Games\GTA6\GTA6.Xbox.v1.0.2.1'
cmake -S . -B build "-DSHVI_XBOX_DIR=$game"
ctest --test-dir build -C Release --output-on-failure
py -3 tools/shvi.py run-sample $game --bin-dir build/Release --ticks 3
```

宿主从 `build/Release` 加载 `ScriptHookVI.dll` 和 `shvi_counter.asi`。计数器在每次 tick 调用 `SHVI_OP_SCRIPT_ARCHIVE_SIZE`。对 `1.0.2.1` 样本运行三次后，应得到 `script_archive_queries=3`、`script_archive_bytes=4358960`。宿主注销插件后再运行一次 tick，检查查询次数是否保持为 3。输出中的 `in_game_validated` 为 `false`。

## 编写插件

在 C++17 插件类中实现 `void on_tick(const shvi::Tick& tick)`。`tick.script_archive_size()` 和 `tick.present_token()` 返回 `std::optional<std::uint64_t>`。查询失败时结果为空，值为 `0` 的帧标记是有效结果。两个查询的用法见 [计数器实现](examples/counter/counter.cpp)。

[`shvi::TickPlugin<Script>`](include/shvi/plugin.hpp) 持有脚本实例。调用 `start()` 注册回调，调用 `stop()` 或销毁对象时注销回调。宿主在查询期间停止插件时，当前脚本实例会存活到这次回调返回。宿主须在所属线程操作插件，并在回调返回后卸载动态库。

[宿主导出文件](examples/counter/counter_exports.cpp) 将 `shvi_plugin_abi_version`、`shvi_plugin_start`、`shvi_plugin_stop` 接到 C++ 插件上，供 `ScriptHookVI.dll` 识别、启动和停止插件。编译自己的 x64 动态库时定义 `SHVI_BUILD_PLUGIN`，链接 `ScriptHookVI.lib`，并为 CMake 目标设置 `SUFFIX ".asi"`。

## 宿主加载与卸载

自定义宿主创建 `shvi_context` 后，调用 `shvi_asi_open` 打开加载器、`shvi_asi_scan` 扫描插件目录，再调用 `shvi_context_tick` 驱动插件。扫描按文件名顺序处理目录第一层的 `.asi`，忽略扩展名大小写。加载器先检查三个 SDK 导出与 ABI 版本。同一会话再次扫描时会跳过已启动的插件，单个插件加载失败时会继续处理其余文件。

`shvi_asi_close` 会按加载顺序的逆序停止并卸载插件。`shvi_context_destroy` 也会关闭加载器。游戏包内的 `Start.bat` 直接启动 VIctory，游戏内接入仍待验证。[加载器接口](include/shvi/asi_loader.h)

## 构建坐标 HUD 预览并接入宿主

`shvi_coordinates.asi` 每帧获取本地玩家角色，确认角色存在后读取世界坐标。右下角显示一行 `X -12.50   Y 0.00   Z 70.25`。加载中、角色消失或坐标查询失败时，该帧隐藏读数。HUD 跟随宿主的 ImGui 亮色或暗色主题，留出屏幕安全边距，也不会占用鼠标或键盘焦点。[插件源码](examples/coordinates/coordinates.cpp)

在 Windows 上运行预览时，模拟角色会持续移动，按 `T` 切换主题。预览加载同一个 `.asi`，使用 Win32 和 DirectX 11 绘制。以下命令从项目根目录运行。首次配置预览会下载固定版本的 Dear ImGui 1.91.9b；已有该版本源码时，可在配置命令添加 `-DFETCHCONTENT_SOURCE_DIR_SHVI_IMGUI=C:/path/to/imgui`。

```powershell
cmake -S . -B build-coordinates -G "Visual Studio 17 2022" -A x64 -DSHVI_BUILD_IMGUI_PREVIEW=ON
cmake --build build-coordinates --config Release --target shvi_coordinates_preview
.\build-coordinates\Release\shvi_coordinates_preview.exe
```

接入实际游戏时，宿主需用 `shvi_context_create_with_natives` 提供 Xbox 1.0.2.1 的游戏 native 分派，在同一线程的 `ImGui::NewFrame()` 与 `ImGui::Render()` 之间调用 `shvi_context_tick()`。宿主收到 `SHVI_OP_HUD_BOTTOM_RIGHT_TEXT` 时，将参数和数量交给 `shvi::draw_imgui_hud_text(args, count)`。文字只在当前调用期间有效。SDK 的离线包和日志宿主没有玩家位置来源，使用它们加载此插件时 HUD 会隐藏。当前实机接入仍需要游戏宿主提供这些接口。[宿主绘制代码](include/shvi/imgui_hud.hpp) · [可运行预览宿主](examples/coordinates/coordinates_preview.cpp)

## Xbox 1.0.2.1 的游戏 natives

插件的公开入口是 [include/natives.h](include/natives.h)，内含该构建的 975 个 C++ 包装函数。使用 C++17，把 SDK 的 `include` 加入头文件搜索路径，链接同版本的 `ScriptHookVI.lib`。在 C++ tick 回调中，用 `&tick.context()` 取得包装函数所需的上下文指针。下面的例子取得本地玩家角色，再读取其三维坐标。

```cpp
#include <natives.h>
#include <shvi/plugin.hpp>

shvi_status player_position(const shvi::Tick& tick, shvi::natives::Vector3& position) {
    using namespace shvi::natives;
    auto* context = &tick.context();
    Ped player{};
    const auto status = PLAYER::PLAYER_PED_ID(context, player);
    if (status != SHVI_OK) return status;
    return ENTITY::GET_ENTITY_COORDS(context, player, true, position);
}
```

`MISC::GET_GAME_TIMER(context, milliseconds)` 将结果写入 `int32_t`。有返回值的包装函数把输出引用放在末尾，只有 `SHVI_OK` 才写入。`Ped`、`Entity` 等引用保留两个完整的 64 位 VM 槽，`Vector3` 在两个槽中传递三个 `float` 分量。`CLOCK::SET_CLOCK_TIME` 在这版接受时、分、秒及第四个布尔参数，数据库将其记为 `b3`。

相机 `Cam`、地图标记 `Blip`、室内区域 `Interior`、脚本句柄 `ScrHandle` 和集合 `ItemSet` 各有独立的 C++ 类型。`CAM::CREATE_CAMERA` 通过 `Cam&` 写回句柄，该句柄可以直接传给 `CAM::DOES_CAM_EXIST`。这些声明在 [Xbox 句柄 ABI 核查表](profiles/xbox-1.0.2.1-handle-abi.tsv) 中按哈希列出，槽位从 0 计数。

[完整 native 清单](profiles/xbox-1.0.2.1-natives.tsv) 覆盖 54 个命名空间、6,829 个唯一哈希，含原始签名、槽数和上游 `confidence`。名称证据有冲突、含未解析的指针或槽布局不明确的条目可以在这里查到。命名来源和使用许可见 [构建核查记录](docs/research.md#xbox-native-目录)。普通构建直接使用仓库中的头文件。持有固定提交的 `natives.json` 时，可以离线复核生成结果。

```powershell
py -3 tools/generate_natives.py C:\path\to\natives.json --check
cmake --install build --config Release --prefix out/sdk
```

游戏宿主可用 [game_native.h](include/shvi/game_native.h) 的 `shvi_context_create_with_natives` 注册同步分派回调，传入它已核对的构建键。版本不一致返回 `SHVI_ABI_MISMATCH`。现有 `run-plugin` 和 `from-trace` 使用离线包宿主，调用游戏 native 返回 `SHVI_NOT_FOUND`。游戏内执行仍需对应 Xbox 构建的适配器。

## 游戏包识别与日志验证

`probe` 交叉核对 `MicrosoftGame.Config` 和 `appxmanifest.xml` 中的包名、发行者、版本、应用 ID 和入口，检查主程序的 AMD64 PE32+ 格式，再比较两个清单、主程序、`script.rpf` 及 `pack/*/*_script.rpf` 的文件长度和 SHA-256。`1.0.2.1` 基线共覆盖五个文件。发行签名及其余资源的完整性另需核验。

`from-trace` 的 `present` 模式识别诊断构建的 `DEBUG victory_gpu::frame: present token=…` 记录。每条记录驱动一次 tick，`SHVI_OP_PRESENT_TOKEN` 返回该条 64 位 token。`meter` 模式识别 `victory_gpu::host` 的 `indirect mesh dispatches` 周期统计，约一秒一次，查询 token 返回 `SHVI_NOT_FOUND`。本地验证使用了三条真实 Foxhound `meter` 记录，`present` 路径使用符合固定源码格式的合成记录测试。日志缓冲会影响事件到达插件的时间。

## 游戏更新后如何适配

1. 对新目录运行 `probe`，查看包身份、主程序和脚本包的逐项差异。`snapshot` 可导出新样本的实测 JSON，以便在修改基线前后复核。
2. 核对新包的入口、平台与每个已有操作的语义。为经过验证的构建在 [Xbox 配置表](profiles/xbox-scarlett.json) 追加独立记录，保留旧记录。同一版本号如有多份构建，可用不同 ID 和文件指纹区分。
3. 把 `SHVI_XBOX_DIR` 指到新目录，重跑 CTest 和原先编译的插件；再对旧目录回归。新构建若只改了包数据，可以只提交配置记录。若已有操作改变，先适配宿主实现，保持插件侧操作号和 ABI 的语义。
4. 新构建的 native 适配要独立核对主程序指纹和对应数据库，逐项检查哈希、参数和返回槽数。当前包装绑定 Xbox 构建键 `1794606036`，遇到新键会返回版本不匹配。
5. 游戏内适配还需要由游戏或可扩展的模拟宿主提供脚本执行时机和 native 调用接口，并用游戏内脚本验证。登记文件哈希只启用已验证的离线包接口。

[Script Hook V 的实现与更新机制、Xbox 样本证据及分析边界](docs/research.md)
