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

#include "parser.hpp"
#include "token_list.hpp"
#include "token.hpp"
#include "expr.hpp"
#include "identifier_expr.hpp"
#include "string_expr.hpp"
#include "unsigned_integer_expr.hpp"
#include "signed_integer_expr.hpp"
#include "floating_point_expr.hpp"
#include "callable_expr.hpp"
#include "text_position.hpp"
#include "error.hpp"
#include "error_type.hpp"
#include "code/ylikuutio/ontology/lisp_context.hpp"

// Include standard headers
#include <cstddef> // std::size_t
#include <memory>  // std::make_unique, std::unique_ptr
#include <stack>   // std::stack
#include <utility> // std::move

namespace yli::lisp
{
    class ErrorLog;

    Parser::Parser(ontology::LispContext& context, const TokenList& token_list)
        : context { context },
          token_list { token_list },
          is_success { this->parse() }
    { }

    const SyntaxTreeList& Parser::get_syntax_tree_list() const
    {
        return this->syntax_tree_list;
    }

    const ErrorLog& Parser::get_error_log() const
    {
        return this->error_log;
    }

    bool Parser::get_is_success() const
    {
        return this->is_success;
    }

    bool Parser::parse()
    {
        std::stack<Token> paren_token_stack;

        Expr* current_parent { nullptr };
        std::stack<Expr*> parent_stack;

        for (std::size_t token_i = 0; token_i < this->token_list.data().size(); token_i++)
        {
            if (const Token& token = this->token_list.at(token_i);
                token.get_type() == TokenType::LEFT_PARENTHESIS)
            {
                // This token is the beginning of a parenthesis expression.
                paren_token_stack.push(token);
                parent_stack.push(current_parent);
                current_parent = nullptr;
            }
            else if (token.get_type() == TokenType::LEFT_SQUARE_BRACKET)
            {
                // This token is the beginning of a square bracket expression.
                paren_token_stack.push(token);
                parent_stack.push(current_parent);
                current_parent = nullptr;
            }
            else if (token.get_type() == TokenType::LEFT_CURLY_BRACE)
            {
                // This token is the beginning of a curly brace expression.
                paren_token_stack.push(token);
                parent_stack.push(current_parent);
                current_parent = nullptr;
            }
            else if (token.get_type() == TokenType::RIGHT_PARENTHESIS &&
                     !paren_token_stack.empty() &&
                     paren_token_stack.top().get_type() == TokenType::LEFT_PARENTHESIS &&
                     current_parent == nullptr)
            {
                // This token is the end of an empty parenthesized expression.
                // `()` is not supported. Use `null` instead.
                paren_token_stack.pop();

                // Restore the parent from stack (if any).
                current_parent = parent_stack.top();
                parent_stack.pop();

                // Error: empty parenthesis block.
                const TextPosition text_position = token.get_text_position();
                this->add_error(ErrorType { ErrorType::Value::EMPTY_PARENTHESIS_BLOCK }, text_position);
            }
            else if (token.get_type() == TokenType::RIGHT_PARENTHESIS &&
                     !paren_token_stack.empty() &&
                     paren_token_stack.top().get_type() == TokenType::LEFT_PARENTHESIS)
            {
                // This token is the end of a parenthesized expression.
                // The current expression is complete.
                paren_token_stack.pop();

                // Restore the parent from stack (if any).
                current_parent = parent_stack.top();
                parent_stack.pop();
            }
            else if (token.get_type() == TokenType::RIGHT_SQUARE_BRACKET &&
                     !paren_token_stack.empty() &&
                     paren_token_stack.top().get_type() == TokenType::LEFT_SQUARE_BRACKET)
            {
                // This token is the end of a horizontal concatenation.
                // The current expression is complete.
                paren_token_stack.pop();

                // Restore the parent from stack (if any).
                current_parent = parent_stack.top();
                parent_stack.pop();
            }
            else if (token.get_type() == TokenType::RIGHT_CURLY_BRACE &&
                     !paren_token_stack.empty() &&
                     paren_token_stack.top().get_type() == TokenType::LEFT_CURLY_BRACE)
            {
                // This token is the end of a vertical concatenation.
                // The current expression is complete.
                paren_token_stack.pop();

                // Restore the parent from stack (if any).
                current_parent = parent_stack.top();
                parent_stack.pop();
            }
            else if (token.get_type() == TokenType::RIGHT_PARENTHESIS &&
                     !paren_token_stack.empty() &&
                     paren_token_stack.top().get_type() == TokenType::LEFT_SQUARE_BRACKET)
            {
                // Error: left square bracket and right parenthesis do not match!
                const TextPosition text_position = token.get_text_position();
                this->add_error(ErrorType { ErrorType::Value::LEFT_SQUARE_BRACKET_WITH_RIGHT_PARENTHESIS },
                                text_position);
            }
            else if (token.get_type() == TokenType::RIGHT_PARENTHESIS &&
                     !paren_token_stack.empty() &&
                     paren_token_stack.top().get_type() == TokenType::LEFT_CURLY_BRACE)
            {
                // Error: left square bracket and right parenthesis do not match!
                const TextPosition text_position = token.get_text_position();
                this->add_error(ErrorType { ErrorType::Value::LEFT_CURLY_BRACE_WITH_RIGHT_PARENTHESIS }, text_position);
            }
            else if (token.get_type() == TokenType::RIGHT_SQUARE_BRACKET &&
                     !paren_token_stack.empty() &&
                     paren_token_stack.top().get_type() == TokenType::LEFT_PARENTHESIS)
            {
                // Error: left parenthesis and right square bracket do not match!
                const TextPosition text_position = token.get_text_position();
                this->add_error(ErrorType { ErrorType::Value::LEFT_PARENTHESIS_WITH_RIGHT_SQUARE_BRACKET },
                                text_position);
            }
            else if (token.get_type() == TokenType::RIGHT_SQUARE_BRACKET &&
                     !paren_token_stack.empty() &&
                     paren_token_stack.top().get_type() == TokenType::LEFT_CURLY_BRACE)
            {
                // Error: left parenthesis and right square bracket do not match!
                const TextPosition text_position = token.get_text_position();
                this->add_error(ErrorType { ErrorType::Value::LEFT_CURLY_BRACE_WITH_RIGHT_SQUARE_BRACKET },
                                text_position);
            }
            else if (token.get_type() == TokenType::RIGHT_CURLY_BRACE &&
                     !paren_token_stack.empty() &&
                     paren_token_stack.top().get_type() == TokenType::LEFT_PARENTHESIS)
            {
                // Error: left parenthesis and right curly brace do not match!
                const TextPosition text_position = token.get_text_position();
                this->add_error(ErrorType { ErrorType::Value::LEFT_PARENTHESIS_WITH_RIGHT_CURLY_BRACE }, text_position);
            }
            else if (token.get_type() == TokenType::RIGHT_CURLY_BRACE &&
                     !paren_token_stack.empty() &&
                     paren_token_stack.top().get_type() == TokenType::LEFT_SQUARE_BRACKET)
            {
                // Error: left square bracket and right curly brace do not match!
                const TextPosition text_position = token.get_text_position();
                this->add_error(ErrorType { ErrorType::Value::LEFT_SQUARE_BRACKET_WITH_RIGHT_CURLY_BRACE },
                                text_position);
            }
            else if (token.get_type() == TokenType::RIGHT_PARENTHESIS)
            {
                // Error: no matching left parenthesis!
                const TextPosition text_position = token.get_text_position();
                this->add_error(ErrorType { ErrorType::Value::MATCHING_LEFT_PARENTHESIS_MISSING }, text_position);
            }
            else if (token.get_type() == TokenType::RIGHT_SQUARE_BRACKET)
            {
                // Error: no matching left square bracket!
                const TextPosition text_position = token.get_text_position();
                this->add_error(ErrorType { ErrorType::Value::MATCHING_LEFT_SQUARE_BRACKET_MISSING }, text_position);
            }
            else if (token.get_type() == TokenType::RIGHT_CURLY_BRACE)
            {
                // Error: no matching left curly brace!
                const TextPosition text_position = token.get_text_position();
                this->add_error(ErrorType { ErrorType::Value::MATCHING_LEFT_CURLY_BRACE_MISSING }, text_position);
            }
            else if (token.get_type() == TokenType::IDENTIFIER &&
                     current_parent == nullptr &&
                     context.has_callable_expr(token) &&
                     paren_token_stack.size() > 1)
            {
                // This is a callable call (not top level).
                current_parent = this->bind_to_parent_or_become_root(
                    parent_stack.top(),
                    context.get_callable_expr(token));
            }
            else if (token.get_type() == TokenType::IDENTIFIER &&
                     current_parent == nullptr &&
                     context.has_callable_expr(token) &&
                     paren_token_stack.size() == 1)
            {
                // This is a top-level callable call.
                current_parent = this->bind_to_parent_or_become_root(
                    current_parent,
                    context.get_callable_expr(token));
            }
            else if (token.get_type() == TokenType::IDENTIFIER &&
                     current_parent == nullptr &&
                     !paren_token_stack.empty())
            {
                // Syntax error: an identifier does not match know callable types.
                const TextPosition text_position = token.get_text_position();
                this->add_error(ErrorType { ErrorType::Value::CALLABLE_EXPECTED }, text_position);
            }
            else if (token.get_type() == TokenType::IDENTIFIER)
            {
                // This is a top-level identifier evaluation, or an identifier given as argument.
                this->bind_to_parent_or_become_root(current_parent, std::make_unique<IdentifierExpr>(token));
            }
            else if (!paren_token_stack.empty() && current_parent == nullptr)
            {
                // Syntax error: an identifier is expected after opening parenthesis.
                const TextPosition text_position = token.get_text_position();
                this->add_error(ErrorType { ErrorType::Value::CALLABLE_EXPECTED }, text_position);
            }
            else if (token.get_type() == TokenType::QUOTE)
            {
                // TODO: implement quoting!
            }
            else if (token.get_type() == TokenType::DOT)
            {
                // TODO: implement member access!
            }
            else if (token.get_type() == TokenType::STRING)
            {
                // String argument.
                this->bind_to_parent_or_become_root(current_parent, std::make_unique<StringExpr>(token));
            }
            else if (token.get_type() == TokenType::UNSIGNED_INTEGER)
            {
                // Unsigned integer argument.
                this->bind_to_parent_or_become_root(current_parent, std::make_unique<UnsignedIntegerExpr>(token));
            }
            else if (token.get_type() == TokenType::SIGNED_INTEGER)
            {
                // Signed integer argument.
                this->bind_to_parent_or_become_root(current_parent, std::make_unique<SignedIntegerExpr>(token));
            }
            else if (token.get_type() == TokenType::FLOATING_POINT)
            {
                // Floating point number argument.
                this->bind_to_parent_or_become_root(current_parent, std::make_unique<FloatingPointExpr>(token));
            }
        }

        while (!paren_token_stack.empty())
        {
            Token token = paren_token_stack.top();
            paren_token_stack.pop();
            const TextPosition text_position = token.get_text_position();
            this->add_error(ErrorType { ErrorType::Value::MATCHING_RIGHT_PARENTHESIS_MISSING }, text_position);
        }

        return this->error_log.empty();
    }

    Expr* Parser::bind_to_parent_or_become_root(Expr* current_parent, std::unique_ptr<Expr> expr)
    {
        // Bind `expr` to current parent expression (`current_parent`),
        // unless `current_parent` is `nullptr`, in which case start a new
        // syntax tree. In either case return a pointer to the newly bound
        // expression.

        if (current_parent != nullptr) [[likely]]
        {
            // There is a parent `Expr`, so bind to it.
            current_parent->emplace_back(std::move(expr));
            return &current_parent->last();
        }

        // There is no parent `Expr`, so start
        // a new syntax tree by becoming its root `Expr`.
        this->syntax_tree_list.emplace_back(std::move(expr));
        return &syntax_tree_list.last();
    }

    void Parser::add_error(const ErrorType error_type, const TextPosition& text_position)
    {
        this->error_log.add_error(Error { text_position, error_type });
    }
}
