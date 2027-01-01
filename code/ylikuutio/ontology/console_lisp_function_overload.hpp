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

#ifndef YLIKUUTIO_ONTOLOGY_CONSOLE_LISP_FUNCTION_OVERLOAD_HPP_INCLUDED
#define YLIKUUTIO_ONTOLOGY_CONSOLE_LISP_FUNCTION_OVERLOAD_HPP_INCLUDED

#include "abstract_console_lisp_function_overload.hpp"
#include "console.hpp"
#include "console_lisp_function.hpp"
#include "code/ylikuutio/data/any_value.hpp"
#include "code/ylikuutio/data/wrap.hpp"
#include "code/ylikuutio/lisp/lisp_templates.hpp"
#include "code/ylikuutio/lisp/error.hpp"
#include "code/ylikuutio/lisp/error_type.hpp"
#include "code/ylikuutio/lisp/error_log.hpp"
#include "code/ylikuutio/lisp/lisp_exception.hpp"

// Include standard headers
#include <cstddef>    // std::size_t
#include <optional>   // std::optional
#include <stdexcept>  // std::runtime_error
#include <string>     // std::string
#include <string_view> // std::string_view
#include <tuple>      // std::apply, std::tuple, std::tuple_cat
#include <utility>    // std::move
#include <vector>     // std::vector

// This is a bit complicated, as the callback may receive different kinds of arguments.
//
// If any lookup or conversion fails, the callback will not be called.
// If `dynamic_cast` from `Entity*` into its subtype results in `nullptr`, the callback will not be called.
// If there is not enough parameters for all conversions, the callback will not be called.
// If not all parameters are consumed, the callback will not be called.
//
// Therefore, the number of provided parameters must match the following equation:
//
// number-of-provided-parameters = number-of-function-arguments - number-of-Universe-arguments - number-of-Console-arguments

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
    class Entity;
    class Universe;
    class Console;
    class GenericParentModule;

    template<typename... Types>
    class ConsoleLispFunctionOverload final : public AbstractConsoleLispFunctionOverload
    {
        ConsoleLispFunctionOverload(
            memory::AllocationData&& allocation_data,
            core::Application& application,
            Universe& universe,
            GenericParentModule* const console_lisp_function_parent_module,
            std::optional<data::AnyValue> (*callback)(Types...))
            : AbstractConsoleLispFunctionOverload(std::move(allocation_data), application, universe,
                                                  console_lisp_function_parent_module),
              callback(callback)
        { }

        ~ConsoleLispFunctionOverload() override = default;

    public:
        ConsoleLispFunctionOverload(const ConsoleLispFunctionOverload&) = delete; // Delete copy constructor.
        ConsoleLispFunctionOverload& operator=(const ConsoleLispFunctionOverload&) = delete; // Delete copy assignment.

        std::string_view get_type() const override
        {
            return "yli::ontology::ConsoleLispFunctionOverload*";
        }

        data::AnyValue execute(const std::vector<std::string>& parameter_vector, lisp::ErrorLog& error_log) override
        {
            const auto console_lisp_function_parent =
                    static_cast<ConsoleLispFunction*>(this->get_parent());

            if (console_lisp_function_parent == nullptr) [[unlikely]]
            {
                throw std::runtime_error(
                    "ERROR: `ConsoleLispFunctionOverload::execute`: `console_lisp_function_parent` is `nullptr`!");
            }

            const auto console_parent_of_lisp_function =
                    static_cast<Console*>(console_lisp_function_parent->get_parent());

            if (console_parent_of_lisp_function == nullptr) [[unlikely]]
            {
                throw std::runtime_error(
                    "ERROR: `LispFunctionOverload::execute`: `console_parent_of_lisp_function` is `nullptr`!");
            }

            // OK, all preconditions for a successful argument binding are met.
            // Now, process the arguments and call.

            std::size_t parameter_i = 0; // Start from the first parameter.
            Entity* environment = &this->universe; // `Universe` is the default environment.

            std::optional<std::tuple<typename data::Wrap<Types>::type...>> arg_tuple = this->process_args<
                std::size_t, Types...>(
                std::size_t {},
                this->universe,
                *console_parent_of_lisp_function,
                environment,
                parameter_vector,
                parameter_i);

            if (arg_tuple.has_value())
            {
                if (std::optional result { std::apply(this->callback, *arg_tuple) }; result.has_value()) [[likely]]
                {
                    return result.value();
                }

                throw lisp::LispException { lisp::Error { lisp::ErrorType { lisp::ErrorType::Value::RUNTIME_ERROR } } };
            }

            if (!error_log.empty())
            {
                throw lisp::LispException { lisp::Error { error_log.at(0) } };
            }

            throw lisp::LispException { lisp::Error { lisp::ErrorType { lisp::ErrorType::Value::RUNTIME_ERROR } } };
        }

    private:
        template<typename>
        static std::optional<std::tuple<>> process_args(
            std::size_t,
            Universe&,
            Console&,
            Entity*&,
            const std::vector<std::string>& parameter_vector,
            std::size_t& parameter_i)
        {
            // This case ends the recursion.
            // No more arguments to bind.

            if (parameter_i == parameter_vector.size())
            {
                // All parameters were bound. Binding successful.
                return std::tuple<>();
            }

            // Not all parameters were bound. Binding failed.
            throw lisp::LispException { lisp::Error { lisp::ErrorType { lisp::ErrorType::Value::BINDING_FAILED } } };
        }

        template<typename, typename T1, typename... RestTypes>
        std::optional<std::tuple<typename data::WrapAllButStrings<T1>::type, typename data::WrapAllButStrings<
            RestTypes>::type...>> process_args(
            const std::size_t tag,
            Universe& universe,
            Console& context,
            Entity*& environment,
            const std::vector<std::string>& parameter_vector,
            std::size_t& parameter_i)
        {
            std::optional<typename data::WrapAllButStrings<T1>::type> value =
                    lisp::convert_string_to_value_and_advance_index<T1>(
                        universe, context, environment, parameter_vector, parameter_i);

            if (!value.has_value())
            {
                // Binding failed.
                return std::nullopt;
            }

            // OK, binding successful for this argument.
            // Proceed to the next argument.

            std::optional<std::tuple<typename data::WrapAllButStrings<RestTypes>::type...>> arg_tuple = this->
                    process_args<
                        std::size_t, RestTypes...>(
                        tag, universe, context, environment, parameter_vector, parameter_i);

            if (arg_tuple.has_value())
            {
                return std::tuple_cat(std::make_tuple(*value), *arg_tuple); // success.
            }

            // Binding failed.
            return std::nullopt;
        }

        template<typename T1, std::size_t DataSize>
        friend class memory::MemoryAllocator;

        // The callback may receive different kinds of arguments.
        std::optional<data::AnyValue> (* const callback)(Types...);
    };
}

#endif
