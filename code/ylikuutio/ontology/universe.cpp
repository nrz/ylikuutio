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

#ifndef __STDC_FORMAT_MACROS
// For MinGW.
#define __STDC_FORMAT_MACROS
#endif

#ifndef GLM_FORCE_RADIANS
#define GLM_FORCE_RADIANS
#endif

#include "universe.hpp"
#include "entity.hpp"
#include "scene.hpp"
#include "font_2d.hpp"
#include "text_2d.hpp"
#include "camera.hpp"
#include "console.hpp"
#include "abstract_entity_factory.hpp"
#include "entity_variable_activation.hpp"
#include "entity_variable_read.hpp"
#include "request.hpp"
#include "request_resolver.hpp"
#include "horizontal_alignment.hpp"
#include "vertical_alignment.hpp"
#include "universe_struct.hpp"
#include "variable_struct.hpp"
#include "text_struct.hpp"
#include "get_number_of_descendants.hpp"
#include "code/ylikuutio/audio/audio_system.hpp"
#include "code/ylikuutio/core/application.hpp"
#include "code/ylikuutio/data/any_value.hpp"
#include "code/ylikuutio/event/event_system.hpp"
#include "code/ylikuutio/geometry/radians_to_degrees.hpp"
#include "code/ylikuutio/hierarchy/get_first_child.hpp"
#include "code/ylikuutio/hierarchy/request_childID.hpp"
#include "code/ylikuutio/hierarchy/set_child_pointer.hpp"
#include "code/ylikuutio/hierarchy/unbind_child_from_parent.hpp"
#include "code/ylikuutio/input/input.hpp"
#include "code/ylikuutio/input/input_system.hpp"
#include "code/ylikuutio/opengl/opengl.hpp"
#include "code/ylikuutio/opengl/ubo_block_enums.hpp"
#include "code/ylikuutio/opengl/ylikuutio_glew.hpp" // GLfloat, GLuint etc.
#include "code/ylikuutio/render/graphics_api_backend.hpp"
#include "code/ylikuutio/render/render_system.hpp"
#include "code/ylikuutio/render/render_system_struct.hpp"
#include "code/ylikuutio/render/render_struct.hpp"
#include "code/ylikuutio/sdl/ylikuutio_sdl.hpp"
#include "code/ylikuutio/time/time.hpp"

// Include GLM
#ifndef __GLM_GLM_HPP_INCLUDED
#define __GLM_GLM_HPP_INCLUDED
#include <glm/glm.hpp> // glm
#endif

#ifndef __GLM_GTC_TYPE_PTR_HPP_INCLUDED
#define __GLM_GTC_TYPE_PTR_HPP_INCLUDED
#include <glm/gtc/type_ptr.hpp> // glm::value_ptr
#endif

// Include standard headers
#include <cmath>     // std::cos, std::sin
#include <cstddef>   // std::size_t
#include <cstdint>   // std::int32_t, std::uint32_t
#include <iomanip>   // std::setprecision
#include <ios>       // std::fixed
#include <iostream>  // std::cout, std::cerr
#include <limits>    // std::numeric_limits
#include <numbers>   // std::numbers::pi
#include <optional>  // std::nullopt, std::optional
#include <sstream>   // std::stringstream
#include <stdexcept> // std::runtime_error
#include <string>    // std::string
#include <string_view> // std::string_view
#include <utility>   // std::move
#include <vector>    // std::vector

namespace yli::memory
{
    struct AllocationData;
}

namespace yli::ontology
{
    class GenericParentModule;
    class Font2d;
    class InputMode;

    struct InputModeStruct;

    const std::string Universe::version = "0.0.10";

    void Universe::bind_entity(Entity* const entity) noexcept
    {
        // no-op when called during initialization of the `Entity` base class of `Universe` itself.
        if (entity == this)
        {
            return;
        }

        // get `entityID` from `Universe` and set pointer to `entity`.

        // `entity` must not be `nullptr` (use `this` as the first argument).
        entity->entityID = hierarchy::request_childID(this->entity_pointer_vector, this->free_entityID_queue);
        // set pointer to the child in parent's child pointer vector so that parent knows about children's whereabouts!
        hierarchy::set_child_pointer(entity->entityID, entity, this->entity_pointer_vector, this->free_entityID_queue,
                                     this->number_of_entities);
    }

    void Universe::unbind_entity(const std::size_t entityID) noexcept
    {
        hierarchy::unbind_child_from_parent(
            entityID,
            this->entity_pointer_vector,
            this->free_entityID_queue,
            this->number_of_entities);
    }

    Universe::Universe(
        memory::AllocationData&& allocation_data,
        core::Application& application,
        const UniverseStruct& universe_struct)
        : Entity(std::move(allocation_data), application, *this, universe_struct), // `Universe` has no parent.
          parent_of_ecosystems(
              *this,
              this->registry,
              "ecosystems"),
          parent_of_scenes(
              *this,
              this->registry,
              "scenes"),
          parent_of_audio_tracks(
              *this,
              this->registry,
              "audio_tracks"),
          parent_of_font_2ds(
              *this,
              this->registry,
              "font_2ds"),
          parent_of_input_modes(
              *this,
              this->registry,
              "input_modes"),
          parent_of_consoles(
              *this,
              this->registry,
              "consoles"),
          framebuffer_module(universe_struct.framebuffer_module_struct),
          application_name { universe_struct.application_name },
          graphics_api_backend { sdl::init_sdl(universe_struct.graphics_api_backend) },
          display_modes { sdl::get_display_modes(this->graphics_api_backend) },
          n_displays { static_cast<std::uint32_t>(this->display_modes.size()) },
          display_mode { this->get_preferred_display_mode() },
          is_silent { !(this->get_is_opengl_in_use() || this->get_is_vulkan_in_use()) || universe_struct.is_silent },
          is_physical { universe_struct.is_physical },
          is_fullscreen { universe_struct.is_fullscreen },
          window_width { universe_struct.window_width },
          window_height { universe_struct.window_height },
          window_title { universe_struct.window_title },
          mouse_x { static_cast<std::int32_t>(this->window_width / 2) },
          mouse_y { static_cast<std::int32_t>(this->window_height / 2) },
          speed { universe_struct.speed },
          turbo_factor { universe_struct.turbo_factor },
          twin_turbo_factor { universe_struct.twin_turbo_factor },
          mouse_speed { universe_struct.mouse_speed },
          znear { universe_struct.znear },
          zfar { universe_struct.zfar },
          aspect_ratio { static_cast<float>(this->window_width) / static_cast<float>(this->window_height) },
          text_size { universe_struct.text_size },
          font_size { universe_struct.font_size },
          max_fps { universe_struct.max_fps }
    {
        // call `set_global_name` here because it can't be done in `Entity` constructor.
        this->set_global_name(universe_struct.global_name);

        if (this->window_title.empty())
        {
            this->window_title = "Ylikuutio " + version;
        }

        this->create_should_render_variable();

        if (this->graphics_api_backend == render::GraphicsApiBackend::HEADLESS)
        {
            this->is_exit_requested = true;
        }
        else
        {
            render::RenderSystemStruct render_system_struct;
            this->render_system = std::make_unique<render::RenderSystem>(*this, render_system_struct);
        }
    }

    Universe::~Universe()
    {
        SDL_Quit();

        this->unbind_entity(this->entityID);

        if (!this->global_name.empty())
        {
            // OK, this `Universe` had a global name, so it's global name shall be erased.
            this->universe.erase_entity(this->global_name);
        }
    }

    void Universe::do_physics() const
    {
        if (this->active_scene != nullptr)
        {
            this->active_scene->do_physics();
        }

        Camera* const camera = this->get_active_camera();

        if (camera == nullptr) [[unlikely]]
        {
            throw std::runtime_error("ERROR: `Universe::do_physics`: `camera` is `nullptr`!");
        }

        camera->compute_and_update_matrices_from_inputs(this->initial_fov, this->aspect_ratio, this->znear, this->zfar);
    }

    void Universe::update() const
    {
        if (this->active_scene != nullptr)
        {
            this->active_scene->update();
        }
    }

    void Universe::start_simulation()
    {
        if (this->parent_of_font_2ds.get_number_of_children() == 0)
        {
            return;
        }

        AbstractEntityFactory& entity_factory = this->application.get_abstract_entity_factory();

        auto* const font_2d = static_cast<Font2d*>(
            hierarchy::get_first_child(
                this->parent_of_font_2ds.child_pointer_vector,
                this->parent_of_font_2ds.get_number_of_children()));

        if (font_2d == nullptr)
        {
            return;
        }

        // Create angles and cartesian coordinates text, on bottom left corner.
        TextStruct angles_and_coordinates_text_struct;
        angles_and_coordinates_text_struct.font_2d_parent = Request(font_2d);
        angles_and_coordinates_text_struct.position.x = 0.0f;
        angles_and_coordinates_text_struct.position.y = 0.0f;
        angles_and_coordinates_text_struct.text_size = this->text_size;
        angles_and_coordinates_text_struct.font_size = this->font_size;
        angles_and_coordinates_text_struct.position.horizontal_alignment = LEFT;
        angles_and_coordinates_text_struct.position.vertical_alignment = BOTTOM;
        Text2d* angles_and_coordinates_text_2d = entity_factory.create_text_2d(angles_and_coordinates_text_struct);

        if (angles_and_coordinates_text_2d == nullptr)
        {
            return;
        }

        // Create time data text, on top left corner.
        TextStruct time_text_struct { Request(font_2d) };
        time_text_struct.position.x = 0.0f;
        time_text_struct.position.y = static_cast<float>(this->window_height);
        time_text_struct.text_size = this->text_size;
        time_text_struct.font_size = this->font_size;
        time_text_struct.position.horizontal_alignment = LEFT;
        time_text_struct.position.vertical_alignment = TOP;
        Text2d* time_text_2d = entity_factory.create_text_2d(time_text_struct);

        if (time_text_2d == nullptr)
        {
            return;
        }

        // Create help text.
        TextStruct help_text_struct { Request(font_2d) };
        help_text_struct.position.x = 0.0f;
        help_text_struct.position.y = static_cast<float>(this->window_height - (3 * this->text_size));
        help_text_struct.text_size = this->text_size;
        help_text_struct.font_size = this->font_size;
        help_text_struct.position.horizontal_alignment = LEFT;
        help_text_struct.position.vertical_alignment = TOP;
        Text2d* help_text_2d = entity_factory.create_text_2d(help_text_struct);

        if (help_text_2d == nullptr)
        {
            return;
        }

        // Print frame rate data on top right corner.
        TextStruct frame_rate_text_struct { Request(font_2d) };
        frame_rate_text_struct.position.x = static_cast<float>(this->window_width);
        frame_rate_text_struct.position.y = static_cast<float>(this->window_height);
        frame_rate_text_struct.text_size = this->text_size;
        frame_rate_text_struct.font_size = this->font_size;
        frame_rate_text_struct.position.horizontal_alignment = RIGHT;
        frame_rate_text_struct.position.vertical_alignment = TOP;
        Text2d* frame_rate_text_2d = entity_factory.create_text_2d(frame_rate_text_struct);

        if (frame_rate_text_2d == nullptr)
        {
            return;
        }

        sdl::flush_sdl_event_queue();
        input::enable_relative_mouse_mode(this->window);

        // This method contains the main simulation loop.

        while (!this->is_exit_requested)
        {
            // The main simulation loop works in the following way:
            // 1. Read and process inputs.
            // 2. Process AI.
            // 3. Process physics.
            // 4. Update information about current location and orientation (for rendering).
            // 5. Render.

            if (const double current_time_in_main_loop = time::get_time();
                current_time_in_main_loop - this->last_time_for_display_sync >= (1.0 / this->max_fps))
            {
                this->update_last_time_for_display_sync();

                this->increment_number_of_frames();

                while (current_time_in_main_loop - this->last_time_to_display_fps >= 1.0)
                {
                    // If last `std::stringstream` here was more than 1 sec ago,
                    // std::stringstream` and reset number of frames.
                    if (this->number_of_frames > 0)
                    {
                        std::stringstream ms_frame_text_stringstream;
                        ms_frame_text_stringstream << std::fixed << std::setprecision(2) <<
                                1000.0f / static_cast<float>(this->number_of_frames) << " ms/frame; " <<
                                this->number_of_frames << " Hz";
                        const std::string ms_frame_text = ms_frame_text_stringstream.str();
                        frame_rate_text_2d->change_string(ms_frame_text);
                        this->reset_number_of_frames();
                    }

                    // `last_time_to_display_fps` needs to be incremented to avoid infinite loop.
                    this->increment_last_time_to_display_fps();

                    // Update audio also (in case the sound has reached the end).
                    if (audio::AudioSystem* const audio_system = this->get_audio_system(); audio_system != nullptr)
                    {
                        audio_system->update();
                    }
                }

                // Clear the screen.
                if (this->graphics_api_backend == render::GraphicsApiBackend::OPENGL)
                {
                    render::RenderSystem::clear_color_and_depth_buffers();
                }

                this->compute_delta_time();

                this->mouse_x = static_cast<std::int32_t>(this->window_width / 2);
                this->mouse_y = static_cast<std::int32_t>(this->window_height / 2);

                const InputMode* const input_mode = this->parent_of_input_modes.get_active_input_mode();

                if (input_mode == nullptr)
                {
                    return;
                }

                // 1. Read and process inputs.
                // Poll all SDL events.
                this->get_event_system().poll_events(*input_mode);

                // mouse position.
                const auto xpos = static_cast<float>(this->mouse_x);
                const auto ypos = static_cast<float>(this->mouse_y);

                // Reset mouse position for next frame.
                if (has_mouse_focus)
                {
                    input::set_cursor_position(
                        this->window,
                        static_cast<float>(this->window_width) / 2,
                        static_cast<float>(this->window_height) / 2);

                    if (this->has_mouse_ever_moved || (std::abs(xpos) > 0.0001) || (std::abs(ypos) > 0.0001))
                    {
                        this->has_mouse_ever_moved = true;

                        // Compute new orientation.
                        this->update_yaw(xpos);
                        this->update_pitch(ypos);
                    }
                }

                {
                    const float roll = this->get_roll();
                    const float yaw = this->get_yaw();
                    const float pitch = this->get_pitch();

                    auto direction = glm::vec3(
                        std::cos(pitch) * std::cos(yaw),
                        std::cos(pitch) * std::sin(yaw),
                        std::sin(pitch));

                    const float neg_roll = -roll;
                    auto right = glm::vec3(std::sin(yaw) * std::cos(neg_roll),
                                           -1.0f * std::cos(yaw) * std::cos(neg_roll), std::sin(neg_roll));

                    // Up vector.
                    this->set_up(glm::cross(right, direction));

                    this->set_direction(direction);

                    // Right vector.
                    this->set_right(right);
                }

                if (!this->in_console)
                {
                    this->get_input_system().process_keys(this->get_input_method(), *input_mode);
                }

                // 2. Process AI.
                // Intentional actors (AIs and keyboard controlled ones).
                this->update();

                // 3. Process physics.
                // Gravity etc. physical phenomena.
                this->do_physics();

                // 4. Update information about current location and orientation (for rendering).

                if (angles_and_coordinates_text_2d != nullptr)
                {
                    std::stringstream angles_and_coordinates_stringstream;
                    angles_and_coordinates_stringstream << std::fixed << std::setprecision(2) <<
                            this->get_yaw() << "," <<
                            this->get_pitch() << " rad; " <<
                            geometry::radians_to_degrees(this->get_yaw()) << "," <<
                            geometry::radians_to_degrees(this->get_pitch()) << " deg\n" <<
                            "(" <<
                            this->get_x() << "," <<
                            this->get_y() << "," <<
                            this->get_z() << ")";
                    const std::string angles_and_coordinates_string = angles_and_coordinates_stringstream.str();
                    angles_and_coordinates_text_2d->change_string(angles_and_coordinates_string);
                }

                if (time_text_2d != nullptr)
                {
                    std::stringstream time_stringstream;
                    time_stringstream << std::fixed << std::setprecision(2) << time::get_time() << " sec";
                    const std::string time_string = time_stringstream.str();
                    time_text_2d->change_string(time_string);
                }

                const std::string on_string = "on";
                const std::string off_string = "off";

                if (help_text_2d != nullptr)
                {
                    if (this->in_help_mode && this->can_display_help_screen)
                    {
                        Scene* const scene = this->active_scene;
                        const std::string help_text_string =
                                (this->application_name.empty() ? "Ylikuutio" : this->application_name) + " " + version
                                + "\n"
                                "\n"
                                "arrow keys\n"
                                "space jump\n"
                                "enter duck\n"
                                "F1 help mode\n"
                                "`  enter console\n"
                                "I  invert mouse (" + (this->is_invert_mouse_in_use ? on_string : off_string) + ")\n"
                                "F  flight mode (" + (scene == nullptr || scene->get_is_flight_mode_in_use()
                                                          ? on_string
                                                          : off_string) + ")\n"
                                "Ctrl      turbo\n"
                                "Ctrl+Ctrl extra turbo\n"
                                "for debugging:\n"
                                "G  grass texture\n"
                                "O  orange fur texture\n"
                                "P  pink geometric tiles texture\n"
                                "T  terrain species\n"
                                "A  suzanne species\n";
                        help_text_2d->change_string(help_text_string);
                    }
                    else
                    {
                        help_text_2d->change_string("");
                    }
                }

                // 5. Render.
                // Render the `Universe`.
                this->render();

                this->finalize_delta_time_loop();
            }
        }
    }

    void Universe::update_mouse_x(const std::int32_t x_change)
    {
        this->mouse_x += x_change; // horizontal motion relative to screen center.
    }

    void Universe::update_mouse_y(const std::int32_t y_change)
    {
        this->mouse_y += y_change; // vertical motion relative to screen center.
    }

    void Universe::gain_focus()
    {
        this->has_mouse_focus = true;
    }

    void Universe::lose_focus()
    {
        this->has_mouse_focus = false;
    }

    void Universe::request_exit()
    {
        this->is_exit_requested = true;
    }

    void Universe::render(const render::RenderStruct& render_struct) const
    {
        // Used `RenderSystem` rendering implementation depends of the graphics API.
        // Software rendering renders to a CPU memory region or to file.
        // TODO: implement Vulkan rendering!
        // TODO: implement software rendering!

        if (!this->should_render) [[unlikely]]
        {
            return;
        }

        if (this->render_system == nullptr) [[unlikely]]
        {
            throw std::runtime_error("ERROR: `Universe::render`: `this->render_system` is `nullptr`!");
        }

        if (this->get_active_camera() != nullptr) [[likely]]
        {
            if (this->get_is_opengl_in_use()) [[likely]]
            {
                // Send our view matrix to the uniform buffer object (UBO).
                glBindBuffer(GL_UNIFORM_BUFFER, this->get_active_camera()->get_camera_uniform_block());
                glBufferSubData(
                    GL_UNIFORM_BUFFER,
                    opengl::camera_ubo::CameraUboBlockOffsets::V,
                    sizeof(glm::mat4),
                    glm::value_ptr(this->get_view_matrix())); // mat4
                glBindBuffer(GL_UNIFORM_BUFFER, 0);

                this->get_active_camera()->render();
            }
            else if (this->get_is_vulkan_in_use())
            {
                std::cerr << "ERROR: `Universe::render`: Vulkan is not supported yet!\n";
            }

            this->get_render_system().render(render_struct);
        }

        opengl::print_opengl_errors("ERROR: `Universe::render`: OpenGL error detected!\n");
    }

    void Universe::render()
    {
        render::RenderStruct render_struct;
        render_struct.scene = this->active_scene;
        render_struct.parent_of_font_2ds = &this->parent_of_font_2ds;
        render_struct.window = this->window;
        this->render(render_struct);
    }

    void Universe::render_without_changing_depth_test()
    {
        render::RenderStruct render_struct;
        render_struct.scene = this->active_scene;
        render_struct.parent_of_font_2ds = &this->parent_of_font_2ds;
        render_struct.window = this->window;
        render_struct.should_change_depth_test = false;
        this->render(render_struct);
    }

    void Universe::set_active_scene(const Request<Scene>& scene_request)
    {
        Scene* scene = resolve_request(scene_request, this->registry);

        this->active_scene = scene;

        if (this->active_scene != nullptr)
        {
            this->turbo_factor = this->active_scene->get_turbo_factor();
            this->twin_turbo_factor = this->active_scene->get_twin_turbo_factor();
        }
    }

    Camera* Universe::get_active_camera() const
    {
        if (this->active_scene != nullptr) [[likely]]
        {
            return this->active_scene->get_active_camera();
        }

        return nullptr; // No active `Scene`, so no active `Camera` either.
    }

    void Universe::set_active_camera(Camera* const camera)
    {
        // Changing the active `Camera` does not change the active `Scene`!

        const auto scene_parent_of_camera = static_cast<Scene*>(camera->get_parent());

        if (scene_parent_of_camera == nullptr) [[unlikely]]
        {
            throw std::runtime_error("ERROR: `Universe::set_active_camera`: `scene_parent_of_camera` is `nullptr`!");
        }

        scene_parent_of_camera->set_active_camera(camera);
    }

    const glm::vec3& Universe::get_xyz() const
    {
        const Camera* const camera = this->get_active_camera();

        if (camera == nullptr) [[unlikely]]
        {
            throw std::runtime_error("ERROR: `Universe::get_xyz`: `camera` is `nullptr`!");
        }

        return camera->location.xyz;
    }

    void Universe::set_xyz(const glm::vec3& xyz) const
    {
        Camera* const camera = this->get_active_camera();

        if (camera == nullptr) [[unlikely]]
        {
            throw std::runtime_error("ERROR: `Universe::set_xyz`: `camera` is `nullptr`!");
        }

        camera->location.xyz = xyz;
    }

    void Universe::update_xyz(const glm::vec3& xyz) const
    {
        Camera* const camera = this->get_active_camera();

        if (camera == nullptr) [[unlikely]]
        {
            throw std::runtime_error("ERROR: `Universe::update_xyz`: `camera` is `nullptr`!");
        }

        camera->location.update_xyz(xyz);
    }

    float Universe::get_x() const
    {
        const Camera* const camera = this->get_active_camera();

        if (camera == nullptr) [[unlikely]]
        {
            throw std::runtime_error("ERROR: `Universe::get_x`: `camera` is `nullptr`!");
        }

        return camera->location.xyz.x;
    }

    void Universe::set_x(const float x) const
    {
        Camera* const camera = this->get_active_camera();

        if (camera == nullptr) [[unlikely]]
        {
            throw std::runtime_error("ERROR: `Universe::set_x`: `camera` is `nullptr`!");
        }

        camera->location.xyz.x = x;
    }

    float Universe::get_y() const
    {
        const Camera* const camera = this->get_active_camera();

        if (camera == nullptr) [[unlikely]]
        {
            throw std::runtime_error("ERROR: `Universe::get_y`: `camera` is `nullptr`!");
        }

        return camera->location.xyz.y;
    }

    void Universe::set_y(const float y) const
    {
        Camera* const camera = this->get_active_camera();

        if (camera == nullptr) [[unlikely]]
        {
            throw std::runtime_error("ERROR: `Universe::set_y`: `camera` is `nullptr`!");
        }

        camera->location.xyz.y = y;
    }

    float Universe::get_z() const
    {
        const Camera* const camera = this->get_active_camera();

        if (camera == nullptr) [[unlikely]]
        {
            throw std::runtime_error("ERROR: `Universe::get_z`: `camera` is `nullptr`!");
        }

        return camera->location.xyz.z;
    }

    void Universe::set_z(const float z) const
    {
        Camera* const camera = this->get_active_camera();

        if (camera == nullptr) [[unlikely]]
        {
            throw std::runtime_error("ERROR: `Universe::set_z`: `camera` is `nullptr`!");
        }

        camera->location.xyz.z = z;
    }

    const glm::vec3& Universe::get_direction() const
    {
        const Camera* const camera = this->get_active_camera();

        if (camera == nullptr) [[unlikely]]
        {
            throw std::runtime_error("ERROR: `Universe::get_direction`: `camera` is `nullptr`!");
        }

        return camera->direction;
    }

    void Universe::set_direction(const glm::vec3& direction) const
    {
        Camera* const camera = this->get_active_camera();

        if (camera == nullptr) [[unlikely]]
        {
            throw std::runtime_error("ERROR: `Universe::set_direction`: `camera` is `nullptr`!");
        }

        camera->direction = direction;
    }

    const glm::vec3& Universe::get_right() const
    {
        const Camera* const camera = this->get_active_camera();

        if (camera == nullptr) [[unlikely]]
        {
            throw std::runtime_error("ERROR: `Universe::get_right`: `camera` is `nullptr`!");
        }

        return camera->right;
    }

    void Universe::set_right(const glm::vec3& right) const
    {
        Camera* const camera = this->get_active_camera();

        if (camera == nullptr) [[unlikely]]
        {
            throw std::runtime_error("ERROR: `Universe::set_right`: `camera` is `nullptr`!");
        }

        camera->right = right;
    }

    const glm::vec3& Universe::get_up() const
    {
        const Camera* const camera = this->get_active_camera();

        if (camera == nullptr) [[unlikely]]
        {
            throw std::runtime_error("ERROR: `Universe::get_up`: `camera` is `nullptr`!");
        }

        return camera->up;
    }

    void Universe::set_up(const glm::vec3& up) const
    {
        Camera* const camera = this->get_active_camera();

        if (camera == nullptr) [[unlikely]]
        {
            throw std::runtime_error("ERROR: `Universe::set_up`: `camera` is `nullptr`!");
        }

        camera->up = up;
    }

    float Universe::get_roll() const
    {
        const Camera* const camera = this->get_active_camera();

        if (camera == nullptr) [[unlikely]]
        {
            throw std::runtime_error("ERROR: `Universe::get_roll`: `camera` is `nullptr`!");
        }

        return camera->get_roll();
    }

    void Universe::set_roll(const float roll) const
    {
        Camera* const camera = this->get_active_camera();

        if (camera == nullptr) [[unlikely]]
        {
            throw std::runtime_error("ERROR: `Universe::set_roll`: `camera` is `nullptr`!");
        }

        camera->set_roll(roll);
    }

    float Universe::get_yaw() const
    {
        const Camera* const camera = this->get_active_camera();

        if (camera == nullptr) [[unlikely]]
        {
            throw std::runtime_error("ERROR: `Universe::get_yaw`: `camera` is `nullptr`!");
        }

        return camera->get_yaw();
    }

    void Universe::set_yaw(const float yaw) const
    {
        Camera* const camera = this->get_active_camera();

        if (camera == nullptr) [[unlikely]]
        {
            throw std::runtime_error("ERROR: `Universe::set_yaw`: `camera` is `nullptr`!");
        }

        camera->set_yaw(yaw);
    }

    void Universe::update_yaw(const float x_position) const
    {
        const float temp_yaw = this->get_yaw() +
                               (this->mouse_speed * (static_cast<float>(this->window_width) / 2 - x_position));
        this->set_yaw(static_cast<float>(remainder(temp_yaw, (2.0f * std::numbers::pi))));
    }

    float Universe::get_pitch() const
    {
        const Camera* const camera = this->get_active_camera();

        if (camera == nullptr) [[unlikely]]
        {
            throw std::runtime_error("ERROR: `Universe::get_pitch`: `camera` is `nullptr`!");
        }

        return camera->get_pitch();
    }

    void Universe::set_pitch(const float pitch) const
    {
        Camera* const camera = this->get_active_camera();

        if (camera == nullptr) [[unlikely]]
        {
            throw std::runtime_error("ERROR: `Universe::set_pitch`: `camera` is `nullptr`!");
        }

        camera->set_pitch(pitch);
    }

    void Universe::update_pitch(const float y_position) const
    {
        const float temp_pitch = (this->is_invert_mouse_in_use)
                                     ? (this->get_pitch() - this->mouse_speed * (
                                            static_cast<float>(this->window_height) / 2 - y_position))
                                     : (this->get_pitch() + this->mouse_speed * (
                                            static_cast<float>(this->window_height) / 2 - y_position));
        this->set_pitch(static_cast<float>(remainder(temp_pitch, (2.0f * std::numbers::pi))));
    }

    float Universe::get_azimuth() const
    {
        const Camera* const camera = this->get_active_camera();

        if (camera == nullptr) [[unlikely]]
        {
            throw std::runtime_error("ERROR: `Universe::get_azimuth`: `camera` is `nullptr`!");
        }

        return camera->get_azimuth();
    }

    Console* Universe::get_active_console() const
    {
        for (const Entity* const console : this->parent_of_consoles.child_pointer_vector)
        {
            if (console == this->active_console)
            {
                return this->active_console;
            }
        }

        return nullptr;
    }

    void Universe::set_active_console(Console* const console)
    {
        this->active_console = console;
    }

    input::InputMethod Universe::get_input_method() const
    {
        return this->parent_of_input_modes.get_input_method();
    }

    render::GraphicsApiBackend Universe::get_graphics_api_backend() const
    {
        return this->graphics_api_backend;
    }

    bool Universe::get_is_opengl_in_use() const
    {
        return this->graphics_api_backend == render::GraphicsApiBackend::OPENGL;
    }

    bool Universe::get_is_vulkan_in_use() const
    {
        return this->graphics_api_backend == render::GraphicsApiBackend::VULKAN;
    }

    bool Universe::get_is_software_rendering_in_use() const
    {
        return this->graphics_api_backend == render::GraphicsApiBackend::SOFTWARE;
    }

    bool Universe::get_is_headless() const
    {
        return this->graphics_api_backend == render::GraphicsApiBackend::HEADLESS;
    }

    bool Universe::get_is_silent() const
    {
        return this->is_silent;
    }

    bool Universe::get_is_physical() const
    {
        return this->is_physical;
    }

    std::size_t Universe::get_number_of_ecosystems() const
    {
        return this->parent_of_ecosystems.get_number_of_children();
    }

    std::size_t Universe::get_number_of_scenes() const
    {
        return this->parent_of_scenes.get_number_of_children();
    }

    Scene* Universe::get_active_scene() const
    {
        return this->active_scene;
    }

    std::string_view Universe::get_type() const
    {
        return "yli::ontology::Universe*";
    }

    Entity* Universe::get_parent() const
    {
        // `Universe` has no parent.
        return nullptr;
    }

    GenericParentModule& Universe::get_parent_of_ecosystems()
    {
        return this->parent_of_ecosystems;
    }

    Scene* Universe::get_scene() const
    {
        // `Universe` does not belong in any `Scene`.
        return nullptr;
    }

    std::size_t Universe::get_number_of_children() const
    {
        return this->parent_of_callback_engines.get_number_of_children() +
               this->parent_of_ecosystems.get_number_of_children() +
               this->parent_of_scenes.get_number_of_children() +
               this->parent_of_audio_tracks.get_number_of_children() +
               this->parent_of_font_2ds.get_number_of_children() +
               this->parent_of_input_modes.get_number_of_children() +
               this->parent_of_consoles.get_number_of_children();
    }

    std::size_t Universe::get_number_of_descendants() const
    {
        return ontology::get_number_of_descendants(this->parent_of_callback_engines.child_pointer_vector) +
               ontology::get_number_of_descendants(this->parent_of_ecosystems.child_pointer_vector) +
               ontology::get_number_of_descendants(this->parent_of_scenes.child_pointer_vector) +
               ontology::get_number_of_descendants(this->parent_of_audio_tracks.child_pointer_vector) +
               ontology::get_number_of_descendants(this->parent_of_font_2ds.child_pointer_vector) +
               ontology::get_number_of_descendants(this->parent_of_input_modes.child_pointer_vector) +
               ontology::get_number_of_descendants(this->parent_of_consoles.child_pointer_vector);
    }

    std::optional<SDL_DisplayMode> Universe::get_preferred_display_mode() const
    {
        std::optional<std::size_t> preferred_display_mode_i = std::nullopt;

        std::size_t max_resolution = 0;

        for (std::size_t i = 0; i < this->display_modes.size(); i++)
        {
            const SDL_DisplayMode current_display_mode = this->display_modes.at(i);
            std::cout << "Display mode:  " << i << "\n";
            std::cout << "Width:         " << current_display_mode.w << "\n";
            std::cout << "Height:        " << current_display_mode.h << "\n";
            std::cout << "Pixel density: " << current_display_mode.pixel_density << "\n";

            if (current_display_mode.w <= 0 || current_display_mode.h <= 0 || current_display_mode.pixel_density <=
                0.0f)
            {
                continue;
            }

            const auto resolution = static_cast<std::size_t>(current_display_mode.pixel_density * static_cast<float>(current_display_mode.w) *
                                           (current_display_mode.pixel_density * static_cast<float>(current_display_mode.h)));
            std::cout << "Resolution:    " << resolution << "\n";

            if ((!preferred_display_mode_i.has_value()) || resolution > max_resolution)
            {
                preferred_display_mode_i = i;
                max_resolution = resolution;
            }
        }

        if (preferred_display_mode_i.has_value()) [[likely]]
        {
            std::cout << "Preferred display mode: " << preferred_display_mode_i.value() << "\n";
            return this->display_modes.at(preferred_display_mode_i.value());
        }

        std::cerr << "ERROR: `Universe::get_preferred_display_mode`: no preferred display mode found!\n";
        return std::nullopt;
    }

    [[nodiscard]] bool Universe::create_window()
    {
        if (!this->display_mode)
        {
            return false;
        }

        // Create the window only when OpenGL or Vulkan is in use.
        if (this->get_is_opengl_in_use() || this->get_is_vulkan_in_use()) [[likely]]
        {
            SDL_WindowFlags flags = 0;

            if (this->is_fullscreen)
            {
                flags |= SDL_WINDOW_FULLSCREEN;
            }

            if (this->get_is_opengl_in_use()) [[likely]]
            {
                // Create a window.
                this->window = sdl::create_window(
                    this->display_mode->displayID,
                    static_cast<int>(this->display_mode->pixel_density * static_cast<float>(this->window_width)),
                    static_cast<int>(this->display_mode->pixel_density * static_cast<float>(this->window_height)),
                    this->window_title.c_str(),
                    flags | SDL_WINDOW_OPENGL);
            }
            else if (this->get_is_vulkan_in_use())
            {
                // Create a window.
                this->window = sdl::create_window(
                    this->display_mode->displayID,
                    static_cast<int>(this->display_mode->pixel_density * static_cast<float>(this->window_width)),
                    static_cast<int>(this->display_mode->pixel_density * static_cast<float>(this->window_height)),
                    this->window_title.c_str(),
                    flags | SDL_WINDOW_VULKAN);
            }

            if (this->window == nullptr) [[unlikely]]
            {
                std::cerr << "ERROR: `Universe::create_window`: SDL Window could not be created!\n";
                return false;
            }

            std::cout << "SDL Window created successfully.\n";
        }

        return true;
    }

    [[nodiscard]] bool Universe::set_window_position() const
    {
        if (sdl::set_window_position(this->window))
        {
            std::cout << "SDL Window positioned successfully.\n";
            return true;
        }

        std::cerr << "ERROR: `Universe::set_window_position`: setting SDL Window position failed!\n";
        return false;
    }

    [[nodiscard]] bool Universe::setup_context() const
    {
        // Set up graphics context only when OpenGL or Vulkan is in use.
        if (this->get_is_opengl_in_use() || this->get_is_vulkan_in_use()) [[likely]]
        {
            if (!this->get_render_system().setup_context(this->window)) [[unlikely]]
            {
                // Setting up context failed.
                return false;
            }

            return true;
        }

        // No need to set up context.
        return true;
    }

    [[nodiscard]] bool Universe::create_window_and_setup_context()
    {
        // Create window and setup graphics context only when OpenGL or Vulkan is in use.
        if (this->get_is_opengl_in_use() || this->get_is_vulkan_in_use()) [[likely]]
        {
            if (!this->create_window()) [[unlikely]]
            {
                return false;
            }

            if (this->is_fullscreen && !this->set_window_position())
            {
                return false;
            }

            if (this->setup_context()) [[likely]]
            {
                return true;
            }

            return false;
        }

        // No need to create a window or to set up a context.
        return true;
    }

    void Universe::set_swap_interval(const std::int32_t interval)
    {
        if (!sdl::set_swap_interval(interval)) [[unlikely]]
        {
            std::cerr << "ERROR: `Universe::set_swap_interval`: setting swap interval failed!\n";
        }
    }

    void Universe::restore_onscreen_rendering() const
    {
        // Bind the default framebuffer for on-screen rendering.
        opengl::bind_gl_framebuffer(0);

        // Set background color for the default framebuffer.
        this->set_opengl_background_color();

        // Clear the default framebuffer.
        glClear(GL_COLOR_BUFFER_BIT);

        // Adjust viewport for the default framebuffer.
        this->adjust_opengl_viewport();
    }

    void Universe::set_opengl_background_color() const
    {
        opengl::set_background_color(
            this->background_red,
            this->background_green,
            this->background_blue,
            this->background_alpha);
    }

    void Universe::adjust_opengl_viewport() const
    {
        if (this->window_width <= std::numeric_limits<GLsizei>::max() &&
            this->window_height <= std::numeric_limits<GLsizei>::max()) [[likely]]
        {
            glViewport(0,
                       0,
                       static_cast<GLsizei>(this->display_mode->pixel_density * static_cast<float>(this->window_width)),
                       static_cast<GLsizei>(this->display_mode->pixel_density * static_cast<float>(this->
                                                window_height)));
        }
    }

    bool Universe::get_is_exit_requested() const
    {
        return this->is_exit_requested;
    }

    SDL_Window* Universe::get_window() const
    {
        return this->window;
    }

    std::uint32_t Universe::get_window_width() const
    {
        return this->window_width;
    }

    std::uint32_t Universe::get_window_height() const
    {
        return this->window_height;
    }

    std::uint32_t Universe::get_text_size() const
    {
        return this->text_size;
    }

    std::uint32_t Universe::get_font_size() const
    {
        return this->font_size;
    }

    double Universe::compute_delta_time()
    {
        // `std::numeric_limits<std::size_t>::max()` means that `last_time_before_reading_keyboard` is not defined.
        if (this->last_time_before_reading_keyboard == std::numeric_limits<std::uint32_t>::max()) [[unlikely]]
        {
            // `SDL_GetTicks()` is called here only once, the first time this function is called.
            this->last_time_before_reading_keyboard = SDL_GetTicks();
        }

        this->current_time_before_reading_keyboard = SDL_GetTicks();

        this->delta_time = current_time_before_reading_keyboard - last_time_before_reading_keyboard;
        return this->delta_time;
    }

    double Universe::get_delta_time() const
    {
        return this->delta_time;
    }

    void Universe::finalize_delta_time_loop()
    {
        this->last_time_before_reading_keyboard = this->current_time_before_reading_keyboard;
    }

    std::uint32_t Universe::get_max_fps() const
    {
        return this->max_fps;
    }

    double Universe::get_last_time_to_display_fps() const
    {
        return this->last_time_to_display_fps;
    }

    double Universe::get_last_time_for_display_sync() const
    {
        return this->last_time_for_display_sync;
    }

    std::int32_t Universe::get_number_of_frames() const
    {
        return this->number_of_frames;
    }

    void Universe::increment_last_time_to_display_fps()
    {
        this->last_time_to_display_fps += 1.0;
    }

    void Universe::update_last_time_for_display_sync()
    {
        this->last_time_for_display_sync = time::get_time();
    }

    void Universe::increment_number_of_frames()
    {
        this->number_of_frames++;
    }

    void Universe::reset_number_of_frames()
    {
        this->number_of_frames = 0;
    }

    std::string Universe::eval_string(const std::string& /* my_string */)
    {
        return "TODO: eval";
    }

    event::EventSystem& Universe::get_event_system() const
    {
        if (event::EventSystem* const event_system = this->application.get_event_system(); event_system != nullptr) [[
            likely]]
        {
            return event_system->get();
        }

        throw std::runtime_error("ERROR: `Universe::get_event_system`: `event_system` is `nullptr`!");
    }

    input::InputSystem& Universe::get_input_system() const
    {
        if (input::InputSystem* const input_system = this->application.get_input_system(); input_system != nullptr) [[
            likely]]
        {
            return input_system->get();
        }

        throw std::runtime_error("ERROR: `Universe::get_input_system`: `input_system` is `nullptr`!");
    }

    render::RenderSystem& Universe::get_render_system() const
    {
        if (this->render_system == nullptr) [[unlikely]]
        {
            throw std::runtime_error("ERROR: `Universe::get_render_system`: `this->render_system` is `nullptr`!");
        }

        return *this->render_system;
    }

    audio::AudioSystem* Universe::get_audio_system() const
    {
        if (audio::AudioSystem* const audio_system = this->application.get_audio_system(); audio_system != nullptr) [[
            likely]]
        {
            return audio_system;
        }

        return nullptr;
    }

    const glm::mat4& Universe::get_projection_matrix() const
    {
        const Camera* const camera = this->get_active_camera();

        if (camera == nullptr) [[unlikely]]
        {
            throw std::runtime_error("ERROR: `Universe::get_projection_matrix`: `camera` is `nullptr`!");
        }

        return camera->get_projection_matrix();
    }

    void Universe::set_projection_matrix(const glm::mat4& projection_matrix) const
    {
        Camera* const camera = this->get_active_camera();

        if (camera == nullptr) [[unlikely]]
        {
            throw std::runtime_error("ERROR: `Universe::set_projection_matrix`: `camera` is `nullptr`!");
        }

        camera->set_projection_matrix(projection_matrix);
    }

    const glm::mat4& Universe::get_view_matrix() const
    {
        const Camera* const camera = this->get_active_camera();

        if (camera == nullptr) [[unlikely]]
        {
            throw std::runtime_error("ERROR: `Universe::get_view_matrix`: `camera` is `nullptr`!");
        }

        return camera->get_view_matrix();
    }

    void Universe::set_view_matrix(glm::mat4&& view_matrix) const
    {
        Camera* const camera = this->get_active_camera();

        if (camera == nullptr) [[unlikely]]
        {
            throw std::runtime_error("ERROR: `Universe::set_view_matrix`: `camera` is `nullptr`!");
        }

        camera->set_view_matrix(view_matrix);
    }

    float Universe::get_aspect_ratio() const
    {
        return this->aspect_ratio;
    }

    float Universe::get_initial_fov() const
    {
        return this->initial_fov;
    }

    void Universe::create_should_render_variable()
    {
        // Set the value of `should_render` here because it can't be done in `Entity` constructor.
        this->should_render = !this->get_is_headless();

        // Create `Variable` `should_render` here because it can't be done in `Entity` constructor.
        VariableStruct should_render_variable_struct(*this, this);
        should_render_variable_struct.is_variable_of_universe = true;
        should_render_variable_struct.local_name = "should_render";
        should_render_variable_struct.activate_callback = &activate_should_render;
        should_render_variable_struct.read_callback = &read_should_render;
        should_render_variable_struct.should_call_activate_callback_now = true;
        std::cout << "Executing `this->create_variable(should_render_variable_struct);` ...\n";
        this->create_variable(should_render_variable_struct, data::AnyValue(this->should_render));
    }
}
