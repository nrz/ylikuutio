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

#ifndef YLIKUUTIO_ONTOLOGY_ABSTRACT_CONSOLE_LISP_SPECIAL_FORM_OVERLOAD_HPP_INCLUDED
#define YLIKUUTIO_ONTOLOGY_ABSTRACT_CONSOLE_LISP_SPECIAL_FORM_OVERLOAD_HPP_INCLUDED

#include "abstract_lisp_special_form_overload.hpp"
#include "child_module.hpp"

// Include standard headers
#include <cstddef> // std::size_t

namespace yli::core
{
    class Application;
}

namespace yli::memory
{
    template<typename T1, std::size_t DataSize>
    class MemoryAllocator;

    struct AllocationData;
}

namespace yli::ontology
{
    class GenericParentModule;
    class Entity;
    class Universe;
    class Scene;

    class AbstractConsoleLispSpecialFormOverload : public AbstractLispSpecialFormOverload
    {
    public:
        AbstractConsoleLispSpecialFormOverload(
            memory::AllocationData&& allocation_data,
            core::Application& application,
            Universe& universe,
            GenericParentModule* console_lisp_special_form_parent_module);

        AbstractConsoleLispSpecialFormOverload(const AbstractConsoleLispSpecialFormOverload&) = delete;

        // Delete copy constructor.
        AbstractConsoleLispSpecialFormOverload& operator=(const AbstractConsoleLispSpecialFormOverload&) = delete;

        // Delete copy assignment.

        ~AbstractConsoleLispSpecialFormOverload() override = default;

        template<typename T1, std::size_t DataSize>
        friend class memory::MemoryAllocator;

        Entity* get_parent() const override;

        std::size_t get_number_of_children() const override;

        std::size_t get_number_of_descendants() const override;

        Scene* get_scene() const override;

        ChildModule child_of_console_lisp_special_form;
    };
}

#endif
