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

#ifndef YLIKUUTIO_ONTOLOGY_CONSOLE_LISP_SPECIAL_FORM_HPP_INCLUDED
#define YLIKUUTIO_ONTOLOGY_CONSOLE_LISP_SPECIAL_FORM_HPP_INCLUDED

#include "child_module.hpp"
#include "generic_parent_module.hpp"
#include "lisp_special_form.hpp"
#include "code/ylikuutio/data/any_value.hpp"

// Include standard headers
#include <cstddef> // std::size_t
#include <optional> // std::optional
#include <string>   // std::string
#include <string_view> // std::string_view
#include <vector>   // std::vector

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
    template<typename T1, std::size_t DataSize>
    class MemoryAllocator;

    struct AllocationData;
}

namespace yli::ontology
{
    class Entity;
    class Universe;
    class Scene;
    class Console;
    struct ConsoleLispSpecialFormStruct;

    class ConsoleLispSpecialForm final : public LispSpecialForm
    {
    public:
        ConsoleLispSpecialForm(
            memory::AllocationData&& allocation_data,
            core::Application& application,
            Universe& universe,
            const ConsoleLispSpecialFormStruct& console_lisp_special_form_struct,
            GenericParentModule* console_parent_module);

        ConsoleLispSpecialForm(const ConsoleLispSpecialForm&) = delete; // Delete copy constructor.
        ConsoleLispSpecialForm& operator=(const ConsoleLispSpecialForm&) = delete; // Delete copy assignment.

        ~ConsoleLispSpecialForm() override = default;

        Console* get_console() const;

        std::string_view get_type() const override;

        Entity* get_parent() const override;

        std::size_t get_number_of_children() const override;

        std::size_t get_number_of_descendants() const override;

        Scene* get_scene() const override;

        std::optional<data::AnyValue> execute(const std::vector<std::string>& parameter_vector,
                                              lisp::ErrorLog& error_log) const;

        template<typename T1, std::size_t DataSize>
        friend class memory::MemoryAllocator;

        ChildModule child_of_console;
        GenericParentModule parent_of_generic_console_lisp_special_form_overloads;
    };
}

#endif
