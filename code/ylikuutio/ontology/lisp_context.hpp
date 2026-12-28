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

#ifndef YLIKUUTIO_ONTOLOGY_LISP_CONTEXT_HPP_INCLUDED
#define YLIKUUTIO_ONTOLOGY_LISP_CONTEXT_HPP_INCLUDED

#include "entity.hpp"

// Include standard headers
#include <memory>      // std::unique_ptr
#include <string_view> // std::string_view

namespace yli::core
{
    class Application;
}

namespace yli::lisp
{
    class Token;
    class CallableExpr;
}

namespace yli::memory
{
    struct AllocationData;
}

namespace yli::ontology
{
    class Universe;
    class Scene;
    class LispFunction;
    struct LispContextStruct;

    class LispContext : public Entity
    {
    public:
        LispContext(
            memory::AllocationData&& allocation_data,
            core::Application& application,
            Universe& universe,
            const LispContextStruct& lisp_context_struct);

        LispContext(const LispContext&) = delete;            // Delete copy constructor.
        LispContext& operator=(const LispContext&) = delete; // Delete copy assignment.

        ~LispContext() override = default;

        virtual bool has_callable_expr(const lisp::Token& token) const = 0;

        virtual std::unique_ptr<lisp::CallableExpr> get_callable_expr(const lisp::Token& token) = 0;

        virtual void print_text(std::string_view text) = 0;
    };
}

#endif
