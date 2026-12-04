# GlossTrainer

GlossTrainer 是 Windows x64 的 `shvi_*` v1 插件，参考 NativeTrainer 的分级菜单、循环选择和数字小键盘操作。当前仓库将 Script Hook VI 运行时命名为 `GlossHookVI.dll`。适配的游戏构建为 Xbox Scarlett `1.0.2.1`。

## 安装和启动

**使用 Leila 启动器**。退出游戏后，将完整包中的 `victory.exe`、`gloss-hook-vi/GlossHookVI.dll` 和 `gloss-hook-vi/plugins/GlossTrainer.asi` 按原目录结构复制到 Leila 的 `engine/`。宿主和运行时都要支持 ImGui 面板提交。保留自己的其他插件及存档。在启动器 **Settings → Engine** 启用 **Mod Menu**，进入游戏后按 **F5**。菜单右上角的「已连接」表示动作通道可用。「只读模式」可以查看玩家信息和切换主题。

**使用配套宿主**。将 `GlossTrainer-x64.zip` 解压到独立目录。包内的 `victory.exe`、`gloss-hook-vi/GlossHookVI.dll`、`gloss-hook-vi/supported_builds.tsv` 和 `gloss-hook-vi/plugins/GlossTrainer.asi` 已按宿主加载路径摆放。已有可运行的 VIctory 命令行环境时，在解压目录打开 PowerShell，沿用原有的数据、缓存、存档、图形与输入设置，运行以下命令。把 `$gameExe` 改为本机游戏路径。使用 Leila 图形启动器的打包方式见下节。

```powershell
$gameExe = 'E:\Games\GTA6\GTA6.Xbox.v1.0.2.1\game_scarlett_master.exe'
$env:VICTORY_LEILA_MENU = '1'
.\victory.exe run $gameExe --console series-s --execute
```

## 菜单

| 页面 | 可执行操作 |
| --- | --- |
| 玩家 | 恢复生命与护甲、设置 0–5 星通缉、清除通缉、开启或关闭永不通缉 |
| 载具 | 选择并生成宿主提供的 1–9 号车辆 |
| 世界 | 设置整点时间、选择 9 种天气、暂停或恢复时间、锁定或释放天气 |
| 传送 | 保存当前位置、回到已存位置、向前移动 10 或 50 米 |
| 玩家信息 | 查看当前角色 ID 和 XYZ。无角色、数据不可用以及有效的世界原点分别显示 |
| 设置 | 切换深色或浅色，选择在当前会话内有效 |

| 操作 | 键盘 | 数字小键盘（Num Lock 开） |
| --- | --- | --- |
| 打开或关闭 | F5 | — |
| 上下选择 | ↑ / ↓ | 8 / 2 |
| 调整值 | ← / → | 4 / 6 |
| 进入或执行 | Enter | 5 |
| 返回 | Esc 或 Backspace | 0 |

数值和开关用左右键选择，再按确认键提交。菜单报告宿主是否接收请求，实际效果取决于当前场景。传送返回使用本次游戏会话中保存的位置。切到其他应用会收起菜单，返回游戏后再按 F5 即可重新打开。游戏保持键盘焦点。数字小键盘可减少和方向键的操作重叠。

## 菜单怎样绘制

GlossTrainer 从本项目 `sdk/natives.h` 读取玩家快照，用 Dear ImGui 排版并绘制中文菜单。宿主在提交游戏画面前调用 `shvi_render_overlay`。面板打开时，运行时同步传递 ImGui 面板的 RGBA 像素，宿主将它们复制到当前 D3D12 后缓冲。F4 继续打开 Leila 的菜单。可选接口及像素生命周期见 `sdk/shvi/overlay.h`。

## 从源码构建

在本项目根目录运行以下命令。

```powershell
xmake f -p windows -a x64 -m release
xmake build
xmake build GlossTrainerMenuTests
xmake run GlossTrainerMenuTests
xmake build GlossTrainerOverlayTests
xmake run GlossTrainerOverlayTests
py -3 test/test_gloss_trainer.py -v
```

插件位于 `build/release/runtime/plugins/GlossTrainer.asi`。仅构建插件可使用 `xmake build GlossTrainer`。

**为 Leila 启动器打包**。使用含 `0033-Leila-load-Gloss-Hook-VI-mods.patch` 的 Leila 源码，将本目录的 `host/0034-GlossTrainer.patch` 和 `host/0035-GlossTrainer-ImGui.patch` 一并复制到 Leila 的 `engine/patches/`。以下示例在 Leila 源码根目录运行。构建完成后使用新启动器，按上文安装配套文件。

```powershell
$runtime = 'E:\GitHub\GTAVIMod\Gloss-Hook-VI\build\release\runtime'
.\engine\build.ps1 -GlossHookRuntimeDir $runtime
Push-Location launcher
try { npm run release } finally { Pop-Location }
```

宿主补丁把训练器请求交给 Leila 已有的游戏线程队列。原有 v1 插件继续使用 `shvi_plugin_get_api`。支持动作的插件额外导出 `shvi_plugin_start_with_trainer`。命令编号、参数范围、返回值和回调生命周期见源码仓库中的 `sdk/shvi/trainer.h`。
