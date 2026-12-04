#ifndef SHVI_TRAINER_H
#define SHVI_TRAINER_H

#include "shvi/plugin.h"

#ifdef __cplusplus
extern "C" {
#endif

enum shvi_trainer_command {
    SHVI_TRAINER_HEAL = 1,
    SHVI_TRAINER_CLEAR_WANTED = 2,
    SHVI_TRAINER_SET_WANTED = 3, /* 0-5 */
    SHVI_TRAINER_VEHICLE = 4, /* Leila menu index 0-8 (Vehicle 1-9) */
    SHVI_TRAINER_SET_HOUR = 5, /* 0-23, minute set to zero */
    SHVI_TRAINER_WEATHER = 6, /* Leila menu index 0-8 */
    SHVI_TRAINER_SAVE_POSITION = 7,
    SHVI_TRAINER_RETURN_POSITION = 8,
    SHVI_TRAINER_FORWARD = 9, /* Metres, limited to the host's supported values */
    SHVI_TRAINER_NEVER_WANTED = 10, /* 0 off, 1 on */
    SHVI_TRAINER_PAUSE_CLOCK = 11, /* 0 running, 1 paused */
    SHVI_TRAINER_FREEZE_WEATHER = 12 /* 0 normal, 1 frozen */
};

/* Use zero for value with commands that take no argument. Zero return means
 * the command was queued. Nonzero means unsupported or currently unavailable.
 * Call only during this plugin's serialized lifecycle callbacks. The host
 * keeps the callback valid through shvi_close. It must not reenter the runtime.
 */
typedef int32_t (SHVI_CALL *shvi_trainer_command_fn)(uint32_t command, int32_t value);

typedef int32_t (SHVI_CALL *shvi_plugin_start_trainer_fn)(const shvi_plugin_start_info* info,
    void** context, shvi_trainer_command_fn trainer);

/* Optional, used in place of the HUD or regular start when trainer is present.
 * The v1 plugin table and its required callbacks retain their existing layout.
 */
SHVI_PLUGIN_API int32_t SHVI_CALL shvi_plugin_start_with_trainer(const shvi_plugin_start_info* info,
    void** context, shvi_trainer_command_fn trainer);

/* Additive ABI v1. Same contract as shvi_open_directory with an optional
 * trainer callback. Pass null to use the HUD and regular start paths.
 */
SHVI_RUNTIME_API int32_t SHVI_CALL shvi_open_directory_with_trainer(uint32_t abi, const wchar_t* game_exe,
    const wchar_t* plugins_dir, const wchar_t* log_dir, shvi_coordinates_hud_fn sink,
    shvi_plugin_report_fn report, shvi_trainer_command_fn trainer) SHVI_NOEXCEPT;

#ifdef __cplusplus
}
#endif
#endif
