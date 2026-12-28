// Ylikuutio - A 3D game and simulation engine.
//
// Copyright (C) 2015-2026 Antti Nuortimo.
//
// This program is free software: you can redistribute it and/or modify
// it under the terms of the GNU Affero General Public License as
// published by the Free Software Foundation, either version 3 of the
// License, or (at your option) any later version.
//
// This program is distributed in the hope that it will be useful,
// but WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
// GNU Affero General Public License for more details.
//
// You should have received a copy of the GNU Affero General Public License
// along with this program.  If not, see <https://www.gnu.org/licenses/>.

#include "arithmetic_callback_snippets.hpp"
#include "code/ylikuutio/data/any_value.hpp"

// Include standard headers
#include <optional> // std::optional

namespace yli::snippets
{
    std::optional<data::AnyValue> add_2_floats(const float number1, const float number2)
    {
        return data::AnyValue { number1 + number2 };
    }

    std::optional<data::AnyValue> subtract_2_floats(const float number1, const float number2)
    {
        return data::AnyValue { number1 - number2 };
    }

    std::optional<data::AnyValue> multiply_2_floats(const float number1, const float number2)
    {
        return data::AnyValue { number1 * number2 };
    }

    std::optional<data::AnyValue> divide_2_floats(const float number1, const float number2)
    {
        return data::AnyValue { number1 / number2 };
    }

    std::optional<data::AnyValue> add_2_doubles(const double number1, const double number2)
    {
        return data::AnyValue { number1 + number2 };
    }

    std::optional<data::AnyValue> subtract_2_doubles(const double number1, const double number2)
    {
        return data::AnyValue { number1 - number2 };
    }

    std::optional<data::AnyValue> multiply_2_doubles(const double number1, const double number2)
    {
        return data::AnyValue { number1 * number2 };
    }

    std::optional<data::AnyValue> divide_2_doubles(const double number1, const double number2)
    {
        return data::AnyValue { number1 / number2 };
    }
}
