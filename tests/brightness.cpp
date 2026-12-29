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

#include "../miriway_brightness.h"

#include <chrono>
#include <condition_variable>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <mutex>
#include <stdexcept>
#include <string>
#include <vector>

namespace fs = std::filesystem;
using namespace std::chrono_literals;

int main()
{
    char name[] = "/tmp/miriway-brightness-XXXXXX";
    auto const directory = mkdtemp(name);
    if (!directory) return 1;
    fs::path const root{directory};
    struct Cleanup
    {
        fs::path const& root;
        ~Cleanup() { fs::remove_all(root); }
    } cleanup{root};

    auto make_device = [&](std::string const& name, std::string const& type, int value)
    {
        auto const path = root / name;
        fs::create_directory(path);
        std::ofstream{path / "type"} << type;
        std::ofstream{path / "brightness"} << value;
        std::ofstream{path / "max_brightness"} << 100;
    };
    make_device("firmware", "firmware", 50);
    make_device("raw", "raw", 1);

    std::mutex mutex;
    std::condition_variable changed;
    std::vector<std::pair<std::string, std::uint32_t>> calls;
    bool release_first = false;
    miriway::Brightness brightness{root, [&](std::string const& device, std::uint32_t value)
    {
        std::unique_lock lock{mutex};
        if (calls.empty())
        {
            calls.emplace_back(device, value);
            changed.notify_all();
            changed.wait_for(lock, 5s, [&] { return release_first; });
        }
        else
        {
            calls.emplace_back(device, value);
        }
        std::ofstream{root / device / "brightness"} << value;
        changed.notify_all();
        return true;
    }};
    auto wait_for_calls = [&](std::size_t count)
    {
        std::unique_lock lock{mutex};
        if (!changed.wait_for(lock, 3s, [&] { return calls.size() >= count; }))
            throw std::runtime_error{"Timed out waiting for brightness adjustment"};
    };

    brightness.set_device("raw");
    brightness.decrease();
    wait_for_calls(1);
    auto const before = std::chrono::steady_clock::now();
    brightness.increase();
    brightness.decrease();
    if (std::chrono::steady_clock::now() - before > 1s)
        throw std::runtime_error{"Brightness requests blocked"};
    {
        std::lock_guard lock{mutex};
        release_first = true;
    }
    changed.notify_all();
    wait_for_calls(3);

    std::ofstream{root / "raw" / "brightness"} << 0;
    brightness.decrease();
    brightness.increase();
    brightness.decrease();
    wait_for_calls(6);

    brightness.set_device("");
    brightness.increase();
    wait_for_calls(7);
    brightness.set_device("missing");
    brightness.increase();
    brightness.set_device("raw");
    brightness.increase();
    wait_for_calls(8);

    std::lock_guard lock{mutex};
    std::vector<std::pair<std::string, std::uint32_t>> const expected{
        {"raw", 1}, {"raw", 11}, {"raw", 1},
        {"raw", 0}, {"raw", 10}, {"raw", 1},
        {"firmware", 60}, {"raw", 11}};
    if (calls != expected) throw std::runtime_error{"Unexpected brightness adjustments"};
}
