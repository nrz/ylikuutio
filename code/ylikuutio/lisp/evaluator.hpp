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

#ifndef YLIKUUTIO_LISP_EVALUATOR_HPP_INCLUDED
#define YLIKUUTIO_LISP_EVALUATOR_HPP_INCLUDED

#include "expr_visitor.hpp"
#include "error_log.hpp"
#include "code/ylikuutio/data/any_value.hpp"

// Include standard headers
#include <vector> // std::vector

namespace yli::ontology
{
    class LispContext;
}

namespace yli::lisp
{
    class SyntaxTreeList;
    class IdentifierExpr;
    class LiteralExpr;
    class FunctionCallExpr;
    class SetSpecialFormExpr;
    class DefunExpr;
    class LambdaExpr;
    class QuoteExpr;
    class QuasiquoteExpr;

    class Evaluator : public ExprVisitor
    {
    public:
        explicit Evaluator(ontology::LispContext& context, const SyntaxTreeList& syntax_tree_list, ErrorLog& error_log);

        [[nodiscard]] const std::vector<data::AnyValue>& get_values() const;

        [[nodiscard]] const ErrorLog& get_error_log() const;

        [[nodiscard]] bool get_is_success() const;

    private:
        bool evaluate();

        void visit_identifier_expr_and_return_void(const IdentifierExpr& identifier_expr,
                                                   ontology::LispContext& lisp_context) const override;

        void visit_literal_expr_and_return_void(const LiteralExpr& literal_expr,
                                                ontology::LispContext& lisp_context) const override;

        void visit_function_call_expr_and_return_void(const FunctionCallExpr& function_call_expr,
                                                      ontology::LispContext& lisp_context) const override;

        void visit_set_special_form_expr_and_return_void(const SetSpecialFormExpr& set_special_form_expr,
                                                         ontology::LispContext& lisp_context) const override;

        void visit_defun_expr_and_return_void(const DefunExpr& defun_expr,
                                              ontology::LispContext& lisp_context) const override;

        void visit_lambda_expr_and_return_void(const LambdaExpr& lambda_expr,
                                               ontology::LispContext& lisp_context) const override;

        void visit_quote_expr_and_return_void(const QuoteExpr& quote_expr,
                                              ontology::LispContext& lisp_context) const override;

        void visit_quasiquote_expr_and_return_void(const QuasiquoteExpr& quote_expr,
                                                   ontology::LispContext& lisp_context) const override;

        // Visit functions that return a value.
        data::AnyValue visit_identifier_expr_and_return_value(const IdentifierExpr& identifier_expr,
                                                              ontology::LispContext& lisp_context) const override;

        data::AnyValue visit_literal_expr_and_return_value(const LiteralExpr& literal_expr,
                                                           ontology::LispContext& lisp_context) const override;

        data::AnyValue
        visit_function_call_expr_and_return_value(const FunctionCallExpr& function_call_expr,
                                                  ontology::LispContext& lisp_context) const override;

        data::AnyValue visit_set_special_form_expr_and_return_value(const SetSpecialFormExpr& set_special_form_expr,
                                                                    ontology::LispContext& lisp_context) const override;

        data::AnyValue visit_defun_expr_and_return_value(const DefunExpr& defun_expr,
                                                         ontology::LispContext& lisp_context) const override;

        data::AnyValue visit_lambda_expr_and_return_value(const LambdaExpr& lambda_expr,
                                                          ontology::LispContext& lisp_context) const override;

        data::AnyValue visit_quote_expr_and_return_value(const QuoteExpr& quote_expr,
                                                         ontology::LispContext& lisp_context) const override;

        data::AnyValue visit_quasiquote_expr_and_return_value(const QuasiquoteExpr& quote_expr,
                                                              ontology::LispContext& lisp_context) const override;

        ontology::LispContext& context;
        const SyntaxTreeList& syntax_tree_list;
        std::vector<data::AnyValue> values {};
        ErrorLog& error_log;

        const bool is_success;
    };
}

#endif
