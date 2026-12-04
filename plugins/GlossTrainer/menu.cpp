#include "menu.h"

#include <cmath>
#include <cwchar>
#include <iterator>
#include <utility>

namespace gloss
{
    namespace
    {
        enum class Item
        {
            page,
            action,
            wanted,
            vehicle,
            hour,
            weather,
            distance,
            toggle,
            ped,
            x,
            y,
            z,
            theme
        };
        struct Entry
        {
            const wchar_t *label;
            Item item;
            uint32_t command = 0;
            const wchar_t *description = L"";
            Page destination = Page::home;
        };
        constexpr Entry home[] = {
            {L"玩家", Item::page, 0, L"生命与通缉", Page::player}, {L"载具", Item::page, 0, L"生成车辆", Page::vehicles}, {L"世界", Item::page, 0, L"时间与天气", Page::world}, {L"传送", Item::page, 0, L"位置与距离", Page::teleport}, {L"玩家信息", Item::page, 0, L"角色与坐标", Page::info}, {L"设置", Item::page, 0, L"外观", Page::settings}};
        constexpr Entry player[] = {{L"恢复生命与护甲", Item::action, SHVI_TRAINER_HEAL},
                                    {L"通缉等级", Item::wanted, SHVI_TRAINER_SET_WANTED},
                                    {L"清除通缉", Item::action, SHVI_TRAINER_CLEAR_WANTED},
                                    {L"永不通缉", Item::toggle, SHVI_TRAINER_NEVER_WANTED}};
        constexpr Entry vehicles[] = {{L"生成载具", Item::vehicle, SHVI_TRAINER_VEHICLE}};
        constexpr Entry world[] = {{L"设置时间", Item::hour, SHVI_TRAINER_SET_HOUR}, {L"切换天气", Item::weather, SHVI_TRAINER_WEATHER}, {L"暂停时间", Item::toggle, SHVI_TRAINER_PAUSE_CLOCK}, {L"锁定天气", Item::toggle, SHVI_TRAINER_FREEZE_WEATHER}};
        constexpr Entry teleport[] = {{L"保存当前位置", Item::action, SHVI_TRAINER_SAVE_POSITION},
                                      {L"回到已存位置", Item::action, SHVI_TRAINER_RETURN_POSITION},
                                      {L"向前传送", Item::distance, SHVI_TRAINER_FORWARD}};
        constexpr Entry info[] = {{L"角色 ID", Item::ped}, {L"X", Item::x}, {L"Y", Item::y}, {L"Z", Item::z}};
        constexpr Entry settings[] = {{L"菜单主题", Item::theme}};
        constexpr const wchar_t *weathers[] = {L"艳阳", L"晴朗", L"多云", L"阴天", L"有雾", L"下雨", L"雷暴", L"烟霾", L"有风"};
        struct PageData
        {
            const wchar_t *title;
            const Entry *rows;
            int count;
        };
        template <size_t N>
        constexpr PageData page(const wchar_t *title, const Entry (&rows)[N]) { return {title, rows, static_cast<int>(N)}; }
        constexpr PageData pages[] = {page(L"主菜单", home), page(L"玩家", player), page(L"载具", vehicles), page(L"世界", world),
                                      page(L"传送", teleport), page(L"玩家信息", info), page(L"设置", settings)};
        int wrap(int n, int count) { return (n + count) % count; }
        std::wstring coordinate(float number)
        {
            wchar_t text[56]{};
            std::swprintf(text, std::size(text), L"%.2f", static_cast<double>(number));
            return text;
        }
        std::wstring choice(const std::wstring &text) { return L"‹  " + text + L"  ›"; }
    } // namespace

    void Menu::toggle()
    {
        open = !open;
        page_ = Page::home;
        selected_ = home_selection_;
        clear_message();
    }
    void Menu::set_message(std::wstring message) { message_ = std::move(message); }

    std::optional<Command> Menu::press(Key key)
    {
        if (!open)
            return {};
        const auto &page_data = pages[static_cast<int>(page_)];
        const Entry &entry = page_data.rows[selected_];
        clear_message();
        if (key == Key::back)
        {
            if (page_ == Page::home)
                toggle();
            else
            {
                page_ = Page::home;
                selected_ = home_selection_;
            }
            return {};
        }
        if (key == Key::up || key == Key::down)
        {
            selected_ = wrap(selected_ + (key == Key::down ? 1 : -1), page_data.count);
            if (page_ == Page::home)
                home_selection_ = selected_;
            return {};
        }
        if (entry.item == Item::page && key == Key::accept)
        {
            page_ = entry.destination;
            selected_ = 0;
            return {};
        }
        if (entry.command && !connected_)
        {
            set_message(L"此宿主仅提供玩家读数");
            return {};
        }
        const int delta = key == Key::left ? -1 : key == Key::right ? 1
                                                                    : 0;
        int value = 0;
        switch (entry.item)
        {
        case Item::wanted:
            value = wanted_ = wrap(wanted_ + delta, 6);
            break;
        case Item::vehicle:
            value = vehicle_ = wrap(vehicle_ + delta, 9);
            break;
        case Item::hour:
            value = hour_ = wrap(hour_ + delta, 24);
            break;
        case Item::weather:
            value = weather_ = wrap(weather_ + delta, static_cast<int>(std::size(weathers)));
            break;
        case Item::distance:
            if (delta)
                distance_ = distance_ == 10 ? 50 : 10;
            value = distance_;
            break;
        case Item::toggle:
            if (delta)
                requested_on_[entry.command] = !requested_on_[entry.command];
            value = requested_on_[entry.command] ? 1 : 0;
            break;
        case Item::theme:
            dark_ = !dark_;
            return {};
        default:
            break;
        }
        if (key == Key::accept && entry.command)
            return Command{entry.command, value};
        return {};
    }

    View Menu::view(const shvi_snapshot &frame) const
    {
        const auto &p = pages[static_cast<int>(page_)];
        View view{p.title, message_, {}, selected_, dark_, connected_};
        const bool valid = frame.state == SHVI_SNAPSHOT_VALID && std::isfinite(frame.x) && std::isfinite(frame.y) && std::isfinite(frame.z);
        const auto missing = frame.state == SHVI_SNAPSHOT_NO_PLAYER ? L"无角色" : L"暂无读数";
        for (int i = 0; i < p.count; ++i)
        {
            const auto &e = p.rows[i];
            Row row{e.label, e.description, e.command != 0 && !connected_, e.item == Item::page};
            switch (e.item)
            {
            case Item::wanted:
                row.detail = choice(std::to_wstring(wanted_) + L" 星");
                break;
            case Item::vehicle:
                row.detail = choice(L"车辆 " + std::to_wstring(vehicle_ + 1));
                break;
            case Item::hour:
                row.detail = choice((hour_ < 10 ? L"0" : L"") + std::to_wstring(hour_) + L":00");
                break;
            case Item::weather:
                row.detail = choice(weathers[weather_]);
                break;
            case Item::distance:
                row.detail = choice(std::to_wstring(distance_) + L" m");
                break;
            case Item::toggle:
                row.detail = choice(requested_on_[e.command] ? L"设为开启" : L"设为关闭");
                break;
            case Item::theme:
                row.detail = choice(dark_ ? L"深色" : L"浅色");
                break;
            case Item::ped:
                row.detail = valid ? std::to_wstring(frame.ped) : missing;
                break;
            case Item::x:
                row.detail = valid ? coordinate(frame.x) : missing;
                break;
            case Item::y:
                row.detail = valid ? coordinate(frame.y) : missing;
                break;
            case Item::z:
                row.detail = valid ? coordinate(frame.z) : missing;
                break;
            default:
                break;
            }
            view.rows.push_back(std::move(row));
        }
        return view;
    }
} // namespace gloss
