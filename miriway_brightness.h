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

namespace miriway
{
// Controls one Linux backlight through D-Bus and the caller's logind session.
// Methods block until the D-Bus call completes and return false on failure.
class Brightness
{
public:
    [[nodiscard]] bool increase() const;
    [[nodiscard]] bool decrease() const;
};
}

#endif // MIRIWAY_BRIGHTNESS_H