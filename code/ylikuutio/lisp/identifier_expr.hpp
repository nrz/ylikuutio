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

#ifndef YLIKUUTIO_LISP_IDENTIFIER_EXPR_HPP_INCLUDED
#define YLIKUUTIO_LISP_IDENTIFIER_EXPR_HPP_INCLUDED

#include "expr.hpp"
#include "code/ylikuutio/data/any_value.hpp"

namespace yli::ontology
{
    class LispContext;
}

namespace yli::lisp
{
    class Token;
    class ExprVisitor;

    class IdentifierExpr final : public Expr
    {
    public:
        // Terminal expression.
        explicit IdentifierExpr(const Token& token);

        void accept_and_return_void(const ExprVisitor& visitor, ontology::LispContext& lisp_context) const override;

        data::AnyValue accept_and_return_value(const ExprVisitor& visitor, ontology::LispContext& lisp_context) const override;
    };
}

#endif
