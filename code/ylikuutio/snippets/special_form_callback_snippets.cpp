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

#include "special_form_callback_snippets.hpp"
#include "code/ylikuutio/data/any_value.hpp"
#include "code/ylikuutio/ontology/universe.hpp"
#include "code/ylikuutio/ontology/variable.hpp"

// Include standard headers
#include <optional> // std::optional
#include <string>   // std::string

namespace yli::snippets
{
    std::optional<data::AnyValue> set_variable_const_std_string(
        ontology::Variable& variable,
        const std::string& new_value)
    {
        // Usage:
        // to set variable: set2 <variable-name> <variable-value>

        // Set a new value and call activate callback if there is such.
        return variable.set(new_value);
    }

    std::optional<data::AnyValue> set_variable_variable(
        ontology::Variable& dest_variable,
        const ontology::Universe&, // A context is needed so that correct `Variable` is bound to the function call.
        const ontology::Variable& src_variable)
    {
        // Usage:
        // to set variable: set <dest-variable-name> <src-variable-name>

        // Set a new value and call activate callback if there is such.

        if (const std::optional<data::AnyValue> any_value = src_variable.get()) [[likely]]
        {
            return dest_variable.set(any_value.value());
        }

        return std::nullopt;
    }
}
