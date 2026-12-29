/*
 * Copyright © 2026 Octopull Ltd.
 *
 * This program is free software: you can redistribute it and/or modify it
 * under the terms of the GNU General Public License version 3,
 * as published by the Free Software Foundation.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <http://www.gnu.org/licenses/>.
 */

#include "miriway_brightness.h"

#include <gio/gio.h>

#include <algorithm>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <limits>
#include <string>
#include <vector>

namespace
{
namespace fs = std::filesystem;

bool set_brightness(std::string const& device, std::uint32_t brightness)
{
    auto* connection = g_bus_get_sync(G_BUS_TYPE_SYSTEM, nullptr, nullptr);
    if (!connection) return false;

    auto* reply = g_dbus_connection_call_sync(
        connection, "org.freedesktop.login1", "/org/freedesktop/login1/session/auto",
        "org.freedesktop.login1.Session", "SetBrightness",
        g_variant_new("(ssu)", "backlight", device.c_str(), static_cast<guint32>(brightness)),
        G_VARIANT_TYPE_UNIT, G_DBUS_CALL_FLAGS_NONE, -1, nullptr, nullptr);
    g_object_unref(connection);
    if (!reply) return false;
    g_variant_unref(reply);
    return true;
}

bool adjust_brightness(fs::path const& root, bool increase)
{
    std::error_code error;
    std::vector<std::pair<int, fs::path>> devices;
    for (fs::directory_iterator it{root, error}, end; !error && it != end; it.increment(error))
    {
        std::string type;
        std::ifstream{it->path() / "type"} >> type;
        int const priority = type == "firmware" ? 0 : type == "platform" ? 1 : type == "raw" ? 2 : 3;
        devices.emplace_back(priority, it->path());
    }
    if (error || devices.empty()) return false;
    std::sort(devices.begin(), devices.end());

    auto const& device = devices.front().second;
    std::uint64_t current, maximum;
    if (!(std::ifstream{device / "brightness"} >> current) ||
        !(std::ifstream{device / "max_brightness"} >> maximum) ||
        maximum == 0 || maximum > std::numeric_limits<std::uint32_t>::max() || current > maximum)
        return false;

    auto const step = (maximum + 9) / 10;
    auto const target = increase ? std::min(maximum, current + step) : current > step ? current - step : 0;
    return set_brightness(device.filename().string(), static_cast<std::uint32_t>(target));
}
}

bool miriway::Brightness::increase() const
{
    return adjust_brightness("/sys/class/backlight", true);
}

bool miriway::Brightness::decrease() const
{
    return adjust_brightness("/sys/class/backlight", false);
}