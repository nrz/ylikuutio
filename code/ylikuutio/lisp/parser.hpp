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

#ifndef YLIKUUTIO_LISP_PARSER_HPP_INCLUDED
#define YLIKUUTIO_LISP_PARSER_HPP_INCLUDED

#include "token_list.hpp"
#include "token.hpp"
#include "syntax_tree_list.hpp"
#include "error_log.hpp"
#include "error_type.hpp"

// Include standard headers
#include <memory> // std::unique_ptr

namespace yli::ontology
{
    class LispContext;
}

namespace yli::lisp
{
    class Expr;
    class TextPosition;

    class Parser
    {
        // The parser works by keeping a stack of lists of tokens.
        // When an expression is completed, then the topmost list of tokens is taken from the stack.
        //
        // Example:
        // (foo (bar baz qux) quux)
        // 1. initialize the stack of lists of tokens.
        // 2. initialize the list of tokens on top of the stack.
        // 3. Upon foo, push foo to the list of tokens.
        // 4. Upon ( , initialize a new list of tokens and push it to the top of the stack.
        // 5. Upon bar,  push bar to the list of tokens.
        // 6. Upon bar,  push bar to the list of tokens.
        // 7. Upon ) ,
        //
        // foo
        // + bar
        // | + baz
        // | + qux
        // + quux

    public:
        explicit Parser(ontology::LispContext& context, const TokenList& token_list);

        [[nodiscard]] const SyntaxTreeList& get_syntax_tree_list() const;

        [[nodiscard]] const ErrorLog& get_error_log() const;

        [[nodiscard]] bool get_is_success() const;

    private:
        bool parse();

        // If there is a parent `Expr` bind to it, otherwise start a new syntax tree by becoming its root `Expr`.
        Expr* bind_to_parent_or_become_root(Expr* current_parent, std::unique_ptr<Expr> expr);

        void add_error(ErrorType error_type, const TextPosition& text_position);

        ontology::LispContext& context;
        const TokenList& token_list;
        SyntaxTreeList syntax_tree_list;
        ErrorLog error_log;

        const bool is_success;
    };
}

#endif
