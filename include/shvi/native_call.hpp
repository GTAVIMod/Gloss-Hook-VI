#ifndef SHVI_NATIVE_CALL_HPP
#define SHVI_NATIVE_CALL_HPP

#include "shvi/game_native.h"

#include <array>
#include <cstddef>
#include <cstring>
#include <limits>
#include <type_traits>

namespace shvi::natives
{

    // These handles use the same single-cell representation as signed 32-bit integers.
    enum class Cam : int32_t {};
    enum class Blip : int32_t {};
    enum class Interior : int32_t {};
    enum class ScrHandle : int32_t {};
    enum class ItemSet : int32_t {};

    // A GTA VI entity reference occupies two VM cells. Preserve both verbatim.
    struct Entity
    {
        std::array<uint64_t, 2> cells{};
    };
    struct Ped : Entity
    {
    };
    struct Vehicle : Entity
    {
    };
    struct Object : Entity
    {
    };
    struct Vector3
    {
        float x{}, y{}, z{};
    };

} // namespace shvi::natives

namespace shvi::native_detail
{

    static_assert(sizeof(float) == 4 && std::numeric_limits<float>::is_iec559,
                  "GTA VI VM scalars require IEEE 754 binary32");

    template <typename T>
    constexpr bool is_entity = std::is_base_of_v<natives::Entity, T>;

    template <typename T>
    constexpr bool is_single_slot_handle =
        std::is_same_v<T, natives::Cam> || std::is_same_v<T, natives::Blip> ||
        std::is_same_v<T, natives::Interior> || std::is_same_v<T, natives::ScrHandle> ||
        std::is_same_v<T, natives::ItemSet>;

    template <typename T>
    constexpr std::size_t width()
    {
        if constexpr (is_entity<T> || std::is_same_v<T, natives::Vector3>)
            return 2;
        else
        {
            static_assert(std::is_same_v<T, int32_t> || std::is_same_v<T, uint32_t> ||
                              std::is_same_v<T, float> || std::is_same_v<T, bool> ||
                              is_single_slot_handle<T>,
                          "Unsupported native type");
            return 1;
        }
    }

    inline uint32_t float_bits(float value) noexcept
    {
        uint32_t bits;
        std::memcpy(&bits, &value, sizeof(bits));
        return bits;
    }

    inline float as_float(uint32_t bits) noexcept
    {
        float value;
        std::memcpy(&value, &bits, sizeof(value));
        return value;
    }

    template <typename T>
    void pack(uint64_t *&next, T value) noexcept
    {
        if constexpr (is_entity<T>)
        {
            *next++ = value.cells[0];
            *next++ = value.cells[1];
        }
        else if constexpr (std::is_same_v<T, natives::Vector3>)
        {
            *next++ = uint64_t(float_bits(value.x)) | (uint64_t(float_bits(value.y)) << 32);
            *next++ = float_bits(value.z);
        }
        else if constexpr (std::is_same_v<T, float>)
        {
            *next++ = float_bits(value);
        }
        else
        {
            // Signed integers and handles occupy the low 32 bits, BOOL uses 0 or 1.
            *next++ = static_cast<uint32_t>(value);
        }
    }

    template <typename T>
    void unpack(const uint64_t *cells, T &value) noexcept
    {
        const auto low = static_cast<uint32_t>(cells[0]);
        if constexpr (is_entity<T>)
        {
            value.cells = {cells[0], cells[1]};
        }
        else if constexpr (std::is_same_v<T, natives::Vector3>)
        {
            value = {as_float(low), as_float(static_cast<uint32_t>(cells[0] >> 32)),
                     as_float(static_cast<uint32_t>(cells[1]))};
        }
        else if constexpr (std::is_same_v<T, float>)
        {
            value = as_float(low);
        }
        else if constexpr (std::is_same_v<T, int32_t> || is_single_slot_handle<T>)
        {
            int32_t signed_value;
            std::memcpy(&signed_value, &low, sizeof(signed_value));
            value = static_cast<T>(signed_value);
        }
        else if constexpr (std::is_same_v<T, bool>)
        {
            value = low != 0;
        }
        else
        {
            value = low;
        }
    }

    template <typename... Args>
    shvi_status dispatch(shvi_context *context, uint64_t build, uint64_t hash,
                         uint64_t *result, uint32_t retc, Args... args) noexcept
    {
        if constexpr (sizeof...(Args) == 0)
        {
            return shvi_invoke_game_native(context, build, hash, nullptr, 0, result, retc);
        }
        else
        {
            std::array<uint64_t, (width<Args>() + ...)> cells;
            auto *next = cells.data();
            (pack(next, args), ...);
            return shvi_invoke_game_native(context, build, hash, cells.data(),
                                           static_cast<uint32_t>(cells.size()), result, retc);
        }
    }

    template <typename T, typename... Args>
    shvi_status call_result(shvi_context *context, uint64_t build, uint64_t hash,
                            T &out, Args... args) noexcept
    {
        std::array<uint64_t, width<T>()> cells{};
        const auto status = dispatch(context, build, hash, cells.data(),
                                     static_cast<uint32_t>(cells.size()), args...);
        if (status == SHVI_OK)
            unpack(cells.data(), out);
        return status;
    }

    template <typename... Args>
    shvi_status call_void(shvi_context *context, uint64_t build, uint64_t hash, Args... args) noexcept
    {
        return dispatch(context, build, hash, nullptr, 0, args...);
    }

} // namespace shvi::native_detail
#endif
