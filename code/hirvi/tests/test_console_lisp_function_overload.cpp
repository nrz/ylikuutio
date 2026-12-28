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
#include "code/hirvi/hirvi.hpp"
#include "code/ylikuutio/data/any_value.hpp"
#include "code/ylikuutio/ontology/entity.hpp"
#include "code/ylikuutio/ontology/universe.hpp"
#include "code/ylikuutio/ontology/variable.hpp"
#include "code/ylikuutio/ontology/console.hpp"
#include "code/ylikuutio/ontology/request.hpp"
#include "code/ylikuutio/ontology/movable_variable_activation.hpp"
#include "code/ylikuutio/ontology/movable_variable_read.hpp"
#include "code/ylikuutio/ontology/variable_struct.hpp"
#include "code/ylikuutio/ontology/console_struct.hpp"
#include "code/ylikuutio/snippets/special_form_callback_snippets.hpp"

// Include standard headers
#include <string> // std::string
#include <vector> // std::vector

namespace yli::ontology
{
    class AbstractConsoleLispFunctionOverload;
}

using yli::ontology::Console;
using yli::ontology::AbstractConsoleLispFunctionOverload;
using yli::ontology::ConsoleStruct;

TEST(variables_console_lisp_function_overload_must_function_appropriately, variables)
{
    constexpr int argc { 0 };
    const char** const argv { nullptr };
    hirvi::HirviApplication hirvi_application(argc, argv);

    ConsoleStruct my_console_struct(0, 39, 15, 0); // Some dummy dimensions.
    Console* const my_console = hirvi_application.get_abstract_entity_factory().create_console(my_console_struct);
    ASSERT_NE(my_console, nullptr);

    const std::string console_lisp_function_name = "variables";
    AbstractConsoleLispFunctionOverload* const console_lisp_function_overload =
            hirvi_application.get_entity_factory().create_console_lisp_function_overload(
                console_lisp_function_name,
                yli::ontology::Request(my_console),
                &yli::ontology::Entity::print_variables0);

    ASSERT_NE(console_lisp_function_overload, nullptr);
    // `LispfunctionOverload` is allocated in using standard allocator so proper alignment should be guaranteed.

    // TODO: `variables` should return a list of variables and not print them in console!
    // Once that is done create a test that counts the number of variables first from the list, creates a new variable, and
    // and then counts the number of variables first from the list again!
}

TEST(set_console_lisp_function_overload_must_function_appropriately, set)
{
    constexpr int argc { 0 };
    const char** const argv { nullptr };
    hirvi::HirviApplication hirvi_application(argc, argv);

    ConsoleStruct my_console_struct(0, 39, 15, 0); // Some dummy dimensions.
    Console* const my_console = hirvi_application.get_abstract_entity_factory().create_console(my_console_struct);
    ASSERT_NE(my_console, nullptr);

    const std::string console_lisp_function_name = "set";
    AbstractConsoleLispFunctionOverload* const console_lisp_function_overload =
            hirvi_application.get_entity_factory().create_console_lisp_function_overload(
                console_lisp_function_name,
                yli::ontology::Request(my_console),
                &yli::snippets::set_variable_const_std_string);

    ASSERT_NE(console_lisp_function_overload, nullptr);
}

TEST(set_must_set_global_x, set_x)
{
    constexpr int argc { 0 };
    const char** const argv { nullptr };
    hirvi::HirviApplication hirvi_application(argc, argv);

    yli::ontology::Universe& universe = hirvi_application.get_universe();

    ConsoleStruct my_console_struct(0, 39, 15, 0); // Some dummy dimensions.
    Console* const my_console = hirvi_application.get_abstract_entity_factory().create_console(my_console_struct);

    const std::string console_lisp_function_name = "set";
    AbstractConsoleLispFunctionOverload* const console_lisp_function_overload =
            hirvi_application.get_entity_factory().
            create_console_lisp_function_overload(
                console_lisp_function_name,
                yli::ontology::Request(my_console),
                &yli::snippets::set_variable_const_std_string);

    yli::ontology::SceneStruct scene_struct;
    // Creating a `Scene` creates a default `Camera` and makes it the currently active `Camera`.
    hirvi_application.get_abstract_entity_factory().create_scene(scene_struct);

    float x = 1234.25f;
    yli::ontology::VariableStruct x_variable_struct(universe, &universe);
    x_variable_struct.local_name = "x";
    x_variable_struct.activate_callback = &yli::ontology::activate_x;
    x_variable_struct.read_callback = &yli::ontology::read_x;
    x_variable_struct.should_call_activate_callback_now = true;
    ASSERT_EQ(universe.get_variable("x"), nullptr);
    universe.create_variable(x_variable_struct, yli::data::AnyValue(x));

    {
        const float x = universe.get_x();
        ASSERT_EQ(x, 1234.25f);
    }

    {
        yli::lisp::ErrorLog error_log;
        console_lisp_function_overload->execute({ "x", "123" }, error_log);
        const float x = universe.get_x();
        ASSERT_EQ(x, 123.0f);
    }
}

TEST(set_must_set_global_y, set_y)
{
    constexpr int argc { 0 };
    const char** const argv { nullptr };
    hirvi::HirviApplication hirvi_application(argc, argv);

    yli::ontology::Universe& universe = hirvi_application.get_universe();

    ConsoleStruct my_console_struct(0, 39, 15, 0); // Some dummy dimensions.
    Console* const my_console = hirvi_application.get_abstract_entity_factory().create_console(my_console_struct);

    const std::string console_lisp_function_name = "set";
    AbstractConsoleLispFunctionOverload* const console_lisp_function_overload =
            hirvi_application.get_entity_factory().create_console_lisp_function_overload(
                console_lisp_function_name,
                yli::ontology::Request(my_console),
                &yli::snippets::set_variable_const_std_string);

    yli::ontology::SceneStruct scene_struct;
    // Creating a `Scene` creates a default `Camera` and makes it the currently active `Camera`.
    hirvi_application.get_abstract_entity_factory().create_scene(scene_struct);

    float y = 1234.25f;
    yli::ontology::VariableStruct y_variable_struct(universe, &universe);
    y_variable_struct.local_name = "y";
    y_variable_struct.activate_callback = &yli::ontology::activate_y;
    y_variable_struct.read_callback = &yli::ontology::read_y;
    y_variable_struct.should_call_activate_callback_now = true;
    ASSERT_EQ(universe.get_variable("y"), nullptr);
    universe.create_variable(y_variable_struct, yli::data::AnyValue(y));

    {
        const float y = universe.get_y();
        ASSERT_EQ(y, 1234.25f);
    }

    {
        yli::lisp::ErrorLog error_log;
        console_lisp_function_overload->execute({ "y", "123" }, error_log);
        const float y = universe.get_y();
        ASSERT_EQ(y, 123.0f);
    }
}

TEST(set_must_set_global_z, set_z)
{
    constexpr int argc { 0 };
    const char** const argv { nullptr };
    hirvi::HirviApplication hirvi_application(argc, argv);

    yli::ontology::Universe& universe = hirvi_application.get_universe();

    ConsoleStruct my_console_struct(0, 39, 15, 0); // Some dummy dimensions.
    Console* const my_console = hirvi_application.get_abstract_entity_factory().create_console(my_console_struct);

    const std::string console_lisp_function_name = "set";
    AbstractConsoleLispFunctionOverload* const console_lisp_function_overload =
            hirvi_application.get_entity_factory().create_console_lisp_function_overload(
                console_lisp_function_name,
                yli::ontology::Request(my_console),
                &yli::snippets::set_variable_const_std_string);

    yli::ontology::SceneStruct scene_struct;
    // Creating a `Scene` creates a default `Camera` and makes it the currently active `Camera`.
    hirvi_application.get_abstract_entity_factory().create_scene(scene_struct);

    float z = 1234.25f;
    yli::ontology::VariableStruct z_variable_struct(universe, &universe);
    z_variable_struct.local_name = "z";
    z_variable_struct.activate_callback = &yli::ontology::activate_z;
    z_variable_struct.read_callback = &yli::ontology::read_z;
    z_variable_struct.should_call_activate_callback_now = true;
    ASSERT_EQ(universe.get_variable("z"), nullptr);
    universe.create_variable(z_variable_struct, yli::data::AnyValue(z));

    {
        const float z = universe.get_z();
        ASSERT_EQ(z, 1234.25f);
    }

    {
        yli::lisp::ErrorLog error_log;
        console_lisp_function_overload->execute({ "z", "123" }, error_log);
        const float z = universe.get_z();
        ASSERT_EQ(z, 123.0f);
    }
}

TEST(set_must_set_global_roll, set_roll)
{
    constexpr int argc { 0 };
    const char** const argv { nullptr };
    hirvi::HirviApplication hirvi_application(argc, argv);

    yli::ontology::Universe& universe = hirvi_application.get_universe();

    ConsoleStruct my_console_struct(0, 39, 15, 0); // Some dummy dimensions.
    Console* const my_console = hirvi_application.get_abstract_entity_factory().create_console(my_console_struct);

    const std::string console_lisp_function_name = "set";
    AbstractConsoleLispFunctionOverload* const console_lisp_function_overload =
            hirvi_application.get_entity_factory().create_console_lisp_function_overload(
                console_lisp_function_name,
                yli::ontology::Request(my_console),
                &yli::snippets::set_variable_const_std_string);

    yli::ontology::SceneStruct scene_struct;
    // Creating a `Scene` creates a default `Camera` and makes it the currently active `Camera`.
    hirvi_application.get_abstract_entity_factory().create_scene(scene_struct);

    const float roll = 0.0f;
    yli::ontology::VariableStruct roll_variable_struct(universe, &universe);
    roll_variable_struct.local_name = "roll";
    roll_variable_struct.activate_callback = &yli::ontology::activate_roll;
    roll_variable_struct.read_callback = &yli::ontology::read_roll;
    roll_variable_struct.should_call_activate_callback_now = true;
    universe.create_variable(roll_variable_struct, yli::data::AnyValue(roll));

    {
        const float roll = universe.get_roll();
        ASSERT_EQ(roll, 0.0f);
    }

    {
        yli::lisp::ErrorLog error_log;
        console_lisp_function_overload->execute({ "roll", "1.25" }, error_log);
        const float roll = universe.get_roll();
        ASSERT_EQ(roll, 1.25f);
    }
}

TEST(set_must_set_global_yaw, set_yaw)
{
    constexpr int argc { 0 };
    const char** const argv { nullptr };
    hirvi::HirviApplication hirvi_application(argc, argv);

    yli::ontology::Universe& universe = hirvi_application.get_universe();

    ConsoleStruct my_console_struct(0, 39, 15, 0); // Some dummy dimensions.
    Console* const my_console = hirvi_application.get_abstract_entity_factory().create_console(my_console_struct);

    const std::string console_lisp_function_name = "set";
    AbstractConsoleLispFunctionOverload* const console_lisp_function_overload =
            hirvi_application.get_entity_factory().create_console_lisp_function_overload(
                console_lisp_function_name,
                yli::ontology::Request(my_console),
                &yli::snippets::set_variable_const_std_string);

    yli::ontology::SceneStruct scene_struct;
    // Creating a `Scene` creates a default `Camera` and makes it the currently active `Camera`.
    hirvi_application.get_abstract_entity_factory().create_scene(scene_struct);

    const float yaw = 0.0f;
    yli::ontology::VariableStruct yaw_variable_struct(universe, &universe);
    yaw_variable_struct.local_name = "yaw";
    yaw_variable_struct.activate_callback = &yli::ontology::activate_yaw;
    yaw_variable_struct.read_callback = &yli::ontology::read_yaw;
    yaw_variable_struct.should_call_activate_callback_now = true;
    universe.create_variable(yaw_variable_struct, yli::data::AnyValue(yaw));

    {
        const float yaw = universe.get_yaw();
        ASSERT_EQ(yaw, 0.0f);
    }

    {
        yli::lisp::ErrorLog error_log;
        console_lisp_function_overload->execute({ "yaw", "1.25" }, error_log);
        const float yaw = universe.get_yaw();
        ASSERT_EQ(yaw, 1.25f);
    }
}

TEST(set_must_set_global_pitch, set_pitch)
{
    constexpr int argc { 0 };
    const char** const argv { nullptr };
    hirvi::HirviApplication hirvi_application(argc, argv);

    yli::ontology::Universe& universe = hirvi_application.get_universe();

    ConsoleStruct my_console_struct(0, 39, 15, 0); // Some dummy dimensions.
    Console* const my_console = hirvi_application.get_abstract_entity_factory().create_console(my_console_struct);

    const std::string console_lisp_function_name = "set";
    AbstractConsoleLispFunctionOverload* const console_lisp_function_overload =
            hirvi_application.get_entity_factory().create_console_lisp_function_overload(
                console_lisp_function_name,
                yli::ontology::Request(my_console),
                &yli::snippets::set_variable_const_std_string);

    yli::ontology::SceneStruct scene_struct;
    // Creating a `Scene` creates a default `Camera` and makes it the currently active `Camera`.
    hirvi_application.get_abstract_entity_factory().create_scene(scene_struct);

    const float pitch = 0.0f;
    yli::ontology::VariableStruct pitch_variable_struct(universe, &universe);
    pitch_variable_struct.local_name = "pitch";
    pitch_variable_struct.activate_callback = &yli::ontology::activate_pitch;
    pitch_variable_struct.read_callback = &yli::ontology::read_pitch;
    pitch_variable_struct.should_call_activate_callback_now = true;
    universe.create_variable(pitch_variable_struct, yli::data::AnyValue(pitch));

    {
        const float pitch = universe.get_pitch();
        ASSERT_EQ(pitch, 0.0f);
    }

    {
        yli::lisp::ErrorLog error_log;
        console_lisp_function_overload->execute({ "pitch", "1.25" }, error_log);
        const float pitch = universe.get_pitch();
        ASSERT_EQ(pitch, 1.25f);
    }
}

TEST(set_must_set_global_azimuth, set_azimuth)
{
    constexpr int argc { 0 };
    const char** const argv { nullptr };
    hirvi::HirviApplication hirvi_application(argc, argv);

    yli::ontology::Universe& universe = hirvi_application.get_universe();

    ConsoleStruct my_console_struct(0, 39, 15, 0); // Some dummy dimensions.
    Console* const my_console = hirvi_application.get_abstract_entity_factory().create_console(my_console_struct);

    const std::string console_lisp_function_name = "set";
    AbstractConsoleLispFunctionOverload* const console_lisp_function_overload =
            hirvi_application.get_entity_factory().create_console_lisp_function_overload(
                console_lisp_function_name,
                yli::ontology::Request(my_console),
                &yli::snippets::set_variable_const_std_string);

    yli::ontology::SceneStruct scene_struct;
    // Creating a `Scene` creates a default `Camera` and makes it the currently active `Camera`.
    hirvi_application.get_abstract_entity_factory().create_scene(scene_struct);

    const float azimuth = 0.0f;
    yli::ontology::VariableStruct azimuth_variable_struct(universe, &universe);
    azimuth_variable_struct.local_name = "azimuth";
    azimuth_variable_struct.activate_callback = &yli::ontology::activate_azimuth;
    azimuth_variable_struct.read_callback = &yli::ontology::read_azimuth;
    azimuth_variable_struct.should_call_activate_callback_now = true;
    universe.create_variable(azimuth_variable_struct, yli::data::AnyValue(azimuth));

    {
        yli::lisp::ErrorLog error_log;
        console_lisp_function_overload->execute({ "azimuth", "0.00" }, error_log);
        ASSERT_EQ(azimuth, 0.0f);
    }

    {
        yli::lisp::ErrorLog error_log;
        console_lisp_function_overload->execute({ "azimuth", "2.50" }, error_log);
        const float azimuth = universe.get_azimuth();
        ASSERT_EQ(azimuth, 2.50f);
    }
}
