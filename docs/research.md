# 从 Script Hook V 到 Xbox 构建适配

## V 的调用路径

本次输入为 `ScriptHookV_SDK_1.0.617.1a.zip` 和 `ScriptHookV_3889.0_1158.13.zip`。前者提供导入库、头文件和样例，后者提供运行时、ASI loader 和示例插件。SDK 中 `eGameVersion` 只列到 617.1；发行包另列 Legacy 和 Enhanced 的支持清单，分别到 1.0.3889.0 和 1.0.1158.13。以下结论绑定到表末的文件指纹。

| 问题 | 观察及含义 | 复核位置 |
| --- | --- | --- |
| 谁加载、谁执行脚本？ | 发行说明把 ASI 插件加载交给 loader。样例在模块附加时向 `ScriptHookV.dll` 注册 `ScriptMain`，卸载时注销。脚本循环通过 `WAIT(0)` 让出执行权；运行时导入 Windows fiber API，支持协作调度的解释。 | 发行包 `readme.txt` 第 27–35 行，SDK `samples/NativeTrainer/main.cpp`、`samples/NativeSpeedo/script.cpp`、`inc/main.h`，PE 导入表 |
| native 怎么调用？ | SDK 包装器用 `nativeInit` 提交标识，逐个用 `nativePush64` 压入 64 位参数槽，再调用 `nativeCall` 并按声明解释返回值。发行包 `NativeTrainer.asi` 从 `ScriptHookV.dll` 导入这些入口。运行时共导出 24 个名称，含脚本生命周期、native、键盘、渲染和实体池接口。 | SDK `inc/nativeCaller.h` 和 `inc/main.h`，MSVC `dumpbin /imports` 与 `/exports` |
| 怎么识别游戏更新？ | 静态控制流显示先运行一组内置构建指纹比较，未命中时尝试第二组，写入识别枚举。两组对应 Legacy 与 Enhanced。两组都未命中时进入未知版本提示并退出。`getGameVersion()` 直接返回缓存枚举。`getGameVersionInfo()` 走另一条路径，在宿主 EXE 的 PE 资源中读取并缓存四段 `FileVersion`。 | REA 的 V DLL 反汇编记录；公开导出序号 3 和 4，发行包 `readme.txt` 第 188–204 行 |
| 更新时为什么能沿用旧插件？ | SDK 文档在 `1.0.350.2` 的记录中明确写到，该次游戏更新改变了 native 哈希，由运行时在调用时转换，插件继续使用原有 PC 哈希。发行日志随后多次增加补丁支持，还单独记载控制类 native 的兼容修复。 | SDK `readme.txt` 第 9–12、30–35 行，发行包 `readme.txt` 第 38–63 行 |
| 哪些信息更新 DLL 后仍需要复核？ | SDK 提醒直接访问的全局变量 ID 和对象字段偏移可能随版本变化；它也对可调用 native 的线程和渲染回调做了限制。插件自行依赖这些信息时，需要按构建重新验证。 | SDK `inc/main.h` 第 48–61、91–111 行，`readme.txt` 第 70–84 行 |

上述版本识别是对这一份 V DLL 的静态观察；只提供了一份运行时二进制，无法对比相邻发行版的代码差异。关于哈希转换的证据明确指向 SDK 记载的那次更新。未重建原作者的全量 native 映射或制作流程。

## VI 的 Xbox 样本

`MicrosoftGame.Config` 和 `appxmanifest.xml` 同时声明 `RockstarGamesInc.28872443D20A7`、版本 `1.0.2.1`、应用 ID `GTAO`、入口 `game_scarlett_master.exe`。前一份清单将设备族标为 `Scarlett`、TitleId 标为 `7952987A`。应用 ID 只用作包元数据。REA 确认入口为 AMD64 PE32+、120,181,760 字节，资源目录为空。因此本项目从两个清单读取版本，再通过实测文件指纹识别构建。

根目录 `script.rpf` 为 4,358,960 字节，`pack/story000/story000_script.rpf` 为 78,023,728 字节。二者均纳入配置表。样本目录另有 VIctory 的宿主程序、启动脚本和说明，附带的 `SHA256SUMS.txt` 列的是启动器等文件。本项目采用独立实测的游戏文件指纹。没有运行第三方启动脚本、模拟器或 Xbox 游戏。

VI 的 `shvi_plugin_start`、逐 tick 回调、C ABI 与稳定操作号是本项目自己的设计。已实现的操作读取脚本归档大小，或在呈现事件内读取宿主公布的 token。SDK 的宿主回调是将来接入游戏的边界，目前在独立 Windows 宿主验证。游戏内的帧时机、脚本线程、native 语义和第三方宿主插件兼容性仍待取得相应接口和运行证据。

## Xbox native 目录

本地清单给出 `1.0.2.1`。从 `game_scarlett_master.exe` 的 COFF 文件头读出的 `TimeDateStamp` 为 `1794606036`，与上游 Xbox 数据目录的构建键一致。REA 本次重新计算的主程序 SHA-256 为 `e95020b2fa4a721db3df59fdecf75621730ac559d8835252f6c3b658d5a08993`，记录为 `ev_e3a4f9dea25a33de4ba160f15554f01b9cd0c24e7ebbb8c6986016fc73e4458b`。

按唯一值去重后，在本地主程序原始字节中搜索这 6,829 个哈希的小端 8 字节表示，命中 6,829 个。此项核查可以确认标识值出现在这份样本中。名称、逻辑类型和参数名取自社区研究，游戏内行为仍待本项目独立验证。上游的 `confidence` 指名称证据等级；`guide-order-conflict` 表示候选名称与布局证据有冲突，`unnamed` 表示该项以哈希标识。[数据库说明](https://github.com/modpapi/scripthook-vi/blob/78032d49a1e67941f370962707bb324670f82ca1/docs/NATIVEDB.md)

数据来自 **modpapi/scripthook-vi 的 GTA VI NativeDB 及其贡献者**，固定提交 `78032d49a1e67941f370962707bb324670f82ca1`，输入 `nativedb/db/1794606036/natives.json` 的 SHA-256 为 `b8a5afe3d9e72d726ca7f6d8875581bc96a86ce4dea9a2c6b87c3e79190ad85b`。本项目选取声明字段，将数据转成 TSV，并为可表达的签名生成 C++ 包装，保留各名称的置信标签。上游数据按 CC BY 4.0 提供，并附相应免责声明。[数据与署名说明](https://github.com/modpapi/scripthook-vi/blob/78032d49a1e67941f370962707bb324670f82ca1/nativedb/README.md) · [许可全文](https://creativecommons.org/licenses/by/4.0/legalcode)

### 单槽句柄的本地核查

针对 `Cam`、`Blip`、`Interior`、`ScrHandle` 和 `ItemSet`，从同一份 Xbox 主程序审查了 63 个采用这些类型且满足 SDK 其余筛选条件的声明。每个候选都对应一条独立的 `.pdata` 函数范围。按命名空间和哈希排序后，从 `.text` 取出这些范围的原始字节，逐段回读核对，组成仅供静态反汇编的 COFF 对象。共 5,614 字节函数体，COFF 对象的 SHA-256 为 `a7f7ff8a89bf7ec81fc2c9915b0275866c87600ddc53f74bd433e7a4625682e4`。

REA 通过 `inspect-with-objdump` 和本机 `llvm-objdump` 读取原始 PE 节表，再反汇编上述 63 段原始函数字节，输出完整。节表记录为 `ev_a2e6639604d5dcfa3c06884bb0992eafb217d961f63545ba443d93e63998445e`，函数指令记录为 `ev_fd4f6d5c244c899439179b845e55ee6385575882597fa8e3523982a6fe2e9a8f`。每段都含对应的 64 位 native 标识。在正常调用路径中，55 个句柄参数位置从预期的 VM 槽读出 32 位，11 个句柄返回位置将 32 位结果符号扩展并写入一个 64 位槽。例如 `CAM::CREATE_CAMERA` 返回 `Cam`，`CAM::DOES_CAM_EXIST` 从第 0 槽取 `Cam`，`CAM::SET_CAM_ACTIVE_WITH_INTERP` 从第 0、1 槽各取一个 `Cam`。

[逐哈希记录](../profiles/xbox-1.0.2.1-handle-abi.tsv) 保存已观察的输入槽序号和返回拓宽方式。生成器会将候选声明逐项与它核对。五种句柄的用途及 63 个函数名沿用社区记录的 `corroborated` 标签；这次本地核查只验证标识与句柄传递方式。运行测试使用独立 SDK 宿主，游戏内行为仍待验证。

## VIctory 宿主接入证据

游戏目录的 `README.txt` 指定 `codec-d/cool_fox` 提交 `f4b48ad766ddbec1a1867022cd42f7645b0dd55e`。核对同一 Git 对象的源码快照、构建说明和启动命令后，此版的常规第三方脚本插件 ABI 仍缺少公开契约。旁边的 Foxhound 启动器另有 DLL 加载目录说明，可以确认加载约定，游戏帧回调和 native 接口仍待确认。

该提交的 `crates/victory-gpu/src/host.rs` 中，`Meter::frame` 为每次呈现发出带 `token` 的 `victory_gpu::frame` 调试事件（要求 `diagnostics` 特性），累计约一秒后输出包含 `indirect mesh dispatches` 的信息级统计。游戏目录所附 VIctory 可执行文件含该调试目标名称。文本事件读入器按实际记录驱动本项目的插件。两种记录的时间粒度分别是一次呈现与一次统计周期。

验证时从本机既有的 `foxhound-20261201-113206.log` 读到三条统计事件，独立宿主为插件送出三个 tick。呈现事件和 64 位 token 从解析器到 DLL 的传递使用合成记录验证。日志中的主程序名与包入口相符；日志本身缺少包的完整指纹，因此这一结果只证明事件格式互通。

## 可复核的 REA 记录

| 输入或操作 | SHA-256 或 REA Evidence ID |
| --- | --- |
| V 发行 ZIP | `b64c97c3353906f14621e7e9511e4aec2a7d436ecc21ed124d3816585e2e6188` |
| 发行 ZIP 的 REA 清单 | `ev_8afacfa82afb5b3b77bbc743c4b6ebeac1b3bed29ea7c30e0e0b376c00df1d01` |
| SDK ZIP | `56b6ad265b2b93aa4e73f79f97949d72f3683a35576b977e63dde91c6485fe22` |
| SDK ZIP 的 REA 清单 | `ev_1c3f421378451ef5cc295aa4521bfc13cf88e145265d374c1d30490562dbb7b3` |
| V 运行时 DLL | `126be57ca9dca00e471f9de611766009c900aad88f89ae6c2926ec62e5aaeb4f` |
| V DLL 的 REA PE 资源检查 | `ev_2820f337b13c207ff91419d1fe515adf26be06dad06665ff659e677f4b8575fd` |
| V DLL 的 REA CLI 反汇编，后端为 MSVC 附带的 `llvm-objdump` | `ev_3246b4fa01df07cf2eb5dfb890a9f582eeaafce0e5d6382a085d9c8bf0f84440` |
| Xbox Scarlett 主程序 | `e95020b2fa4a721db3df59fdecf75621730ac559d8835252f6c3b658d5a08993` |
| Xbox 主程序的 REA PE 资源检查 | `ev_56bedf19ca73b216cdd683c6e4c24be0ddf4f8fb83ce65bca149b83e33d95e38` |

两个 ZIP 的文本成员、示例代码、DLL 的 PE 导入导出表均与上述记录交叉核对。可在 VS 开发者命令行用 `dumpbin /exports ScriptHookV.dll` 与 `dumpbin /imports NativeTrainer.asi` 重查公开边界。REA 的 `inspect-with-objdump` 使用本地指定的 `llvm-objdump.exe` 读取目标，返回完整输出，记录的目标前后哈希相同。
