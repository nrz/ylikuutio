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

#include "console_lisp_special_form.hpp"
#include "console.hpp"
#include "abstract_console_lisp_special_form_overload.hpp"
#include "result.hpp"
#include "console_lisp_special_form_struct.hpp"
#include "get_number_of_descendants.hpp"
#include "code/ylikuutio/data/any_value.hpp"
#include "code/ylikuutio/lisp/lisp_exception.hpp"

// Include standard headers
#include <cstddef> // std::size_t
#include <optional> // std::optional
#include <string>   // std::string
#include <string_view> // std::string_view
#include <utility>     // std::move
#include <vector>   // std::vector

#include "code/ylikuutio/lisp/error_log.hpp"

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
    class GenericParentModule;
    class Entity;
    class Universe;
    class Scene;

    Console* ConsoleLispSpecialForm::get_console() const
    {
        return static_cast<Console*>(this->get_parent());
    }

    std::string_view ConsoleLispSpecialForm::get_type() const
    {
        return "yli::ontology::ConsoleLispSpecialForm*";
    }

    Entity* ConsoleLispSpecialForm::get_parent() const
    {
        return this->child_of_console.get_parent();
    }

    ConsoleLispSpecialForm::ConsoleLispSpecialForm(
        memory::AllocationData&& allocation_data,
        core::Application& application,
        Universe& universe,
        const ConsoleLispSpecialFormStruct& console_lisp_special_form_struct,
        GenericParentModule* const console_parent_module)
        : LispSpecialForm(std::move(allocation_data), application, universe, console_lisp_special_form_struct),
          child_of_console(console_parent_module, *this),
          parent_of_generic_console_lisp_special_form_overloads(
              *this,
              this->registry,
              "generic_console_lisp_special_form_overloads")
    { }

    std::size_t ConsoleLispSpecialForm::get_number_of_children() const
    {
        return this->parent_of_generic_console_lisp_special_form_overloads.get_number_of_children();
    }

    std::size_t ConsoleLispSpecialForm::get_number_of_descendants() const
    {
        return ontology::get_number_of_descendants(
            this->parent_of_generic_console_lisp_special_form_overloads.child_pointer_vector);
    }

    Scene* ConsoleLispSpecialForm::get_scene() const
    {
        // `ConsoleLispSpecialForm` does not belong in any `Scene`.
        return nullptr;
    }

    std::optional<data::AnyValue> ConsoleLispSpecialForm::execute(const std::vector<std::string>& parameter_vector,
                                                                  lisp::ErrorLog& error_log) const
    {
        // The execution of a `ConsoleLispSpecialForm` proceeds as follows:
        // The execution of `AbstractConsoleLispSpecialFormOverload` children of
        // this `ConsoleLispSpecialForm` is attempted in ID order, in
        // the order of the child pointer vector.
        //
        // If the variable binding succeeds, then that
        // `AbstractConsoleLispSpecialFormOverload` is called and its return value
        // is returned.
        //
        // If the variable binding fails, then next
        // `AbstractConsoleLispSpecialFormOverload` in attempted etc.
        //
        // If variable binding fails for all `AbstractConsoleLispSpecialFormOverload`s,
        // then `std::nullopt` is returned.
        //
        // If there are no `AbstractConsoleLispSpecialFormOverload`s,
        // then `std::nullopt` is returned as well.

        for (const auto it : this->parent_of_generic_console_lisp_special_form_overloads.child_pointer_vector)
        {
            Result result =
                    static_cast<AbstractConsoleLispSpecialFormOverload*>(it)->execute(parameter_vector, error_log);

            if (result)
            {
                return result.data;
            }
        }

        if (!error_log.empty())
        {
            throw lisp::LispException { lisp::Error { error_log.at(0) } };
        }

        throw lisp::LispException { lisp::Error { lisp::ErrorType { lisp::ErrorType::Value::RUNTIME_ERROR } } };
    }
}
