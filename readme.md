# Script Hook VI

用于 GTA VI Xbox Scarlett `1.0.2.1` 和 VIctory-NVIDIA 的 Windows x64 C++17 插件运行时。`run_NVIDIA.bat` 启动的游戏进程已成功加载 `ScriptHookVI.dll` 和示例 `Coordinates.asi`。当前 NVIDIA 后端在启动时上报 `unavailable`，真实可操控角色的世界 XYZ 仍待接入。

## 使用 xmake 构建

在项目根目录运行以下命令。构建使用 xmake 及 Visual Studio 的 MSVC x64 C++ 工具链。

```powershell
xmake f -p windows -a x64 -m release
xmake
```

| Release 产物 | 用途 |
| --- | --- |
| `build/release/runtime/ScriptHookVI.dll` | 宿主运行时，校验构建指纹和插件接口 |
| `build/release/runtime/supported_builds.tsv` | 游戏 EXE 的 SHA-256 及对应构建名 |
| `build/release/runtime/plugins/Coordinates.asi` | 写入 JSONL 的示例插件 |

将 `-m release` 换为 `-m debug` 可生成 `build/debug/runtime/`。`shvi_sdk` 是头文件目标，包含 `sdk/natives.h` 和版本化的 C ABI。新插件可参考 [坐标示例](sample/coordinates.cpp)，导出 `shvi_plugin_get_api`，在更新回调中绑定快照后调用 `PLAYER::PLAYER_PED_ID()` 和 `ENTITY::GET_ENTITY_COORDS(...)`。调用后可通过 `shvi::last_native_status()` 区分有效原点、无角色和数据不可用。

## 安装到本机 VIctory-NVIDIA

关闭要更新的游戏进程，然后在本项目的 PowerShell 窗口运行以下命令。

```powershell
.\integration\install.ps1 -VictoryRoot 'E:\Games\GTA6\GitHub\VIctory-NVIDIA'
& 'E:\Games\GTA6\run_NVIDIA.bat'
```

安装脚本将宿主补丁应用到指定的 VIctory-NVIDIA 源码，使用 Cargo 构建 Rust 宿主，并用 xmake 构建 C++ Release 包。已应用的补丁支持重复安装。已有构建产物时，可用 `-RuntimeDir` 指定包含 DLL、清单和 `plugins` 子目录的路径。插件安装在启动器的 `target/release/script-hook-vi/`，从明确指定的路径加载。

默认坐标日志为 `%LOCALAPPDATA%\victory\logs\script-hook-vi\Coordinates.jsonl`。设置 `VICTORY_HOME` 后，日志写入该目录下相同的 `logs` 子目录。每次启动有独立的 `session`，常规关闭会写 `stop`。`sample` 在 `status` 为 `ok` 时包含 `ped`、`x`、`y`、`z`。启动记录中的 `update: 0` 表示宿主初始状态。当前后端没有可验证的角色模拟更新来源，角色移动与相机旋转的对照测试仍待完成。

## 验证与版本适配

在已完成 Release 构建的项目中运行以下命令。测试用真实 EXE 校验指纹，以合成的角色状态和坐标检查插件行为。

```powershell
py -3 qa/test_coordinates_integration.py --game 'E:\Games\GTA6\GTA6.Xbox.v1.0.2.1\game_scarlett_master.exe' -v
```

宿主先校验实际装载内容的 BLAKE3，运行时再校验清单中的 EXE SHA-256。目前两层只认可本次核对的 `1.0.2.1` 构建。支持后续补丁时，需要验证新构建的角色身份、世界坐标语义与采样时序，再更新相应指纹。插件 ABI 独立版本化，相同 ABI 下可继续加载已编译的示例。
