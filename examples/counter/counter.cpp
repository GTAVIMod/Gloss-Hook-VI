#include "counter.hpp"
#include "shvi/plugin.hpp"

namespace sample
{

    void Counter::on_tick(const shvi::Tick &tick) noexcept
    {
        const auto size = tick.script_archive_size();
        const auto token = tick.present_token();

        // Host callbacks can read the previous snapshot during either query.
        if (size)
        {
            ++snapshot_.queries;
            snapshot_.archive_size = *size;
        }
        snapshot_.present_token = token;
    }

} // namespace sample
