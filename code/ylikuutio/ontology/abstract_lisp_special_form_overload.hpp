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

#ifndef YLIKUUTIO_ONTOLOGY_ABSTRACT_LISP_SPECIAL_FORM_OVERLOAD_HPP_INCLUDED
#define YLIKUUTIO_ONTOLOGY_ABSTRACT_LISP_SPECIAL_FORM_OVERLOAD_HPP_INCLUDED

#include "entity.hpp"
#include "code/ylikuutio/data/any_value.hpp"

// Include standard headers
#include <string>     // std::string
#include <vector>     // std::vector

namespace yli::core
{
    class Application;
}

namespace yli::lisp
{
    class ErrorLog;
}

namespace yli::memory
{
    struct AllocationData;
}

namespace yli::ontology
{
    class Universe;

    class AbstractLispSpecialFormOverload : public Entity
    {
    protected:
        AbstractLispSpecialFormOverload(memory::AllocationData&& allocation_data, core::Application& application, Universe& universe);

    public:
        AbstractLispSpecialFormOverload(const AbstractLispSpecialFormOverload&) = delete; // Delete copy constructor.
        AbstractLispSpecialFormOverload& operator=(const AbstractLispSpecialFormOverload&) = delete; // Delete copy assignment.

        ~AbstractLispSpecialFormOverload() override = default;

        virtual data::AnyValue execute(const std::vector<std::string>& parameter_vector, lisp::ErrorLog& error_log) = 0;
    };
}

#endif
