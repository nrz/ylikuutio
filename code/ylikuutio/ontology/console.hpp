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

#ifndef YLIKUUTIO_ONTOLOGY_CONSOLE_HPP_INCLUDED
#define YLIKUUTIO_ONTOLOGY_CONSOLE_HPP_INCLUDED

#include "lisp_context.hpp"
#include "child_module.hpp"
#include "generic_parent_module.hpp"
#include "apprentice_module.hpp"
#include "master_of_input_modes_module.hpp"
#include "code/ylikuutio/console/console_logic_module.hpp"
#include "code/ylikuutio/console/completion_module.hpp"
#include "code/ylikuutio/console/text_input.hpp"
#include "code/ylikuutio/console/text_input_history.hpp"
#include "code/ylikuutio/console/scrollback_buffer.hpp"
#include "code/ylikuutio/data/any_value.hpp"
#include "code/ylikuutio/sdl/ylikuutio_sdl.hpp"

// Include standard headers
#include <cstddef>  // std::size_t
#include <cstdint>  // std::uint32_t
#include <memory>   // std::unique_ptr
#include <optional> // std::optional
#include <queue>    // std::queue
#include <string>   // std::string
#include <string_view> // std::string_view
#include <vector>   // std::vector

// `Console` works through keypress callbacks and keyrelease callbacks.
// If the action of a key should not happen many times in a very fast
// succession, some means to control the frequency is needed.
// The easiest option is to use a `bool` variable like `bool enable_action`.
//
// In the keypress callback, the value of `enable_action` is tested, and
// nothing is done if it's `false`.
//
// If `enable_action` is `true`, the corresponding action takes place,
// after which `enable_action` is set to `false`.
//
// In the keyrelease callback `enable_action` is set to `true`.
//
// All console-related functions are implemented through keypress
// callbacks and keyrelease callbacks.
//
// `Console` is an `Entity` and multiple `Console`s can be created,
// each with its own commands. It is possible to change between the
// `Console`s by activating another `Console`.

namespace yli::core
{
    class Application;
}

namespace yli::lisp
{
    class Token;
    class CallableExpr;
}

namespace yli::hierarchy
{
    template<typename T1>
    void bind_apprentice_to_master(
        T1& apprentice,
        std::vector<T1*>& apprentice_pointer_vector,
        std::queue<std::size_t>& free_apprenticeID_queue,
        std::size_t& number_of_apprentices) noexcept;
}

namespace yli::memory
{
    template<typename T1, std::size_t DataSize>
    class MemoryAllocator;

    struct AllocationData;
}

namespace yli::ontology
{
    class Registry;
    class GenericMasterModule;
    class Universe;
    class Scene;
    class Font2d;
    class ConsoleLispFunction;
    class ConsoleLispSpecialForm;
    class InputMode;
    class ConsoleCallbackEngine;
    struct ConsoleStruct;

    class Console final : public LispContext
    {
    public:
        // Set pointer to `console` to `nullptr`, set font according to the input,
        // and request a new apprenticeID from `new_font_2d`.
        static std::optional<data::AnyValue> bind_to_new_font_2d(
            Console& console,
            Font2d& new_font_2d) noexcept;

    private:
        Console(
            memory::AllocationData&& allocation_data,
            core::Application& application,
            Universe& universe,
            const ConsoleStruct& console_struct,
            GenericParentModule* universe_parent_module,
            GenericMasterModule* font_2d_master_module);

        ~Console() override;

    public:
        Console(const Console&) = delete; // Delete copy constructor.
        Console& operator=(const Console&) = delete; // Delete copy assignment.

        void activate() override;

        void set_input_mode(InputMode* input_mode);

        bool has_callable_expr(const lisp::Token& token) const override;

        std::unique_ptr<lisp::CallableExpr> get_callable_expr(const lisp::Token& token) override;

        void print_text(std::string_view text) override;

        void print_help();

        void render(const Scene*) const;

        bool enter_console();

        bool exit_console();

        void process_text_input(const SDL_TextInputEvent& text_input_event);

        template<typename ChildType>
        GenericParentModule* get_generic_parent_module() = delete;

        template<typename ApprenticeType>
        GenericMasterModule* get_generic_master_module() = delete;

        template<typename T1, std::size_t DataSize>
        friend class memory::MemoryAllocator;

        ChildModule child_of_universe;
        GenericParentModule parent_of_console_callback_engines;
        GenericParentModule parent_of_console_lisp_functions;
        GenericParentModule parent_of_console_lisp_special_forms;
        ApprenticeModule apprentice_of_font_2d;
        MasterOfInputModesModule master_of_input_modes;

        friend class GenericMasterModule;

        template<typename T1>
        friend void hierarchy::bind_apprentice_to_master(
            T1& apprentice,
            std::vector<T1*>& apprentice_pointer_vector,
            std::queue<std::size_t>& free_apprenticeID_queue,
            std::size_t& number_of_apprentices) noexcept;

        std::string_view get_type() const override;

        Entity* get_parent() const override;

        std::size_t get_number_of_apprentices() const;

        Scene* get_scene() const override;

        std::size_t get_number_of_children() const override;

        std::size_t get_number_of_descendants() const override;

        void copy_historical_input_into_temp_input();

        void delete_character();

        void move_cursor_left();

        void move_cursor_right();

        void move_cursor_to_start_of_line();

        void move_cursor_to_end_of_line();

        void print_completions(const Registry& registry, const std::string& input);

        // Getters for unit tests and for building upon `Console`.

        const std::string& get_prompt() const;

        InputMode* get_input_mode() const;

        // Getters end here.

        const std::uint32_t console_left_x;
        const std::uint32_t console_right_x;
        const std::uint32_t console_top_y;
        const std::uint32_t console_bottom_y;

        const std::uint32_t n_columns;
        const std::uint32_t n_rows;

        console::TextInput new_input; // This is used for new inputs.
        console::TextInput temp_input; // This is used as copy of a unchanged historical input, for editing.
        console::TextInputHistory command_history;
        console::ScrollbackBuffer scrollback_buffer;
        console::ConsoleLogicModule console_logic_module;
        console::CompletionModule completion_module;
    };

    template<>
    inline GenericParentModule* Console::get_generic_parent_module<ConsoleCallbackEngine>()
    {
        return &this->parent_of_console_callback_engines;
    }

    template<>
    inline GenericParentModule* Console::get_generic_parent_module<ConsoleLispFunction>()
    {
        return &this->parent_of_console_lisp_functions;
    }

    template<>
    inline GenericParentModule* Console::get_generic_parent_module<ConsoleLispSpecialForm>()
    {
        return &this->parent_of_console_lisp_special_forms;
    }

    template<>
    inline GenericMasterModule* Console::get_generic_master_module<InputMode>()
    {
        return &this->master_of_input_modes;
    }
}

#endif
