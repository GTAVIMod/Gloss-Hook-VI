#pragma once

#include <cstdint>
#include <optional>

namespace shvi
{
    class Tick;
}

namespace sample
{

    struct CounterSnapshot
    {
        std::uint64_t queries{};
        std::uint64_t archive_size{};
        std::optional<std::uint64_t> present_token;
    };

    class Counter
    {
    public:
        void on_tick(const shvi::Tick &tick) noexcept;
        const CounterSnapshot &snapshot() const noexcept { return snapshot_; }

    private:
        CounterSnapshot snapshot_;
    };

} // namespace sample
