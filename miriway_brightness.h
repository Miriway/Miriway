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

#ifndef MIRIWAY_BRIGHTNESS_H
#define MIRIWAY_BRIGHTNESS_H

#include <condition_variable>
#include <cstdint>
#include <deque>
#include <filesystem>
#include <functional>
#include <mutex>
#include <string>
#include <thread>
#include <utility>

namespace miriway
{
class Brightness
{
public:
    using Setter = std::function<bool(std::string const&, std::uint32_t)>;

    Brightness();
    Brightness(std::filesystem::path root, Setter setter);
    ~Brightness();

    void set_device(std::string device);
    void increase();
    void decrease();

private:
    void enqueue(bool increase);
    void run();

    std::filesystem::path const root;
    Setter const setter;
    std::mutex mutex;
    std::condition_variable ready;
    std::deque<std::pair<bool, std::string>> pending;
    std::string device;
    bool stopping = false;
    std::thread worker;
};
}

#endif // MIRIWAY_BRIGHTNESS_H