### 打包

```powershell
xmake f -p windows -a x64 -m release
xmake
```

Release 产物为 [ScriptHookVI.dll](/E:/GitHub/GTAVIMod/Script-Hook-VI/build/release/runtime/ScriptHookVI.dll) 和 [Coordinates.asi](/E:/GitHub/GTAVIMod/Script-Hook-VI/build/release/runtime/plugins/Coordinates.asi)。[构建与安装说明](/E:/GitHub/GTAVIMod/Script-Hook-VI/readme.md)


## 编写独立的 Leila Mod

下面是一个可以单独构建的最小插件。它在第一次收到游戏帧回调时写一条调试消息。把两个文件放在自己的 Mod 项目中。

`xmake.lua`

```lua
set_project("HelloMod")
set_languages("c++17")
set_toolchains("msvc")

target("HelloMod")
    set_kind("shared")
    set_filename("HelloMod.asi")
    add_files("hello.cpp")
    add_defines("SHVI_BUILD_PLUGIN")
    add_includedirs("E:/GitHub/GTAVIMod/Script-Hook-VI/sdk")
```

`hello.cpp`

```cpp
#include <windows.h>
#include "shvi/plugin.h"

namespace {
int32_t SHVI_CALL start(const shvi_plugin_start_info*, void** context)
{
    *context = nullptr;
    return 0;
}

void SHVI_CALL update(void*, const shvi_snapshot* frame)
{
    if (frame->update_seq == 1) {
        OutputDebugStringW(L"HelloMod received its first game frame\n");
    }
}

void SHVI_CALL stop(void*) {}
}

extern "C" SHVI_PLUGIN_API int32_t SHVI_CALL shvi_plugin_get_api(uint32_t abi, shvi_plugin_api* api)
{
    if (!api || abi != SHVI_PLUGIN_ABI_VERSION) return 1;
    *api = {sizeof(*api), SHVI_PLUGIN_ABI_VERSION, start, update, stop};
    return 0;
}
```

在该目录运行 `xmake f -p windows -a x64 -m release` 和 `xmake`，把生成的 `HelloMod.asi` 放入 Leila 安装目录的 `engine/script-hook-vi/plugins/`。下次启动游戏时可在 Leila 的 `logs/game-*.log` 查找 `Script Hook VI: loaded HelloMod.asi`。`OutputDebugStringW` 写入 Windows 调试输出。
