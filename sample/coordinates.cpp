#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>

#include "natives.h"

#include <chrono>
#include <filesystem>
#include <iomanip>
#include <limits>
#include <locale>
#include <memory>
#include <optional>
#include <sstream>
#include <stdexcept>
#include <string>

namespace {

using Clock = std::chrono::steady_clock;
constexpr auto sample_interval = std::chrono::milliseconds(200);

struct Sample {
    uint64_t update;
    shvi::NativeStatus status;
    Ped ped;
    Vector3 coords;
};

struct CoordinatesLog {
    explicit CoordinatesLog(const shvi_plugin_start_info& info)
        : session(info.session), build(info.build) {}

    ~CoordinatesLog()
    {
        if (file != INVALID_HANDLE_VALUE) {
            CloseHandle(file);
        }
    }

    std::string session;
    std::string build;
    HANDLE file = INVALID_HANDLE_VALUE;
    shvi_coordinates_hud_fn hud = nullptr;
    std::optional<shvi::NativeStatus> last_status;
    Clock::time_point last_written{};
};

const char* status_name(shvi::NativeStatus status) noexcept
{
    switch (status) {
    case shvi::NativeStatus::ok:
        return "ok";
    case shvi::NativeStatus::no_player:
        return "no_player";
    default:
        return "unavailable";
    }
}

void write_string(std::ostream& output, const std::string& text)
{
    constexpr char hex[] = "0123456789abcdef";
    output << '"';
    for (const unsigned char byte : text) {
        if (byte < 0x20) {
            output << "\\u00" << hex[byte >> 4] << hex[byte & 0xf];
        } else {
            if (byte == '"' || byte == '\\') {
                output << '\\';
            }
            output << static_cast<char>(byte);
        }
    }
    output << '"';
}

void append(const CoordinatesLog& log, const char* event, const Sample* value = nullptr)
{
    const auto time = std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::system_clock::now().time_since_epoch()).count();
    std::ostringstream row;
    row.imbue(std::locale::classic());
    row << "{\"event\":\"" << event << "\",\"session\":";
    write_string(row, log.session);
    row << ",\"build\":";
    write_string(row, log.build);
    row << ",\"time_ms\":" << time;
    if (value) {
        row << ",\"update\":" << value->update << ",\"status\":\"" << status_name(value->status) << '"';
        if (value->status == shvi::NativeStatus::ok) {
            row << ",\"ped\":" << value->ped << std::setprecision(std::numeric_limits<float>::max_digits10)
                << ",\"x\":" << value->coords.x << ",\"y\":" << value->coords.y << ",\"z\":" << value->coords.z;
        }
    }
    row << "}\n";

    const auto bytes = row.str();
    DWORD written = 0;
    if (!WriteFile(log.file, bytes.data(), static_cast<DWORD>(bytes.size()), &written, nullptr) ||
        written != bytes.size()) {
        throw std::runtime_error("Could not append a Coordinates log record");
    }
}

int32_t start_log(const shvi_plugin_start_info* info, void** context, shvi_coordinates_hud_fn sink)
{
    if (!context) {
        return 1;
    }
    *context = nullptr;
    if (!info || info->struct_size != sizeof(shvi_plugin_start_info) ||
        info->abi_version != SHVI_PLUGIN_ABI_VERSION || !info->session || !info->build || !info->log_dir) {
        return 1;
    }
    auto log = std::make_unique<CoordinatesLog>(*info);
    log->hud = sink;
    const std::filesystem::path directory(info->log_dir);
    std::filesystem::create_directories(directory);
    const auto path = directory / L"Coordinates.jsonl";
    log->file = CreateFileW(path.c_str(), FILE_APPEND_DATA, FILE_SHARE_READ | FILE_SHARE_WRITE,
        nullptr, OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (log->file == INVALID_HANDLE_VALUE) {
        return 1;
    }
    append(*log, "start");
    *context = log.release();
    return 0;
}

int32_t SHVI_CALL start(const shvi_plugin_start_info* info, void** context)
{
    return start_log(info, context, nullptr);
}

void SHVI_CALL update(void* context, const shvi_snapshot* snapshot)
{
    auto& log = *static_cast<CoordinatesLog*>(context);
    const shvi::SnapshotScope native_calls(*snapshot);
    const Ped ped = PLAYER::PLAYER_PED_ID();
    Sample value{snapshot->update_seq, shvi::last_native_status(), ped, {}};
    if (value.status == shvi::NativeStatus::ok) {
        value.coords = ENTITY::GET_ENTITY_COORDS(value.ped, true);
        value.status = shvi::last_native_status();
    }

    const auto now = Clock::now();
    const bool transitioned = log.last_status != value.status;
    log.last_status = value.status;
    if (transitioned || now - log.last_written >= sample_interval) {
        if (log.hud) {
            const shvi_coordinates_hud_sample display{
                static_cast<int32_t>(value.status), value.coords.x, value.coords.y, value.coords.z};
            log.hud(&display);
        }
        append(log, "sample", &value);
        log.last_written = now;
    }
}

void SHVI_CALL stop(void* context)
{
    const std::unique_ptr<CoordinatesLog> log(static_cast<CoordinatesLog*>(context));
    if (log) {
        append(*log, "stop");
    }
}

} // namespace

extern "C" SHVI_PLUGIN_API int32_t SHVI_CALL shvi_plugin_start_with_coordinates_hud(
    const shvi_plugin_start_info* info, void** context, shvi_coordinates_hud_fn sink)
{
    return start_log(info, context, sink);
}

int32_t SHVI_CALL shvi_plugin_get_api(uint32_t abi, shvi_plugin_api* api)
{
    if (!api || abi != SHVI_PLUGIN_ABI_VERSION) {
        return 1;
    }
    *api = {sizeof(shvi_plugin_api), SHVI_PLUGIN_ABI_VERSION, start, update, stop};
    return 0;
}
