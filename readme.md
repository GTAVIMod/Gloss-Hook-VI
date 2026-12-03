# Script Hook VI

Script Hook VI 提供面向 GTA VI Xbox Scarlett 游戏包的识别工具、Windows x64 插件宿主和 C++17 SDK。当前收录的游戏包版本为 `1.0.2.1`。你可以在 Windows 上运行 `.asi` 插件，用 VIctory 日志驱动插件，或预览玩家坐标 HUD。游戏内加载插件和读取真实玩家坐标仍待验证。

## 识别游戏包

准备已解包的游戏目录和 Python 3.9 或以上版本。在项目根目录打开 PowerShell，将 `$game` 改为自己的游戏包路径。识别包只需 Python 标准库。

```powershell
$game = 'E:\Games\GTA6\GTA6.Xbox.v1.0.2.1'
py -3 tools/shvi.py probe $game
```

| 输出的 `status` | 含义与下一步 | 退出码 |
| --- | --- | --- |
| `recognized` | 包身份和已登记的文件均匹配，可以运行插件。当前基线的 `profile` 为 `xbox-scarlett-1.0.2.1`。 | 0 |
| `changed` | 包身份匹配，但文件有差异。查看 `differences` 中列出的路径。 | 2 |
| `unknown` | 该包身份尚未收录。若有同产品、同平台的基线，输出会列出版本及文件差异。 | 2 |
| `error` | 读取或校验失败，具体原因见 `message`。 | 1 |

需要查看包身份和文件指纹时，可运行 `snapshot`。它会输出该目录实测的 JSON 记录。

```powershell
py -3 tools/shvi.py snapshot $game
```

## 运行插件

插件宿主需要 Windows x64 和 64 位 Python。以下示例假设 `ScriptHookVI.dll` 和示例插件在 `build/Release`。从源码准备这些文件时，请参阅[开发指南中的构建与测试](dev.md#构建与测试)。插件以当前 Windows 用户权限运行，请选择可信的 Script Hook VI SDK 插件。Script Hook V 的 `.asi` 与此宿主不兼容。

先运行随项目提供的计数器。它会在本地宿主的每次 tick 读取 `script.rpf` 的大小。运行三次后，`script_archive_queries` 应为 `3`。

```powershell
py -3 tools/shvi.py run-sample $game --bin-dir build/Release --ticks 3
```

要运行指定插件，用 `run-plugin` 传入文件路径。要批量运行，把 `.asi` 放在游戏包根目录，再用 `run-plugins` 扫描。也可以用 `--asi-dir` 指定其他插件目录。`--bin-dir` 始终指向 `ScriptHookVI.dll` 所在目录。

```powershell
py -3 tools/shvi.py run-plugin $game build/Release/shvi_counter.asi --bin-dir build/Release --ticks 3
py -3 tools/shvi.py run-plugins $game --bin-dir build/Release --ticks 3
Get-Content -LiteralPath (Join-Path $game 'asi.log') -Encoding utf8 -Tail 20
```

批量加载结果中的 `loaded` 和 `failed` 分别是成功与失败的插件数，`asi_log` 给出日志路径。任一插件加载失败时，退出码为 `1`。日志追加到所扫描的目录，失败原因在对应插件的下一行。运行单个插件时，日志在该插件所在目录。

## 使用 VIctory 日志驱动插件

将 `$log` 指向与游戏包对应的 UTF-8 日志。`--event meter` 使用周期统计记录，`--event present` 使用诊断构建输出的逐次呈现记录。每条匹配记录驱动一次 tick，`--ticks 3` 表示最多读取三条。若文件结束时仍无匹配记录，命令会报错。

```powershell
$log = Join-Path $env:LOCALAPPDATA 'foxhound/logs/foxhound-20261201-113206.log'
py -3 tools/shvi.py from-trace $game $log --event meter --ticks 3 --bin-dir build/Release
```

默认运行计数器。用 `--plugin` 可选择单个插件，用 `--asi-dir` 可选择整个插件目录。要跟随正在写入的日志，可从标准输入读取新增记录。

```powershell
Get-Content -LiteralPath $log -Encoding utf8 -Tail 0 -Wait |
    py -3 tools/shvi.py from-trace $game - --event meter --ticks 3 --bin-dir build/Release
```

## 预览玩家坐标 HUD

在 Windows 上启动预览程序，右下角会显示模拟角色移动时的 `X`、`Y`、`Z` 坐标。按 `T` 可切换亮色和暗色主题。离线游戏包和日志宿主没有玩家位置数据，在这两种模式中插件会隐藏坐标。[预览程序的构建方法](dev.md#构建坐标-hud-预览并接入宿主)

```powershell
.\build-coordinates\Release\shvi_coordinates_preview.exe
```
