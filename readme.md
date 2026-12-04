# Gloss-Hook-VI

用于 GTA VI Xbox Scarlett `1.0.2.1` 的 Windows x64 C++17 Mod 运行时。Leila 在游戏进程中加载 `GlossHookVI.dll`，运行时负责构建校验、插件发现、启动、逐帧更新与关闭。`Coordinates.asi` 是可选的 SDK 示例。

## 使用 xmake 构建

在项目根目录运行以下命令。构建使用 xmake 及 Visual Studio 的 MSVC x64 C++ 工具链。

```powershell
xmake f -p windows -a x64 -m release
xmake
```

| Release 产物 | 用途 |
| --- | --- |
| `build/release/runtime/GlossHookVI.dll` | 宿主运行时，校验构建指纹和插件接口 |
| `build/release/runtime/supported_builds.tsv` | 游戏 EXE 的 SHA-256 及对应构建名 |
| `build/release/runtime/plugins/Coordinates.asi` | 调用 SDK 的玩家坐标插件，输出 HUD 和 JSONL |
| `build/release/runtime/plugins/GlossTrainer.asi` | [GlossTrainer 中文训练器](plugins/GlossTrainer/README.md)，配套宿主将 F5 的 Dear ImGui 菜单绘制到游戏画面 |

将 `-m release` 换为 `-m debug` 可生成 `build/debug/runtime/`。`shvi_sdk` 是头文件目标，包含 `sdk/natives.h` 和版本化的 C ABI。新插件可参考 [坐标示例](sample/coordinates.cpp)，导出 `shvi_plugin_get_api`，在更新回调中绑定快照后调用 `PLAYER::PLAYER_PED_ID()` 和 `ENTITY::GET_ENTITY_COORDS(...)`。调用后可通过 `shvi::last_native_status()` 区分有效原点、无角色和数据不可用。

## 在 Leila 中加载 Mod

从 Leila 点 **Play**。运行时随启动器解包到安装目录下的 `engine/gloss-hook-vi/`。把使用本项目 ABI 的 x64 `.asi` 放入其中的 `plugins/`，重新启动游戏即可加载。空目录也能启动。运行时只扫描 `plugins/` 的直接子文件，按文件名依次启动和更新插件，关闭时按相反顺序调用 `stop`。单个文件的加载或 ABI 校验失败后，继续处理其他插件。每个候选的加载结果记录在安装目录的 `logs/game-*.log` 中。只安装你信任的插件，它们在宿主进程内运行。

从旧版升级时，将自装 Mod 及其配套文件从 `engine/script-hook-vi/plugins/` 复制到 `engine/gloss-hook-vi/plugins/`。兼容 v1 ABI 的插件可继续使用。

运行时可以单独打包。先在本项目构建 Release，再从集成后的 Leila 源码根目录执行以下命令。

```powershell
.\engine\build.ps1 -GlossHookRuntimeDir 'E:\GitHub\GTAVIMod\Gloss-Hook-VI\build\release\runtime'
Push-Location launcher
npm run release
Pop-Location
```

## 开发插件

1. 在 xmake 中建立 `shared` 目标，使用 MSVC x64，将目标后缀设为 `.asi`，把本项目的 `sdk` 加入头文件目录，并定义 `SHVI_BUILD_PLUGIN`。
2. 包含 `shvi/plugin.h`，导出 `shvi_plugin_get_api`。为 `shvi_plugin_api` 填写结构大小、`SHVI_PLUGIN_ABI_VERSION` 以及 `start`、`update`、`stop` 三个回调。插件使用自己的上下文保存状态。回调同步执行，耗时工作会延迟游戏帧。
3. Leila 在每次游戏提交画面时广播 `update`，首次 `update_seq` 为 0。回调的快照只在本次调用有效。需要玩家坐标的插件可在回调内用 `shvi::SnapshotScope` 和 `sdk/natives.h` 读取可用字段。Leila 的 Mod Menu 设置控制玩家读数的来源，开关两种状态下运行时都分发帧回调。

[独立 Mod 的完整 xmake 和 C++ 示例](dev.md#编写独立的-leila-mod) 演示了上述三个回调。

当前 SDK 的可调用 native 包装为 `PLAYER::PLAYER_PED_ID` 和 `ENTITY::GET_ENTITY_COORDS`。`sdk/natives.h` 中的 6,829 项描述用于查阅该游戏构建的签名。插件接口见 [plugin.h](sdk/shvi/plugin.h)，宿主接口见 [runtime.h](sdk/shvi/runtime.h)。

## 可选坐标示例

打包时可以额外传 `-IncludeCoordinatesExample`。也可以单独安装示例，复制 `build/release/runtime/plugins/Coordinates.asi` 到 Leila 安装目录下的 `engine/gloss-hook-vi/plugins/`。示例日志写在 `home/logs/gloss-hook-vi/Coordinates.jsonl`。


启用坐标示例后，游戏窗口右上角显示读数，无需打开 F1 菜单。

| 显示 | 对应的 SDK 读数 |
| --- | --- |
| `PLAYER X 0.00  Y 0.00  Z 0.00` | 有效快照中的角色位于世界原点；移动时三个值随有效快照更新 |
| `PLAYER XYZ NO PLAYER` | 宿主明确报告当前没有可操控角色 |
| `PLAYER XYZ UNAVAILABLE` | 宿主尚未提供读数、坐标非有限，或上次有效样本已超过 2 秒 |

插件在同一次更新中调用 `PLAYER::PLAYER_PED_ID()` 和 `ENTITY::GET_ENTITY_COORDS()`，检查每次调用的 `last_native_status()`。常规采样间隔为 200 毫秒，状态变化立即传给 HUD。`sdk/natives.h` 后半部分的构建专用表描述脚本 VM 的签名。

## 验证与版本适配

在已完成 Release 构建的项目中运行以下命令。测试用真实 EXE 校验指纹，以合成的角色状态和坐标检查插件行为。

```powershell
py -3 test/test_coordinates_integration.py --game 'E:\Games\GTA6\GTA6.Xbox.v1.0.2.1\game_scarlett_master.exe' -v
```

宿主先校验实际装载内容的 BLAKE3，运行时再校验清单中的 EXE SHA-256。目前两层只认可本次核对的 `1.0.2.1` 构建。支持后续补丁时，需要验证新构建的角色身份、世界坐标语义与采样时序，再更新相应指纹。插件 ABI 独立版本化，相同 ABI 下可继续加载已编译的示例。
