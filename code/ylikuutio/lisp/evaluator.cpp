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

#include "evaluator.hpp"
#include "expr.hpp"
#include "identifier_expr.hpp"
#include "literal_expr.hpp"
#include "syntax_tree_list.hpp"
#include "function_call_expr.hpp"
#include "set_special_form_expr.hpp"
#include "lisp_exception.hpp"
#include "code/ylikuutio/core/application.hpp"
#include "code/ylikuutio/data/any_value.hpp"
#include "code/ylikuutio/ontology/universe.hpp"
#include "code/ylikuutio/ontology/variable.hpp"
#include "code/ylikuutio/ontology/lisp_context.hpp"
#include "code/ylikuutio/ontology/console_lisp_function.hpp"
#include "code/ylikuutio/ontology/console_lisp_special_form.hpp"

// Include standard headers
#include <algorithm> // std::transform
#include <iostream>  // std::cerr
#include <iterator>  // std::back_inserter
#include <memory>    // std::unique_ptr
#include <string>    // std::string
#include <vector>    // std::vector


namespace yli::lisp
{
    Evaluator::Evaluator(ontology::LispContext& context, const SyntaxTreeList& syntax_tree_list, ErrorLog& error_log)
        : context { context },
          syntax_tree_list { syntax_tree_list },
          error_log { error_log },
          is_success { this->evaluate() }
    { }

    bool Evaluator::evaluate()
    {
        try
        {
            for (const std::unique_ptr<Expr>& expr : this->syntax_tree_list.data())
            {
                data::AnyValue value { expr->accept_and_return_value(*this, this->context) };
                this->values.emplace_back(value);
            }

            return true;
        }
        catch (LispException lisp_exception)
        {
            this->context.print_text(lisp_exception.get_error().get_message());
            return false;
        }
    }

    const std::vector<data::AnyValue>& Evaluator::get_values() const
    {
        return this->values;
    }

    const ErrorLog& Evaluator::get_error_log() const
    {
        return this->error_log;
    }

    bool Evaluator::get_is_success() const
    {
        return this->is_success;
    }

    void Evaluator::visit_identifier_expr_and_return_void(const IdentifierExpr& identifier_expr,
                                                          ontology::LispContext& lisp_context) const
    { }

    void Evaluator::visit_literal_expr_and_return_void(const LiteralExpr& literal_expr,
                                                       ontology::LispContext& lisp_context) const
    { }

    void Evaluator::visit_function_call_expr_and_return_void(const FunctionCallExpr& function_call_expr,
                                                             ontology::LispContext& lisp_context) const
    { }

    void Evaluator::visit_set_special_form_expr_and_return_void(const SetSpecialFormExpr& set_special_form_expr,
                                                                ontology::LispContext& lisp_context) const
    { }

    void Evaluator::visit_defun_expr_and_return_void(const DefunExpr& defun_expr,
                                                     ontology::LispContext& lisp_context) const
    { }

    void Evaluator::visit_lambda_expr_and_return_void(const LambdaExpr& lambda_expr,
                                                      ontology::LispContext& lisp_context) const
    { }

    void Evaluator::visit_quote_expr_and_return_void(const QuoteExpr& quote_expr,
                                                     ontology::LispContext& lisp_context) const
    { }

    void Evaluator::visit_quasiquote_expr_and_return_void(const QuasiquoteExpr& quote_expr,
                                                          ontology::LispContext& lisp_context) const
    { }

    // Visit functions that return a value.
    data::AnyValue Evaluator::visit_identifier_expr_and_return_value(const IdentifierExpr& identifier_expr,
                                                                     ontology::LispContext& lisp_context) const
    {
        const ontology::Universe& universe = lisp_context.get_application().get_universe();

        const auto lexeme = std::string { identifier_expr.get_token().get_lexeme() };

        ontology::Entity* const entity = universe.get_entity(lexeme);

        if (entity == nullptr) [[unlikely]]
        {
            return data::AnyValue {};
        }

        const auto* const variable = dynamic_cast<ontology::Variable*>(entity);

        if (variable == nullptr) [[unlikely]]
        {
            return data::AnyValue { *entity };
        }

        std::optional optional_value = variable->get();

        if (!optional_value.has_value()) [[unlikely]]
        {
            std::cerr << "ERROR: `Evaluator::visit_identifier_expr_and_return_value`: `std::optional` has no value!\n";
            return data::AnyValue {};
        }

        return optional_value.value();
    }

    data::AnyValue Evaluator::visit_literal_expr_and_return_value(const LiteralExpr& literal_expr,
                                                                  ontology::LispContext&) const
    {
        return data::AnyValue(std::string(literal_expr.get_token().get_lexeme()));
    }

    data::AnyValue Evaluator::visit_function_call_expr_and_return_value(
        const FunctionCallExpr& function_call_expr,
        ontology::LispContext& lisp_context) const
    {
        const ontology::Universe& universe = lisp_context.get_application().get_universe();

        ontology::Entity* const console_lisp_function_entity =
                universe.get_entity(std::string {
                    function_call_expr.get_token().get_lexeme()
                });

        if (console_lisp_function_entity != nullptr && console_lisp_function_entity->get_parent() == &lisp_context)
        {
            const auto* const console_lisp_function =
                    dynamic_cast<ontology::ConsoleLispFunction*>(console_lisp_function_entity);

            if (console_lisp_function != nullptr)
            {
                std::vector<data::AnyValue> parameter_vector {};
                const std::vector<std::unique_ptr<Expr>>& children = function_call_expr.get_children();
                std::ranges::transform(children,
                                       std::back_inserter(parameter_vector),
                                       [this, &lisp_context](const std::unique_ptr<Expr>& child_expr)
                                       {
                                           return child_expr->accept_and_return_value(*this, lisp_context);
                                       });
                // TODO: remove this conversion into strings by enabling `ConsoleLispFunctionOverload` to
                // take its arguments as `std::vector<yli::data::AnyValue>`!
                std::vector<std::string> string_parameter_vector {};
                std::ranges::transform(parameter_vector,
                                       std::back_inserter(string_parameter_vector),
                                       [](const data::AnyValue& child_value)
                                       {
                                           return child_value.get_string();
                                       });
                return data::AnyValue { console_lisp_function->execute(string_parameter_vector, this->error_log) };
            }
        }

        return {};
    }

    data::AnyValue Evaluator::visit_set_special_form_expr_and_return_value(
        const SetSpecialFormExpr& set_special_form_expr,
        ontology::LispContext& lisp_context) const
    {
        const ontology::Universe& universe = lisp_context.get_application().get_universe();

        ontology::Entity* const console_lisp_special_form_entity =
                universe.get_entity(std::string {
                    set_special_form_expr.get_token().get_lexeme()
                });

        if (console_lisp_special_form_entity != nullptr &&
            console_lisp_special_form_entity->get_parent() == &lisp_context)
        {
            const auto* const console_lisp_special_form =
                    dynamic_cast<ontology::ConsoleLispSpecialForm*>(console_lisp_special_form_entity);

            if (console_lisp_special_form != nullptr)
            {
                const std::vector<std::unique_ptr<Expr>>& children = set_special_form_expr.get_children();

                if (children.size() < 2)
                {
                    return {};
                }
                if (children.size() > 2)
                {
                    return {};
                }
                const Expr* const target_expr = children.at(0).get();
                if (target_expr == nullptr)
                {
                    return {};
                }
                const Expr* const value_expr = children.at(1).get();
                if (value_expr == nullptr)
                {
                    return {};
                }

                std::vector parameter_vector {
                    data::AnyValue { std::string { target_expr->get_token().get_lexeme() } },
                    data::AnyValue { value_expr->accept_and_return_value(*this, lisp_context) }
                };

                // TODO: remove this conversion into strings by enabling `ConsoleLispSpecialFormOverload` to
                // take its arguments as `std::vector<yli::data::AnyValue>`!
                std::vector<std::string> string_parameter_vector {};
                std::ranges::transform(parameter_vector,
                                       std::back_inserter(string_parameter_vector),
                                       [](const data::AnyValue& child_value)
                                       {
                                           return child_value.get_string();
                                       });
                return data::AnyValue { console_lisp_special_form->execute(string_parameter_vector, this->error_log) };
            }
        }

        return {};
    }

    data::AnyValue Evaluator::visit_defun_expr_and_return_value(const DefunExpr& defun_expr,
                                                                ontology::LispContext& lisp_context) const
    {
        // TODO!
        return {};
    }

    data::AnyValue Evaluator::visit_lambda_expr_and_return_value(const LambdaExpr& lambda_expr,
                                                                 ontology::LispContext& lisp_context) const
    {
        // TODO!
        return {};
    }

    data::AnyValue Evaluator::visit_quote_expr_and_return_value(const QuoteExpr& quote_expr,
                                                                ontology::LispContext& lisp_context) const
    {
        // TODO!
        return {};
    }

    data::AnyValue Evaluator::visit_quasiquote_expr_and_return_value(const QuasiquoteExpr& quote_expr,
                                                                     ontology::LispContext& lisp_context) const
    {
        // TODO!
        return {};
    }
}
