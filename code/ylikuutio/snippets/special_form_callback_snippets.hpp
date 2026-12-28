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

#ifndef YLIKUUTIO_SNIPPETS_SPECIAL_FORM_CALLBACK_SNIPPETS_HPP_INCLUDED
#define YLIKUUTIO_SNIPPETS_SPECIAL_FORM_CALLBACK_SNIPPETS_HPP_INCLUDED

// Include standard headers
#include <optional> // std::optional

namespace yli::data
{
    class AnyValue;
}

namespace yli::ontology
{
    class Universe;
    class Variable;
}

// Include standard headers
#include <optional> // std::optional
#include <string>   // std::string

namespace yli::snippets
{
    std::optional<data::AnyValue> set_variable_const_std_string(
        ontology::Variable& variable,
        const std::string& new_value);

    std::optional<data::AnyValue> set_variable_variable(
        ontology::Variable& dest_variable,
        const ontology::Universe&, // A context is needed so that correct `Variable` is bound to the function call.
        const ontology::Variable& src_variable);
}

#endif
