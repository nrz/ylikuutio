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

#ifndef YLIKUUTIO_CONSOLE_CONSOLE_LOGIC_MODULE_HPP_INCLUDED
#define YLIKUUTIO_CONSOLE_CONSOLE_LOGIC_MODULE_HPP_INCLUDED

#include "console_state.hpp"
#include "modifier_state.hpp"

// Include standard headers
#include <cstddef>  // std::size_t
#include <limits>   // std::numeric_limits
#include <optional> // std::optional
#include <string>   // std::string

namespace yli::data
{
        class AnyValue;
}

namespace yli::ontology
{
        class GenericParentModule;
        class LispContext;
        class Universe;
        class CallbackEngine;
        class CallbackObject;
        class Console;
        class ConsoleCallbackEngine;
        class ConsoleCallbackObject;
}

namespace yli::console
{
        class Console;
        class TextInput;
        class TextInputHistory;
        class ScrollbackBuffer;

        class ConsoleLogicModule
        {
        public:
                ConsoleLogicModule(
                        ontology::LispContext& context,
                        TextInput& new_input,
                        TextInput& temp_input,
                        TextInputHistory& text_input_history,
                        ScrollbackBuffer& scrollback_buffer,
                        std::size_t n_columns = 80,
                        std::size_t n_rows = 24);

                // State transition functions.
                // `ConsoleLogicModule` keeps track of the console state.
                // Behavior:
                // 1. potentially ask relevant 'modules' if they are ready to change
                //    ('modules' may also do internal changes as a result).
                // 2. do the state change in `ConsoleLogicModule`
                //    (if needed based on the response from relevant 'modules').
                // 3. signal the change to relevant 'modules'.
                //
                // If errors are encountered if any phase, return `std::nullopt`
                // as a sign of failed state transition, but do not roll back changes.
                std::optional<ConsoleState> activate();

                std::optional<ConsoleState> deactivate();

                std::optional<ConsoleState> enter_new_input();

                std::optional<ConsoleState> enter_historical_input();

                std::optional<ConsoleState> enter_temp_input();

                std::optional<ConsoleState> enter_scrollback_buffer();

                std::optional<ConsoleState> exit_scrollback_buffer();

                TextInput* edit_input();

                std::optional<ConsoleState> home();

                std::optional<ConsoleState> end();

                std::optional<ConsoleState> page_up();

                std::optional<ConsoleState> page_down();

                // State inquiry functions.
                bool get_active_in_console() const;

                bool get_active_in_new_input() const;

                bool get_active_in_historical_input() const;

                bool get_active_in_temp_input() const;

                bool get_active_in_scrollback_buffer() const;

                ConsoleState get() const;

                // Module inquiry functions.
                TextInput& get_new_input() const;

                TextInput& get_temp_input() const;

                TextInputHistory& get_text_input_history() const;

                ScrollbackBuffer& get_scrollback_buffer() const;

                const TextInput*
                get_visible_input() const; // The currently selected input, can be: new input, historical input, or temp input.
                std::optional<std::size_t> get_n_lines_of_visible_input() const;

                std::size_t
                get_temp_input_index() const;   // Index of the current temp input, or `std::numeric_limits<std::size_t>::max()` if none.

                std::size_t get_n_columns() const;

                std::size_t get_n_rows() const;

                void invalidate_temp_input();

                // Public callbacks.

                // Action mode keypress callbacks begin here.

                static std::optional<data::AnyValue> enter_console(
                        ontology::Universe& universe,
                        ontology::CallbackEngine*,
                        ontology::CallbackObject*,
                        ontology::GenericParentModule&,
                        const data::AnyValue&);

                // Console mode keyrelease callbacks begin here.

                static std::optional<data::AnyValue> release_left_control_in_console(
                        ontology::ConsoleCallbackEngine*,
                        ontology::ConsoleCallbackObject*,
                        ontology::GenericParentModule&,
                        ontology::Console& console);

                static std::optional<data::AnyValue> release_right_control_in_console(
                        ontology::ConsoleCallbackEngine*,
                        ontology::ConsoleCallbackObject*,
                        ontology::GenericParentModule&,
                        ontology::Console& console);

                static std::optional<data::AnyValue> release_left_alt_in_console(
                        ontology::ConsoleCallbackEngine*,
                        ontology::ConsoleCallbackObject*,
                        ontology::GenericParentModule&,
                        ontology::Console& console);

                static std::optional<data::AnyValue> release_right_alt_in_console(
                        ontology::ConsoleCallbackEngine*,
                        ontology::ConsoleCallbackObject*,
                        ontology::GenericParentModule&,
                        ontology::Console& console);

                static std::optional<data::AnyValue> release_left_shift_in_console(
                        ontology::ConsoleCallbackEngine*,
                        ontology::ConsoleCallbackObject*,
                        ontology::GenericParentModule&,
                        ontology::Console& console);

                static std::optional<data::AnyValue> release_right_shift_in_console(
                        ontology::ConsoleCallbackEngine*,
                        ontology::ConsoleCallbackObject*,
                        ontology::GenericParentModule&,
                        ontology::Console& console);

                // yli::ontology::Console mode keypress callbacks begin here.

                static std::optional<data::AnyValue> exit_console(
                        ontology::ConsoleCallbackEngine*,
                        ontology::ConsoleCallbackObject*,
                        ontology::GenericParentModule&,
                        ontology::Console& console);

                static std::optional<data::AnyValue> press_left_control_in_console(
                        ontology::ConsoleCallbackEngine*,
                        ontology::ConsoleCallbackObject*,
                        ontology::GenericParentModule&,
                        ontology::Console& console);

                static std::optional<data::AnyValue> press_right_control_in_console(
                        ontology::ConsoleCallbackEngine*,
                        ontology::ConsoleCallbackObject*,
                        ontology::GenericParentModule&,
                        ontology::Console& console);

                static std::optional<data::AnyValue> press_left_alt_in_console(
                        ontology::ConsoleCallbackEngine*,
                        ontology::ConsoleCallbackObject*,
                        ontology::GenericParentModule&,
                        ontology::Console& console);

                static std::optional<data::AnyValue> press_right_alt_in_console(
                        ontology::ConsoleCallbackEngine*,
                        ontology::ConsoleCallbackObject*,
                        ontology::GenericParentModule&,
                        ontology::Console& console);

                static std::optional<data::AnyValue> press_left_shift_in_console(
                        ontology::ConsoleCallbackEngine*,
                        ontology::ConsoleCallbackObject*,
                        ontology::GenericParentModule&,
                        ontology::Console& console);

                static std::optional<data::AnyValue> press_right_shift_in_console(
                        ontology::ConsoleCallbackEngine*,
                        ontology::ConsoleCallbackObject*,
                        ontology::GenericParentModule&,
                        ontology::Console& console);

                static std::optional<data::AnyValue> move_to_previous_input(
                        ontology::ConsoleCallbackEngine*,
                        ontology::ConsoleCallbackObject*,
                        ontology::GenericParentModule&,
                        ontology::Console& console);

                static std::optional<data::AnyValue> move_to_next_input(
                        ontology::ConsoleCallbackEngine*,
                        ontology::ConsoleCallbackObject*,
                        ontology::GenericParentModule&,
                        ontology::Console& console);

                static std::optional<data::AnyValue> backspace(
                        ontology::ConsoleCallbackEngine*,
                        ontology::ConsoleCallbackObject*,
                        ontology::GenericParentModule&,
                        ontology::Console& console);

                static std::optional<data::AnyValue> tab(
                        ontology::ConsoleCallbackEngine*,
                        ontology::ConsoleCallbackObject*,
                        ontology::GenericParentModule&,
                        ontology::Console&);

                static std::optional<data::AnyValue> enter_key(
                        ontology::ConsoleCallbackEngine*,
                        ontology::ConsoleCallbackObject*,
                        ontology::GenericParentModule&,
                        ontology::Console& console);

                static std::optional<data::AnyValue> ctrl_c(
                        ontology::ConsoleCallbackEngine*,
                        ontology::ConsoleCallbackObject*,
                        ontology::GenericParentModule&,
                        ontology::Console& console);

                static std::optional<data::AnyValue> ctrl_w(
                        ontology::ConsoleCallbackEngine*,
                        ontology::ConsoleCallbackObject*,
                        ontology::GenericParentModule&,
                        ontology::Console& console);

                static std::optional<data::AnyValue> page_up(
                        ontology::ConsoleCallbackEngine*,
                        ontology::ConsoleCallbackObject*,
                        ontology::GenericParentModule&,
                        ontology::Console& console);

                static std::optional<data::AnyValue> page_down(
                        ontology::ConsoleCallbackEngine*,
                        ontology::ConsoleCallbackObject*,
                        ontology::GenericParentModule&,
                        ontology::Console& console);

                static std::optional<data::AnyValue> home(
                        ontology::ConsoleCallbackEngine*,
                        ontology::ConsoleCallbackObject*,
                        ontology::GenericParentModule&,
                        ontology::Console& console);

                static std::optional<data::AnyValue> end(
                        ontology::ConsoleCallbackEngine*,
                        ontology::ConsoleCallbackObject*,
                        ontology::GenericParentModule&,
                        ontology::Console& console);

                // Console command callbacks begin here.

                static std::optional<data::AnyValue> clear(
                        ontology::Console& console);

                // Public callbacks end here.

        private:
                std::optional<ConsoleState> signal_state_change(ConsoleState old_state,
                                                                ConsoleState new_state) const;

                std::optional<ConsoleState> switch_to_state(ConsoleState new_state);

                ConsoleState state { INACTIVE_IN_NEW_INPUT };
                ontology::LispContext& context;
                TextInput& new_input;
                TextInput& temp_input;
                TextInputHistory& text_input_history;
                ScrollbackBuffer& scrollback_buffer;

                const std::size_t n_columns;
                const std::size_t n_rows;

                std::size_t temp_input_index { std::numeric_limits<std::size_t>::max() };

                ModifierState modifier_state;

        public:
                const std::string prompt { "$ " };
        };
}

#endif
