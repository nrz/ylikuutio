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

#ifndef YLIKUUTIO_ONTOLOGY_CONSOLE_LISP_SPECIAL_FORM_STRUCT_HPP_INCLUDED
#define YLIKUUTIO_ONTOLOGY_CONSOLE_LISP_SPECIAL_FORM_STRUCT_HPP_INCLUDED

#include "lisp_special_form_struct.hpp"
#include "request.hpp"
#include "code/ylikuutio/lisp/special_form_type.hpp"

// Include standard headers
#include <utility> // std::move

namespace yli::ontology
{
    class Console;

    struct ConsoleLispSpecialFormStruct : LispSpecialFormStruct
    {
        explicit ConsoleLispSpecialFormStruct(Request<Console>&& console_parent, const lisp::SpecialFormType type)
            : LispSpecialFormStruct(type),
              console_parent { std::move(console_parent) }
        { }

        Request<Console> console_parent {};
    };
}

#endif
