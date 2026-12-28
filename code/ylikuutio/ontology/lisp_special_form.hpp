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

#ifndef YLIKUUTIO_ONTOLOGY_LISP_SPECIAL_FORM_HPP_INCLUDED
#define YLIKUUTIO_ONTOLOGY_LISP_SPECIAL_FORM_HPP_INCLUDED

#include "entity.hpp"

// Include standard headers
#include <cstddef>    // std::size_t

namespace yli::core
{
    class Application;
}

namespace yli::memory
{
    struct AllocationData;
}

namespace yli::ontology
{
    class Universe;
    struct LispSpecialFormStruct;

    class LispSpecialForm : public Entity
    {
        public:
            LispSpecialForm(
                    memory::AllocationData&& allocation_data,
                    core::Application& application,
                    Universe& universe,
                    const LispSpecialFormStruct& lisp_special_form_struct);

            ~LispSpecialForm() override = default;

            LispSpecialForm(const LispSpecialForm&) = delete;            // Delete copy constructor.
            LispSpecialForm& operator=(const LispSpecialForm&) = delete; // Delete copy assignment.
    };
}

#endif
