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

#include "gtest/gtest.h"
#include "code/mock/mock_application.hpp"
#include "code/ylikuutio/lisp/special_form_type.hpp"
#include "code/ylikuutio/ontology/universe.hpp"
#include "code/ylikuutio/ontology/variable.hpp"
#include "code/ylikuutio/ontology/console.hpp"
#include "code/ylikuutio/ontology/request.hpp"
#include "code/ylikuutio/ontology/variable_struct.hpp"
#include "code/ylikuutio/ontology/console_struct.hpp"
#include "code/ylikuutio/ontology/movable_variable_activation.hpp"
#include "code/ylikuutio/snippets/arithmetic_callback_snippets.hpp"
#include "code/ylikuutio/snippets/special_form_callback_snippets.hpp"

// Include standard headers
#include <cstdint>  // uintptr_t
#include <optional> // std::holds_alternative

using yli::console::ConsoleLogicModule;
using yli::console::TextInput;
using yli::data::AnyValue;
using yli::ontology::Universe;
using yli::ontology::Variable;
using yli::ontology::Console;
using yli::ontology::ConsoleLispFunction;
using yli::ontology::Request;
using yli::ontology::ConsoleLispFunctionStruct;
using yli::ontology::VariableStruct;
using yli::ontology::ConsoleStruct;
using mock::MockApplication;

TEST(evaluating_variables_must_work_appropriately, evaluate_float_variable)
{
    MockApplication application;
    auto& entity_factory = application.get_entity_factory();
    Universe& universe = application.get_universe();

    {
        VariableStruct x_variable_struct { universe, &universe };
        x_variable_struct.local_name = "x";
        Variable* const x = entity_factory.create_variable(x_variable_struct, AnyValue { 1.0f });
        ASSERT_TRUE(std::holds_alternative<float>(x->variable_value.data));
        ASSERT_EQ(std::get<float>(x->variable_value.data), 1.0f);
    }

    ConsoleStruct console_struct(0, 39, 15, 0); // Some dummy dimensions.
    Console* const console = entity_factory.create_console(
        console_struct);
    console->activate();
    console->console_logic_module.activate();
    TextInput* const text_input = console->console_logic_module.edit_input();
    ASSERT_NE(text_input, nullptr);
    text_input->add_characters("x");
    std::optional result {
        ConsoleLogicModule::enter_key(nullptr, nullptr,
                                      *console->get_universe().get_generic_parent_module<Console>(),
                                      *console)
    };
    ASSERT_TRUE(result.has_value());
    ASSERT_FALSE(std::holds_alternative<std::monostate>(result->data));
    ASSERT_TRUE(std::holds_alternative<float>(result->data));
    ASSERT_EQ(std::get<float>(result->data), 1.0f);
}

TEST(adding_variables_must_work_appropriately, add_2_floats)
{
    MockApplication application;
    auto& entity_factory = application.get_entity_factory();
    Universe& universe = application.get_universe();

    {
        VariableStruct x_variable_struct { universe, &universe };
        x_variable_struct.local_name = "x";
        Variable* const x = entity_factory.create_variable(x_variable_struct, AnyValue { 3.0f });
        ASSERT_TRUE(std::holds_alternative<float>(x->variable_value.data));
        ASSERT_EQ(std::get<float>(x->variable_value.data), 3.0f);
    }

    {
        VariableStruct y_variable_struct { universe, &universe };
        y_variable_struct.local_name = "y";
        Variable* const y = entity_factory.create_variable(y_variable_struct, AnyValue { 4.0f });
        ASSERT_TRUE(std::holds_alternative<float>(y->variable_value.data));
        ASSERT_EQ(std::get<float>(y->variable_value.data), 4.0f);
    }

    ConsoleStruct console_struct(0, 39, 15, 0); // Some dummy dimensions.
    Console* const console = entity_factory.create_console(
        console_struct);

    entity_factory.create_console_lisp_function_overload("+",
                                                         Request(console),
                                                         &yli::snippets::add_2_floats);
    console->activate();
    console->console_logic_module.activate();
    TextInput* const text_input = console->console_logic_module.edit_input();
    ASSERT_NE(text_input, nullptr);
    text_input->add_characters("(+ x y)");
    ASSERT_EQ(text_input->data(), "(+ x y)");
    std::optional result {
        ConsoleLogicModule::enter_key(nullptr, nullptr,
                                      *console->get_universe().get_generic_parent_module<Console>(),
                                      *console)
    };
    ASSERT_TRUE(result.has_value());
    ASSERT_FALSE(std::holds_alternative<std::monostate>(result->data));
    ASSERT_TRUE(std::holds_alternative<float>(result->data));
    ASSERT_EQ(std::get<float>(result->data), 7.0f);
}

TEST(adding_literals_must_work_appropriately, add_2_floats)
{
    MockApplication application;
    auto& entity_factory = application.get_entity_factory();
    Universe& universe = application.get_universe();

    {
        VariableStruct x_variable_struct { universe, &universe };
        x_variable_struct.local_name = "x";
        Variable* const x = entity_factory.create_variable(x_variable_struct, AnyValue { 1.0f });
        ASSERT_TRUE(std::holds_alternative<float>(x->variable_value.data));
        ASSERT_EQ(std::get<float>(x->variable_value.data), 1.0f);
    }

    ConsoleStruct console_struct(0, 39, 15, 0); // Some dummy dimensions.
    Console* const console = entity_factory.create_console(
        console_struct);
    entity_factory.create_console_lisp_function_overload("+",
                                                         Request(console),
                                                         &yli::snippets::add_2_floats);
    console->activate();
    console->console_logic_module.activate();
    TextInput* const text_input = console->console_logic_module.edit_input();
    ASSERT_NE(text_input, nullptr);
    text_input->add_characters("(+ 1.0 2.0)");
    std::optional result {
        ConsoleLogicModule::enter_key(nullptr, nullptr,
                                      *console->get_universe().get_generic_parent_module<Console>(),
                                      *console)
    };
    ASSERT_TRUE(result.has_value());
    ASSERT_FALSE(std::holds_alternative<std::monostate>(result->data));
    ASSERT_TRUE(std::holds_alternative<float>(result->data));
    ASSERT_EQ(std::get<float>(result->data), 3.0f);
}

TEST(computing_earth_volume_must_work_appropriately, compute_earth_volume_using_floating_point_literals)
{
    MockApplication application;
    auto& entity_factory = application.get_entity_factory();
    Universe& universe = application.get_universe();

    ConsoleStruct console_struct(0, 39, 15, 0); // Some dummy dimensions.
    Console* const console = entity_factory.create_console(
        console_struct);
    entity_factory.create_console_lisp_function_overload("*",
                                                         Request(console),
                                                         &yli::snippets::multiply_2_floats);
    entity_factory.create_console_lisp_function_overload("/",
                                                         Request(console),
                                                         &yli::snippets::divide_2_floats);
    console->activate();
    console->console_logic_module.activate();
    TextInput* const text_input = console->console_logic_module.edit_input();
    ASSERT_NE(text_input, nullptr);
    text_input->add_characters("(* (/ 4 3) (* 3.14159265 (* 6371 (* 6371 6371))))");
    std::optional result {
        ConsoleLogicModule::enter_key(nullptr, nullptr,
                                      *console->get_universe().get_generic_parent_module<Console>(),
                                      *console)
    };
    ASSERT_TRUE(result.has_value());
    ASSERT_FALSE(std::holds_alternative<std::monostate>(result->data));
    ASSERT_TRUE(std::holds_alternative<float>(result->data));
    ASSERT_GT(std::get<float>(result->data), 1.083e12f);
    ASSERT_LT(std::get<float>(result->data), 1.084e12f);
}

TEST(computing_earth_volume_must_work_appropriately, compute_earth_volume_using_float_variables)
{
    MockApplication application;
    auto& entity_factory = application.get_entity_factory();
    Universe& universe = application.get_universe();

    {
        VariableStruct x_variable_struct { universe, &universe };
        x_variable_struct.local_name = "pi";
        entity_factory.create_variable(x_variable_struct, AnyValue { 3.14159265 });
    }
    {
        VariableStruct x_variable_struct { universe, &universe };
        x_variable_struct.local_name = "r";
        entity_factory.create_variable(x_variable_struct, AnyValue { 6371.0 });
    }

    ConsoleStruct console_struct(0, 39, 15, 0); // Some dummy dimensions.
    Console* const console = entity_factory.create_console(
        console_struct);
    entity_factory.create_console_lisp_function_overload("*",
                                                         Request(console),
                                                         &yli::snippets::multiply_2_floats);
    entity_factory.create_console_lisp_function_overload("/",
                                                         Request(console),
                                                         &yli::snippets::divide_2_floats);
    console->activate();
    console->console_logic_module.activate();
    TextInput* const text_input = console->console_logic_module.edit_input();
    ASSERT_NE(text_input, nullptr);
    text_input->add_characters("(* (/ 4 3) (* pi (* r (* r r))))");
    std::optional result {
        ConsoleLogicModule::enter_key(nullptr, nullptr,
                                      *console->get_universe().get_generic_parent_module<Console>(),
                                      *console)
    };
    ASSERT_TRUE(result.has_value());
    ASSERT_FALSE(std::holds_alternative<std::monostate>(result->data));
    ASSERT_TRUE(std::holds_alternative<float>(result->data));
    ASSERT_GT(std::get<float>(result->data), 1.083e12f);
    ASSERT_LT(std::get<float>(result->data), 1.084e12f);
}

TEST(set_variable_const_std_string_must_work_appropriately, set_variable_const_std_string)
{
    MockApplication application;
    auto& entity_factory = application.get_entity_factory();
    Universe& universe = application.get_universe();

    VariableStruct x_variable_struct { universe, &universe };
    x_variable_struct.local_name = "x";
    Variable* const x = entity_factory.create_variable(x_variable_struct, AnyValue { 1.0f });
    ASSERT_TRUE(std::holds_alternative<float>(x->variable_value.data));
    ASSERT_EQ(std::get<float>(x->variable_value.data), 1.0f);

    ConsoleStruct console_struct(0, 39, 15, 0); // Some dummy dimensions.
    Console* const console = entity_factory.create_console(
        console_struct);
    entity_factory.create_console_lisp_special_form_overload(yli::lisp::SpecialFormType::SET,
                                                             "set!",
                                                             Request(console),
                                                             &yli::snippets::set_variable_const_std_string);
    console->activate();
    console->console_logic_module.activate();
    TextInput* const text_input = console->console_logic_module.edit_input();
    ASSERT_NE(text_input, nullptr);
    text_input->add_characters("(set! x 2.0)");
    std::optional result {
        ConsoleLogicModule::enter_key(nullptr, nullptr,
                                      *console->get_universe().get_generic_parent_module<Console>(),
                                      *console)
    };
    ASSERT_TRUE(result.has_value());
    ASSERT_FALSE(std::holds_alternative<std::monostate>(result->data));
    ASSERT_TRUE(std::holds_alternative<float>(result->data));
    ASSERT_EQ(std::get<float>(result->data), 2.0f);

    ASSERT_TRUE(std::holds_alternative<float>(x->variable_value.data));
    ASSERT_EQ(std::get<float>(x->variable_value.data), 2.0f);

    // `Entity` member functions of `Console`.
    ASSERT_EQ(console->get_number_of_non_variable_children(), 1);
}

TEST(setting_2_variables_must_work_appropriately, set_variable_const_std_string)
{
    MockApplication application;
    auto& entity_factory = application.get_entity_factory();
    Universe& universe = application.get_universe();

    VariableStruct x_variable_struct { universe, &universe };
    x_variable_struct.local_name = "x";
    Variable* const x = entity_factory.create_variable(x_variable_struct, AnyValue { 1.0f });
    ASSERT_TRUE(std::holds_alternative<float>(x->variable_value.data));
    ASSERT_EQ(std::get<float>(x->variable_value.data), 1.0f);

    VariableStruct y_variable_struct { universe, &universe };
    y_variable_struct.local_name = "y";
    Variable* const y = entity_factory.create_variable(y_variable_struct, AnyValue { 1.0f });
    ASSERT_TRUE(std::holds_alternative<float>(y->variable_value.data));
    ASSERT_EQ(std::get<float>(y->variable_value.data), 1.0f);

    ConsoleStruct console_struct(0, 39, 15, 0); // Some dummy dimensions.
    Console* const console = entity_factory.create_console(
        console_struct);
    entity_factory.create_console_lisp_special_form_overload(yli::lisp::SpecialFormType::SET,
                                                             "set!",
                                                             Request(console),
                                                             &yli::snippets::set_variable_const_std_string);
    console->activate();
    console->console_logic_module.activate();
    TextInput* const text_input = console->console_logic_module.edit_input();
    ASSERT_NE(text_input, nullptr);
    text_input->add_characters("(set! x (set! y 2.0))");
    std::optional result {
        ConsoleLogicModule::enter_key(nullptr, nullptr,
                                      *console->get_universe().get_generic_parent_module<Console>(),
                                      *console)
    };
    ASSERT_TRUE(result.has_value());
    ASSERT_FALSE(std::holds_alternative<std::monostate>(result->data));
    ASSERT_TRUE(std::holds_alternative<float>(result->data));
    ASSERT_EQ(std::get<float>(result->data), 2.0f);

    ASSERT_TRUE(std::holds_alternative<float>(x->variable_value.data));
    ASSERT_EQ(std::get<float>(x->variable_value.data), 2.0f);

    ASSERT_TRUE(std::holds_alternative<float>(y->variable_value.data));
    ASSERT_EQ(std::get<float>(y->variable_value.data), 2.0f);

    // `Entity` member functions of `Console`.
    ASSERT_EQ(console->get_number_of_non_variable_children(), 1);
}

TEST(setting_3_variables_must_work_appropriately, set_variable_const_std_string)
{
    MockApplication application;
    auto& entity_factory = application.get_entity_factory();
    Universe& universe = application.get_universe();

    VariableStruct x_variable_struct { universe, &universe };
    x_variable_struct.local_name = "x";
    Variable* const x = entity_factory.create_variable(x_variable_struct, AnyValue { 1.0f });
    ASSERT_TRUE(std::holds_alternative<float>(x->variable_value.data));
    ASSERT_EQ(std::get<float>(x->variable_value.data), 1.0f);

    VariableStruct y_variable_struct { universe, &universe };
    y_variable_struct.local_name = "y";
    Variable* const y = entity_factory.create_variable(y_variable_struct, AnyValue { 1.0f });
    ASSERT_TRUE(std::holds_alternative<float>(y->variable_value.data));
    ASSERT_EQ(std::get<float>(y->variable_value.data), 1.0f);

    VariableStruct z_variable_struct { universe, &universe };
    z_variable_struct.local_name = "z";
    Variable* const z = entity_factory.create_variable(z_variable_struct, AnyValue { 1.0f });
    ASSERT_TRUE(std::holds_alternative<float>(z->variable_value.data));
    ASSERT_EQ(std::get<float>(z->variable_value.data), 1.0f);

    ConsoleStruct console_struct(0, 39, 15, 0); // Some dummy dimensions.
    Console* const console = entity_factory.create_console(
        console_struct);
    entity_factory.create_console_lisp_special_form_overload(yli::lisp::SpecialFormType::SET,
                                                             "set!",
                                                             Request(console),
                                                             &yli::snippets::set_variable_const_std_string);
    console->activate();
    console->console_logic_module.activate();
    TextInput* const text_input = console->console_logic_module.edit_input();
    ASSERT_NE(text_input, nullptr);
    text_input->add_characters("(set! x (set! y (set! z 2.0)))");
    std::optional result {
        ConsoleLogicModule::enter_key(nullptr, nullptr,
                                      *console->get_universe().get_generic_parent_module<Console>(),
                                      *console)
    };
    ASSERT_TRUE(result.has_value());
    ASSERT_FALSE(std::holds_alternative<std::monostate>(result->data));
    ASSERT_TRUE(std::holds_alternative<float>(result->data));
    ASSERT_EQ(std::get<float>(result->data), 2.0f);

    ASSERT_TRUE(std::holds_alternative<float>(x->variable_value.data));
    ASSERT_EQ(std::get<float>(x->variable_value.data), 2.0f);

    ASSERT_TRUE(std::holds_alternative<float>(y->variable_value.data));
    ASSERT_EQ(std::get<float>(y->variable_value.data), 2.0f);

    ASSERT_TRUE(std::holds_alternative<float>(z->variable_value.data));
    ASSERT_EQ(std::get<float>(z->variable_value.data), 2.0f);

    // `Entity` member functions of `Console`.
    ASSERT_EQ(console->get_number_of_non_variable_children(), 1);
}

TEST(adding_and_setting_variable_must_work_appropriately, set_variable_const_std_string)
{
    MockApplication application;
    auto& entity_factory = application.get_entity_factory();
    Universe& universe = application.get_universe();

    VariableStruct x_variable_struct { universe, &universe };
    x_variable_struct.local_name = "x";
    Variable* const x = entity_factory.create_variable(x_variable_struct, AnyValue { 1.0f });
    ASSERT_TRUE(std::holds_alternative<float>(x->variable_value.data));
    ASSERT_EQ(std::get<float>(x->variable_value.data), 1.0f);

    ConsoleStruct console_struct(0, 39, 15, 0); // Some dummy dimensions.
    Console* const console = entity_factory.create_console(
        console_struct);
    entity_factory.create_console_lisp_function_overload("+",
                                                         Request(console),
                                                         &yli::snippets::add_2_floats);
    entity_factory.create_console_lisp_special_form_overload(yli::lisp::SpecialFormType::SET,
                                                             "set!",
                                                             Request(console),
                                                             &yli::snippets::set_variable_const_std_string);
    console->activate();
    console->console_logic_module.activate();
    TextInput* const text_input = console->console_logic_module.edit_input();
    ASSERT_NE(text_input, nullptr);
    text_input->add_characters("(set! x (+ 3.0 4.0))");
    std::optional result {
        ConsoleLogicModule::enter_key(nullptr, nullptr,
                                      *console->get_universe().get_generic_parent_module<Console>(),
                                      *console)
    };
    ASSERT_TRUE(result.has_value());
    ASSERT_FALSE(std::holds_alternative<std::monostate>(result->data));
    ASSERT_TRUE(std::holds_alternative<float>(result->data));
    ASSERT_EQ(std::get<float>(result->data), 7.0f);

    ASSERT_TRUE(std::holds_alternative<float>(x->variable_value.data));
    ASSERT_EQ(std::get<float>(x->variable_value.data), 7.0f);

    // `Entity` member functions of `Console`.
    ASSERT_EQ(console->get_number_of_non_variable_children(), 2);
}
