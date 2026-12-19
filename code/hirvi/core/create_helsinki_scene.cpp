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

#include "create_helsinki_scene.hpp"
#include "hirvi_core.hpp"
#include "code/hirvi/ontology/sphere_shape.hpp"
#include "code/hirvi/ontology/hirvi_scene.hpp"
#include "code/hirvi/ontology/police_control_center.hpp"
#include "code/hirvi/ontology/cat.hpp"
#include "code/hirvi/ontology/elk.hpp"
#include "code/hirvi/ontology/police_bear.hpp"
#include "code/hirvi/ontology/police_car.hpp"
#include "code/hirvi/ontology/rigid_body_module_struct.hpp"
#include "code/hirvi/ontology/hirvi_scene_struct.hpp"
#include "code/hirvi/ontology/police_control_center_struct.hpp"
#include "code/hirvi/ontology/cat_struct.hpp"
#include "code/hirvi/ontology/elk_struct.hpp"
#include "code/hirvi/ontology/police_bear_struct.hpp"
#include "code/hirvi/ontology/police_car_struct.hpp"
#include "code/hirvi/data/datatype.hpp"
#include "code/ylikuutio/snippets/movable_controller_snippets.hpp"
#include "code/ylikuutio/ontology/locomotion_module_struct.hpp"
#include "code/ylikuutio/ontology/universe.hpp"
#include "code/ylikuutio/ontology/callback_engine.hpp"
#include "code/ylikuutio/ontology/camera.hpp"
#include "code/ylikuutio/ontology/scene.hpp"
#include "code/ylikuutio/ontology/material.hpp"
#include "code/ylikuutio/ontology/species.hpp"
#include "code/ylikuutio/ontology/symbiosis.hpp"
#include "code/ylikuutio/ontology/cartesian_coordinates_module.hpp"
#include "code/ylikuutio/ontology/request.hpp"
#include "code/ylikuutio/ontology/texture_file_format.hpp"
#include "code/ylikuutio/ontology/pipeline_struct.hpp"
#include "code/ylikuutio/ontology/material_struct.hpp"
#include "code/ylikuutio/ontology/species_struct.hpp"
#include "code/ylikuutio/ontology/object_struct.hpp"
#include "code/ylikuutio/ontology/camera_struct.hpp"
#include "code/ylikuutio/ontology/movable_controller_struct.hpp"
#include "code/ylikuutio/physics/layers.hpp"

#include "Jolt/Jolt.h"
#include "Jolt/Math/Real.h"
#include "Jolt/Math/Quat.h"
#include "Jolt/Physics/Body/MotionType.h"
#include "Jolt/Physics/Collision/Shape/SphereShape.h"

// Include GLM
#ifndef __GLM_GLM_HPP_INCLUDED
#define __GLM_GLM_HPP_INCLUDED
#include <glm/glm.hpp> // glm
#endif

// Include standard headers
#include <iostream>   // std::cout, std::cerr
#include <numbers>    // std::numbers::pi

namespace yli::ontology
{
    class Entity;
    class AbstractMovable;
}

namespace hirvi::core
{
    using namespace yli::ontology;

    [[nodiscard]] bool create_helsinki_scene(HirviCore& hirvi_core)
    {
        // Helsinki `Scene` begins here.

        std::cout << "Creating Entity* helsinki_scene_entity ...\n";
        ontology::PoliceControlCenterStruct helsinki_non_emancipated_control_center_struct;
        helsinki_non_emancipated_control_center_struct.global_name = "helsinki_non_emancipated_control_center";
        helsinki_non_emancipated_control_center_struct.local_name = "non_emancipated_control_center";
        ontology::PoliceControlCenterStruct helsinki_emancipated_control_center_struct;
        helsinki_emancipated_control_center_struct.global_name = "helsinki_emancipated_control_center";
        helsinki_emancipated_control_center_struct.local_name = "emancipated_control_center";
        ontology::HirviSceneStruct scene_struct;
        scene_struct.global_name = "helsinki_scene";
        scene_struct.light_position = { 0.0f, -100000.0f, 100000.0f, 1.0f };
        scene_struct.water_level = 0.9f;
        scene_struct.police_control_center_structs = {
            helsinki_non_emancipated_control_center_struct, helsinki_emancipated_control_center_struct
        };
        std::cout << "Creating Scene* helsinki_scene ...\n";
        auto* const helsinki_scene = hirvi_core.entity_factory.create_scene_derivative<
            ontology::HirviScene,
            HirviSceneMemoryAllocator,
            ontology::HirviSceneStruct>(
            data::HIRVI_SCENE,
            scene_struct,
            hirvi_core);

        if (helsinki_scene == nullptr)
        {
            std::cerr << "Failed to create HirviScene.\n";
            return false;
        }

        helsinki_scene->set_turbo_factor(5.0f);
        helsinki_scene->set_twin_turbo_factor(100.0f);

        const auto helsinki_non_emancipated_control_center = dynamic_cast<ontology::PoliceControlCenter*>(
            helsinki_scene->get_entity("non_emancipated_control_center"));
        if (helsinki_non_emancipated_control_center == nullptr)
        {
            std::cerr << "Failed to create PoliceControlCenter.\n";
            return false;
        }

        const auto helsinki_emancipated_control_center = dynamic_cast<ontology::PoliceControlCenter*>(
            helsinki_scene->get_entity("emancipated_control_center"));
        if (helsinki_emancipated_control_center == nullptr)
        {
            std::cerr << "Failed to create PoliceControlCenter.\n";
            return false;
        }

        // Create the `CallbackEngine`s for the `MovableController`s.
        CallbackEngineStruct rest_callback_engine_struct;
        rest_callback_engine_struct.global_name = "rest_callback_engine";
        auto rest_callback_engine = hirvi_core.entity_factory.create_callback_engine(rest_callback_engine_struct);
        rest_callback_engine->create_callback_object(&yli::snippets::rest);

        CallbackEngineStruct go_east_callback_engine_struct;
        go_east_callback_engine_struct.global_name = "go_east_callback_engine";
        auto go_east_callback_engine = hirvi_core.entity_factory.create_callback_engine(go_east_callback_engine_struct);
        go_east_callback_engine->create_callback_object(&yli::snippets::go_east);

        CallbackEngineStruct go_west_callback_engine_struct;
        go_west_callback_engine_struct.global_name = "go_west_callback_engine";
        auto go_west_callback_engine = hirvi_core.entity_factory.create_callback_engine(go_west_callback_engine_struct);
        go_west_callback_engine->create_callback_object(&yli::snippets::go_west);

        CallbackEngineStruct go_north_callback_engine_struct;
        go_north_callback_engine_struct.global_name = "go_north_callback_engine";
        auto go_north_callback_engine = hirvi_core.entity_factory.create_callback_engine(
            go_north_callback_engine_struct);
        go_north_callback_engine->create_callback_object(&yli::snippets::go_north);

        CallbackEngineStruct go_south_callback_engine_struct;
        go_south_callback_engine_struct.global_name = "go_south_callback_engine";
        auto go_south_callback_engine = hirvi_core.entity_factory.create_callback_engine(
            go_south_callback_engine_struct);
        go_south_callback_engine->create_callback_object(&yli::snippets::go_south);

        CallbackEngineStruct orient_to_east_callback_engine_struct;
        orient_to_east_callback_engine_struct.global_name = "orient_to_east_callback_engine";
        auto orient_to_east_callback_engine = hirvi_core.entity_factory.create_callback_engine(
            orient_to_east_callback_engine_struct);
        orient_to_east_callback_engine->create_callback_object(&yli::snippets::orient_to_east);

        CallbackEngineStruct orient_to_west_callback_engine_struct;
        orient_to_west_callback_engine_struct.global_name = "orient_to_west_callback_engine";
        auto orient_to_west_callback_engine = hirvi_core.entity_factory.create_callback_engine(
            orient_to_west_callback_engine_struct);
        orient_to_west_callback_engine->create_callback_object(&yli::snippets::orient_to_west);

        CallbackEngineStruct orient_to_north_callback_engine_struct;
        orient_to_north_callback_engine_struct.global_name = "orient_to_north_callback_engine";
        auto orient_to_north_callback_engine = hirvi_core.entity_factory.create_callback_engine(
            orient_to_north_callback_engine_struct);
        orient_to_north_callback_engine->create_callback_object(&yli::snippets::orient_to_north);

        CallbackEngineStruct orient_to_south_callback_engine_struct;
        orient_to_south_callback_engine_struct.global_name = "orient_to_south_callback_engine";
        auto orient_to_south_callback_engine = hirvi_core.entity_factory.create_callback_engine(
            orient_to_south_callback_engine_struct);
        orient_to_south_callback_engine->create_callback_object(&yli::snippets::orient_to_south);

        CallbackEngineStruct orient_and_go_east_callback_engine_struct;
        orient_and_go_east_callback_engine_struct.global_name = "orient_and_go_east_callback_engine";
        auto orient_and_go_east_callback_engine = hirvi_core.entity_factory.create_callback_engine(
            orient_and_go_east_callback_engine_struct);
        orient_and_go_east_callback_engine->create_callback_object(&yli::snippets::orient_and_go_east);

        CallbackEngineStruct orient_and_go_west_callback_engine_struct;
        orient_and_go_west_callback_engine_struct.global_name = "orient_and_go_west_callback_engine";
        auto orient_and_go_west_callback_engine = hirvi_core.entity_factory.create_callback_engine(
            orient_and_go_west_callback_engine_struct);
        orient_and_go_west_callback_engine->create_callback_object(&yli::snippets::orient_and_go_west);

        CallbackEngineStruct orient_and_go_north_callback_engine_struct;
        orient_and_go_north_callback_engine_struct.global_name = "orient_and_go_north_callback_engine";
        auto orient_and_go_north_callback_engine = hirvi_core.entity_factory.create_callback_engine(
            orient_and_go_north_callback_engine_struct);
        orient_and_go_north_callback_engine->create_callback_object(&yli::snippets::orient_and_go_north);

        CallbackEngineStruct orient_and_go_south_callback_engine_struct;
        orient_and_go_south_callback_engine_struct.global_name = "orient_and_go_south_callback_engine";
        auto orient_and_go_south_callback_engine = hirvi_core.entity_factory.create_callback_engine(
            orient_and_go_south_callback_engine_struct);
        orient_and_go_south_callback_engine->create_callback_object(&yli::snippets::orient_and_go_south);

        CallbackEngineStruct rotate_clockwise_callback_engine_struct;
        rotate_clockwise_callback_engine_struct.global_name = "rotate_clockwise_callback_engine";
        auto rotate_clockwise_callback_engine = hirvi_core.entity_factory.create_callback_engine(
            rotate_clockwise_callback_engine_struct);
        rotate_clockwise_callback_engine->create_callback_object(&yli::snippets::rotate_clockwise);

        CallbackEngineStruct rotate_counterclockwise_callback_engine_struct;
        rotate_counterclockwise_callback_engine_struct.global_name = "rotate_counterclockwise_callback_engine";
        auto rotate_counterclockwise_callback_engine = hirvi_core.entity_factory.create_callback_engine(
            rotate_counterclockwise_callback_engine_struct);
        rotate_counterclockwise_callback_engine->create_callback_object(&yli::snippets::rotate_counterclockwise);

        // Create the `MovableController`s.

        // `rest_movable_controller`.
        MovableControllerStruct rest_movable_controller_struct {
            Request<Scene>("helsinki_scene"), Request<CallbackEngine>("rest_callback_engine")
        };
        rest_movable_controller_struct.global_name = "rest_movable_controller";
        rest_movable_controller_struct.local_name = "rest";
        std::cout << "Creating MovableController* rest_movable_controller ...\n";
        MovableController* const rest_movable_controller = hirvi_core.entity_factory.create_movable_controller(
            rest_movable_controller_struct);

        if (rest_movable_controller == nullptr)
        {
            std::cerr << "Failed to create MovableController.\n";
            return false;
        }

        // `go_east_movable_controller`.
        MovableControllerStruct go_east_movable_controller_struct {
            Request<Scene>("helsinki_scene"), Request<CallbackEngine>("go_east_callback_engine")
        };
        go_east_movable_controller_struct.global_name = "go_east_movable_controller";
        go_east_movable_controller_struct.local_name = "go_east";
        std::cout << "Creating MovableController* go_east_movable_controller ...\n";
        if (hirvi_core.entity_factory.create_movable_controller(go_east_movable_controller_struct) == nullptr)
        {
            std::cerr << "Failed to create MovableController.\n";
            return false;
        }

        // `go_west_movable_controller`.
        MovableControllerStruct go_west_movable_controller_struct {
            Request<Scene>("helsinki_scene"), Request<CallbackEngine>("go_west_callback_engine")
        };
        go_west_movable_controller_struct.global_name = "go_west_movable_controller";
        go_west_movable_controller_struct.local_name = "go_west";
        std::cout << "Creating MovableController* go_west_movable_controller ...\n";
        if (hirvi_core.entity_factory.create_movable_controller(go_west_movable_controller_struct) == nullptr)
        {
            std::cerr << "Failed to create MovableController.\n";
            return false;
        }

        // `go_north_movable_controller`.
        MovableControllerStruct go_north_movable_controller_struct {
            Request<Scene>("helsinki_scene"), Request<CallbackEngine>("go_north_callback_engine")
        };
        go_north_movable_controller_struct.global_name = "go_north_movable_controller";
        go_north_movable_controller_struct.local_name = "go_north";
        std::cout << "Creating MovableController* go_north_movable_controller ...\n";
        if (hirvi_core.entity_factory.create_movable_controller(go_north_movable_controller_struct) == nullptr)
        {
            std::cerr << "Failed to create MovableController.\n";
            return false;
        }

        // `go_south_movable_controller`.
        MovableControllerStruct go_south_movable_controller_struct {
            Request<Scene>("helsinki_scene"), Request<CallbackEngine>("go_south_callback_engine")
        };
        go_south_movable_controller_struct.global_name = "go_south_movable_controller";
        go_south_movable_controller_struct.local_name = "go_south";
        std::cout << "Creating MovableController* go_south_movable_controller ...\n";
        if (hirvi_core.entity_factory.create_movable_controller(go_south_movable_controller_struct) == nullptr)
        {
            std::cerr << "Failed to create MovableController.\n";
            return false;
        }

        // `orient_to_east_movable_controller`.
        MovableControllerStruct orient_to_east_movable_controller_struct {
            Request<Scene>("helsinki_scene"), Request<CallbackEngine>("orient_to_east_callback_engine")
        };
        orient_to_east_movable_controller_struct.global_name = "orient_to_east_movable_controller";
        orient_to_east_movable_controller_struct.local_name = "orient_to_east";
        std::cout << "Creating MovableController* orient_to_east_movable_controller ...\n";
        if (hirvi_core.entity_factory.create_movable_controller(orient_to_east_movable_controller_struct) == nullptr)
        {
            std::cerr << "Failed to create MovableController.\n";
            return false;
        }

        // `orient_to_west_movable_controller`.
        MovableControllerStruct orient_to_west_movable_controller_struct {
            Request<Scene>("helsinki_scene"), Request<CallbackEngine>("orient_to_west_callback_engine")
        };
        orient_to_west_movable_controller_struct.global_name = "orient_to_west_movable_controller";
        orient_to_west_movable_controller_struct.local_name = "orient_to_west";
        std::cout << "Creating MovableController* orient_to_west_movable_controller ...\n";
        if (hirvi_core.entity_factory.create_movable_controller(orient_to_west_movable_controller_struct) == nullptr)
        {
            std::cerr << "Failed to create MovableController.\n";
            return false;
        }

        // `orient_to_north_movable_controller`.
        MovableControllerStruct orient_to_north_movable_controller_struct {
            Request<Scene>("helsinki_scene"), Request<CallbackEngine>("orient_to_north_callback_engine")
        };
        orient_to_north_movable_controller_struct.global_name = "orient_to_north_movable_controller";
        orient_to_north_movable_controller_struct.local_name = "orient_to_north";
        std::cout << "Creating MovableController* orient_to_north_movable_controller ...\n";
        if (hirvi_core.entity_factory.create_movable_controller(orient_to_north_movable_controller_struct) == nullptr)
        {
            std::cerr << "Failed to create MovableController.\n";
            return false;
        }

        // `orient_to_south_movable_controller`.
        MovableControllerStruct orient_to_south_movable_controller_struct {
            Request<Scene>("helsinki_scene"), Request<CallbackEngine>("orient_to_south_callback_engine")
        };
        orient_to_south_movable_controller_struct.global_name = "orient_to_south_movable_controller";
        orient_to_south_movable_controller_struct.local_name = "orient_to_south";
        std::cout << "Creating MovableController* orient_to_south_movable_controller ...\n";
        if (hirvi_core.entity_factory.create_movable_controller(orient_to_south_movable_controller_struct) == nullptr)
        {
            std::cerr << "Failed to create MovableController.\n";
            return false;
        }

        // `rotate_clockwise_movable_controller`.
        MovableControllerStruct rotate_clockwise_movable_controller_struct {
            Request<Scene>("helsinki_scene"), Request<CallbackEngine>("rotate_clockwise_callback_engine")
        };
        rotate_clockwise_movable_controller_struct.global_name = "rotate_clockwise_movable_controller";
        rotate_clockwise_movable_controller_struct.local_name = "rotate_clockwise";
        std::cout << "Creating MovableController* rotate_clockwise_movable_controller ...\n";
        if (hirvi_core.entity_factory.create_movable_controller(rotate_clockwise_movable_controller_struct) == nullptr)
        {
            std::cerr << "Failed to create MovableController.\n";
            return false;
        }

        // `orient_and_go_east_movable_controller`.
        MovableControllerStruct orient_and_go_east_movable_controller_struct {
            Request<Scene>("helsinki_scene"), Request<CallbackEngine>("orient_and_go_east_callback_engine")
        };
        orient_and_go_east_movable_controller_struct.global_name = "orient_and_go_east_movable_controller";
        orient_and_go_east_movable_controller_struct.local_name = "orient_and_go_east";
        std::cout << "Creating MovableController* orient_and_go_east_movable_controller ...\n";
        if (hirvi_core.entity_factory.create_movable_controller(orient_and_go_east_movable_controller_struct) ==
            nullptr)
        {
            std::cerr << "Failed to create MovableController.\n";
            return false;
        }

        // `orient_and_go_west_movable_controller`.
        MovableControllerStruct orient_and_go_west_movable_controller_struct {
            Request<Scene>("helsinki_scene"), Request<CallbackEngine>("orient_and_go_west_callback_engine")
        };
        orient_and_go_west_movable_controller_struct.global_name = "orient_and_go_west_movable_controller";
        orient_and_go_west_movable_controller_struct.local_name = "orient_and_go_west";
        std::cout << "Creating MovableController* orient_and_go_west_movable_controller ...\n";
        if (hirvi_core.entity_factory.create_movable_controller(orient_and_go_west_movable_controller_struct) ==
            nullptr)
        {
            std::cerr << "Failed to create MovableController.\n";
            return false;
        }

        // `orient_and_go_north_movable_controller`.
        MovableControllerStruct orient_and_go_north_movable_controller_struct {
            Request<Scene>("helsinki_scene"), Request<CallbackEngine>("orient_and_go_north_callback_engine")
        };
        orient_and_go_north_movable_controller_struct.global_name = "orient_and_go_north_movable_controller";
        orient_and_go_north_movable_controller_struct.local_name = "orient_and_go_north";
        std::cout << "Creating MovableController* orient_and_go_north_movable_controller ...\n";
        if (hirvi_core.entity_factory.create_movable_controller(orient_and_go_north_movable_controller_struct) ==
            nullptr)
        {
            std::cerr << "Failed to create MovableController.\n";
            return false;
        }

        // `orient_and_go_south_movable_controller`.
        MovableControllerStruct orient_and_go_south_movable_controller_struct {
            Request<Scene>("helsinki_scene"), Request<CallbackEngine>("orient_and_go_south_callback_engine")
        };
        orient_and_go_south_movable_controller_struct.global_name = "orient_and_go_south_movable_controller";
        orient_and_go_south_movable_controller_struct.local_name = "orient_and_go_south";
        std::cout << "Creating MovableController* orient_and_go_south_movable_controller ...\n";
        if (hirvi_core.entity_factory.create_movable_controller(orient_and_go_south_movable_controller_struct) ==
            nullptr)
        {
            std::cerr << "Failed to create MovableController.\n";
            return false;
        }

        // `rotate_counterclockwise_movable_controller`.
        MovableControllerStruct rotate_counterclockwise_movable_controller_struct {
            Request<Scene>("helsinki_scene"), Request<CallbackEngine>("rotate_counterclockwise_callback_engine")
        };
        rotate_counterclockwise_movable_controller_struct.global_name = "rotate_counterclockwise_movable_controller";
        rotate_counterclockwise_movable_controller_struct.local_name = "rotate_counterclockwise";
        std::cout << "Creating MovableController* rotate_counterclockwise_movable_controller ...\n";
        if (hirvi_core.entity_factory.create_movable_controller(rotate_counterclockwise_movable_controller_struct) ==
            nullptr)
        {
            std::cerr << "Failed to create MovableController.\n";
            return false;
        }

        // Create the pipeline, store it in `helsinki_pipeline`.
        PipelineStruct helsinki_pipeline_struct { Request<Scene>("helsinki_scene") };
        helsinki_pipeline_struct.global_name = "helsinki_pipeline";
        helsinki_pipeline_struct.local_name = "helsinki_regular_pipeline";
        helsinki_pipeline_struct.vertex_shader = "standard_shading.vert";
        helsinki_pipeline_struct.fragment_shader = "standard_shading.frag";

        std::cout << "Creating Pipeline* helsinki_pipeline ...\n";
        Pipeline* const helsinki_pipeline = hirvi_core.entity_factory.create_pipeline(helsinki_pipeline_struct);

        if (helsinki_pipeline == nullptr)
        {
            std::cerr << "Failed to create Pipeline.\n";
            return false;
        }

        // Create the grayscale pipeline, store it in `helsinki_grayscale_pipeline`.
        PipelineStruct helsinki_grayscale_pipeline_struct { Request<Scene>("helsinki_scene") };
        helsinki_grayscale_pipeline_struct.global_name = "helsinki_grayscale_pipeline";
        helsinki_grayscale_pipeline_struct.local_name = "helsinki_grayscale_pipeline";
        helsinki_grayscale_pipeline_struct.vertex_shader = "standard_shading.vert";
        helsinki_grayscale_pipeline_struct.fragment_shader = "grayscale_standard_shading.frag";

        std::cout << "Creating Pipeline* helsinki_grayscale_pipeline ...\n";
        if (hirvi_core.entity_factory.create_pipeline(helsinki_grayscale_pipeline_struct) == nullptr)
        {
            std::cerr << "Failed to create Pipeline.\n";
            return false;
        }

        // Create the material, store it in `helsinki_grass_material`.
        MaterialStruct helsinki_grass_material_struct {
            Request<Scene>(helsinki_scene), Request(helsinki_pipeline), TextureFileFormat::PNG
        };
        helsinki_grass_material_struct.texture_filename = "GrassGreenTexture0002.png";

        std::cout << "Creating Material* helsinki_grass_material ...\n";
        Material* const helsinki_grass_material = hirvi_core.entity_factory.create_material(
            helsinki_grass_material_struct);

        if (helsinki_grass_material == nullptr)
        {
            std::cerr << "Failed to create grass Material.\n";
            return false;
        }

        helsinki_grass_material->set_global_name("helsinki_grass_material");

        // Create the material, store it in `orange_fur_material`.
        MaterialStruct orange_fur_material_struct {
            Request<Scene>(helsinki_scene), Request(helsinki_pipeline), TextureFileFormat::PNG
        };
        orange_fur_material_struct.texture_filename = "orange_fur_texture.png";

        std::cout << "Creating Material* orange_fur_material ...\n";
        Material* const orange_fur_material = hirvi_core.entity_factory.create_material(orange_fur_material_struct);

        if (orange_fur_material == nullptr)
        {
            std::cerr << "Failed to create pink geometric tiles Material.\n";
            return false;
        }

        orange_fur_material->set_global_name("helsinki_orange_fur_material");

        SpeciesStruct helsinki_terrain_species_struct {
            Request<Scene>(helsinki_scene), Request(helsinki_grass_material)
        };
        helsinki_terrain_species_struct.model_loader_struct.model_file_format = "ASCII_grid";
        helsinki_terrain_species_struct.model_loader_struct.model_filename = "L4133D.asc"; // Helsinki eastern downtown.
        helsinki_terrain_species_struct.model_loader_struct.x_step = 4;
        helsinki_terrain_species_struct.model_loader_struct.y_step = 4;
        std::cout << "Creating Species* helsinki_terrain_species ...\n";
        Species* const helsinki_terrain_species = hirvi_core.entity_factory.create_species(
            helsinki_terrain_species_struct);

        if (helsinki_terrain_species == nullptr)
        {
            std::cerr << "Failed to create Species.\n";
            return false;
        }

        helsinki_terrain_species->set_global_name("helsinki_terrain_species");

        // Create Helsinki eastern downtown terrain.
        ObjectStruct helsinki_struct { Request<Scene>(helsinki_scene) };
        helsinki_struct.species_master = Request(helsinki_terrain_species);
        helsinki_struct.cartesian_coordinates = CartesianCoordinatesModule(0.0f, 0.0f, 0.0f);
        hirvi_core.entity_factory.create_object(helsinki_struct);

        SpeciesStruct cat_species_struct { Request<Scene>(helsinki_scene), Request(orange_fur_material) };
        cat_species_struct.global_name = "cat_species";
        cat_species_struct.local_name = "cat";
        cat_species_struct.model_loader_struct.model_file_format = "fbx";
        cat_species_struct.model_loader_struct.model_filename = "cat.fbx";

        std::cout << "Creating Species* cat_species ...\n";
        Species* const cat_species = hirvi_core.entity_factory.create_species(cat_species_struct);

        if (cat_species == nullptr)
        {
            std::cerr << "Failed to create cat Species.\n";
            return false;
        }

        ontology::CatStruct cat1_object_struct {
            Request<Scene>("helsinki_scene"),
            Request(cat_species),
            Request<ontology::SphereShape>("sphere_half_meter_radius")
        };
        cat1_object_struct.global_name = "cat1";
        cat1_object_struct.local_name = "kissa1";
        cat1_object_struct.initial_rotate_vectors = { glm::vec3(0.0f, 0.0f, 1.0f) };
        cat1_object_struct.initial_rotate_angles = { 0.5f * static_cast<float>(std::numbers::pi) };
        cat1_object_struct.original_scale_vector = glm::vec3(10.0f, 10.0f, 10.0f);
        cat1_object_struct.cartesian_coordinates = CartesianCoordinatesModule(500.00f, -1000.00f, 100.00f);

        ontology::RigidBodyModuleStruct cat1_rigid_body_module_struct {
            Request<ontology::SphereShape>("sphere_half_meter_radius"),
            JPH::RVec3 {
                cat1_object_struct.cartesian_coordinates.get_x(),
                cat1_object_struct.cartesian_coordinates.get_y(),
                cat1_object_struct.cartesian_coordinates.get_z()
            },
            JPH::Quat::sIdentity(),
            JPH::EMotionType::Dynamic,
            yli::physics::layers::MOVING
        };

        LocomotionModuleStruct cat1_walk_struct(1.0f); // 3.6 km/h.
        LocomotionModuleStruct cat1_trot_struct(5.0f);
        LocomotionModuleStruct cat1_canter_struct(10.0f);
        LocomotionModuleStruct cat1_gallop_struct(12.5f); // 45 km/h.
        LocomotionModuleStruct cat1_climb_struct;

        if (hirvi_core.entity_factory.create_object_derivative_with_body<
                ontology::Cat,
                CatMemoryAllocator,
                ontology::SphereShape,
                ontology::HirviScene,
                ontology::CatStruct>(
                data::CAT,
                Request(helsinki_scene),
                cat1_object_struct,
                cat1_rigid_body_module_struct,
                cat1_walk_struct,
                cat1_trot_struct,
                cat1_canter_struct,
                cat1_gallop_struct,
                cat1_climb_struct) == nullptr)
        {
            std::cerr << "Failed to create cat1.\n";
            return false;
        }

        ontology::CatStruct cat2_object_struct {
            Request<Scene>("helsinki_scene"),
            Request(rest_movable_controller),
            Request(cat_species),
            Request<ontology::SphereShape>("sphere_half_meter_radius")
        };
        cat2_object_struct.global_name = "cat2";
        cat2_object_struct.local_name = "kissa2";
        cat2_object_struct.movable_controller_master = Request(rest_movable_controller);
        cat2_object_struct.initial_rotate_vectors = { glm::vec3(0.0f, 0.0f, 1.0f) };
        cat2_object_struct.initial_rotate_angles = { 0.5f * static_cast<float>(std::numbers::pi) };
        cat2_object_struct.original_scale_vector = glm::vec3(15.0f, 15.0f, 15.0f);
        cat2_object_struct.cartesian_coordinates = CartesianCoordinatesModule(700.00f, -1200.00f, 100.00f);

        ontology::RigidBodyModuleStruct cat2_rigid_body_module_struct {
            Request<ontology::SphereShape>("sphere_half_meter_radius"),
            JPH::RVec3 {
                cat2_object_struct.cartesian_coordinates.get_x(),
                cat2_object_struct.cartesian_coordinates.get_y(),
                cat2_object_struct.cartesian_coordinates.get_z()
            },
            JPH::Quat::sIdentity(),
            JPH::EMotionType::Dynamic,
            yli::physics::layers::MOVING
        };

        LocomotionModuleStruct cat2_walk_struct(1.0f); // 3.6 km/h.
        LocomotionModuleStruct cat2_trot_struct(5.0f);
        LocomotionModuleStruct cat2_canter_struct(10.0f);
        LocomotionModuleStruct cat2_gallop_struct(12.5f); // 45 km/h.
        LocomotionModuleStruct cat2_climb_struct;

        auto* const cat2 = hirvi_core.entity_factory.create_object_derivative_with_body<
            ontology::Cat,
            CatMemoryAllocator,
            ontology::SphereShape,
            ontology::HirviScene,
            ontology::CatStruct>(
            data::CAT,
            Request(helsinki_scene),
            cat2_object_struct,
            cat2_rigid_body_module_struct,
            cat2_walk_struct,
            cat2_trot_struct,
            cat2_canter_struct,
            cat2_gallop_struct,
            cat2_climb_struct
        );

        if (cat2 == nullptr)
        {
            std::cerr << "Failed to create cat2.\n";
            return false;
        }

        Entity* const elk_symbiosis_entity = hirvi_core.get_universe().get_entity(
            "elk_symbiosis");

        const auto elk_symbiosis = dynamic_cast<Symbiosis*>(elk_symbiosis_entity);

        if (elk_symbiosis == nullptr)
        {
            std::cerr << "Failed to create elk_symbiosis.\n";
            return false;
        }

        Symbiosis::create_ability(*elk_symbiosis, "walk");
        Symbiosis::create_ability(*elk_symbiosis, "trot");
        Symbiosis::create_ability(*elk_symbiosis, "canter");
        Symbiosis::create_ability(*elk_symbiosis, "gallop");

        ontology::ElkStruct elk_struct1 {
            Request<Scene>("helsinki_scene"),
            Request(rest_movable_controller),
            Request(elk_symbiosis),
            Request<ontology::SphereShape>("sphere_half_meter_radius")
        };
        elk_struct1.initial_rotate_vectors = { glm::vec3(0.0f, 0.0f, 1.0f) };
        elk_struct1.initial_rotate_angles = { static_cast<float>(0.5f * std::numbers::pi) };
        elk_struct1.original_scale_vector = glm::vec3(1.0f, 1.0f, 1.0f);
        elk_struct1.cartesian_coordinates = CartesianCoordinatesModule(
            105.00f, -255.00f, 35.00f);

        ontology::RigidBodyModuleStruct elk1_rigid_body_module_struct {
            Request<ontology::SphereShape>("sphere_half_meter_radius"),
            JPH::RVec3 {
                elk_struct1.cartesian_coordinates.get_x(),
                elk_struct1.cartesian_coordinates.get_y(),
                elk_struct1.cartesian_coordinates.get_z()
            },
            JPH::Quat::sIdentity(),
            JPH::EMotionType::Dynamic,
            yli::physics::layers::MOVING
        };

        LocomotionModuleStruct elk_walk_struct1;
        LocomotionModuleStruct elk_trot_struct1;
        LocomotionModuleStruct elk_canter_struct1;
        LocomotionModuleStruct elk_gallop_struct1;

        std::cout << "Creating hirvi::Elk* elk1 ...\n";
        auto* const elk1 = hirvi_core.entity_factory.create_holobiont_derivative_with_body<
            ontology::Elk,
            ElkMemoryAllocator,
            ontology::SphereShape,
            ontology::HirviScene,
            ontology::ElkStruct>(
            data::ELK,
            Request(helsinki_scene),
            elk_struct1,
            elk1_rigid_body_module_struct,
            elk_walk_struct1,
            elk_trot_struct1,
            elk_canter_struct1,
            elk_gallop_struct1);

        if (elk1 == nullptr)
        {
            std::cerr << "Failed to create elk1.\n";
            return false;
        }

        elk1->set_global_name("elk1");
        elk1->set_local_name("hirvi1");

        Entity* const police_bear_symbiosis_entity = hirvi_core.get_universe().get_entity(
            "police_bear_symbiosis");

        const auto police_bear_symbiosis = dynamic_cast<Symbiosis*>(police_bear_symbiosis_entity);

        if (police_bear_symbiosis == nullptr)
        {
            std::cerr << "Failed to create police_bear_symbiosis.\n";
            return false;
        }

        Symbiosis::create_ability(*police_bear_symbiosis, "walk");
        Symbiosis::create_ability(*police_bear_symbiosis, "trot");
        Symbiosis::create_ability(*police_bear_symbiosis, "canter");
        Symbiosis::create_ability(*police_bear_symbiosis, "gallop");

        ontology::PoliceBearStruct police_bear_struct1 {
            Request<Scene>("helsinki_scene"),
            Request(rest_movable_controller),
            Request(police_bear_symbiosis),
            Request<ontology::SphereShape>("sphere_half_meter_radius")
        };
        police_bear_struct1.initial_rotate_vectors = { glm::vec3(0.0f, 0.0f, 1.0f) };
        police_bear_struct1.initial_rotate_angles = { static_cast<float>(0.5f * std::numbers::pi) };
        police_bear_struct1.original_scale_vector = glm::vec3(1.0f, 1.0f, 1.0f);
        police_bear_struct1.cartesian_coordinates = CartesianCoordinatesModule(
            150.00f, -255.00f, 35.00f);

        ontology::RigidBodyModuleStruct police_bear1_rigid_body_module_struct {
            Request<ontology::SphereShape>("sphere_half_meter_radius"),
            JPH::RVec3 {
                police_bear_struct1.cartesian_coordinates.get_x(),
                police_bear_struct1.cartesian_coordinates.get_y(),
                police_bear_struct1.cartesian_coordinates.get_z()
            },
            JPH::Quat::sIdentity(),
            JPH::EMotionType::Dynamic,
            yli::physics::layers::MOVING
        };

        LocomotionModuleStruct police_bear_walk_struct1;
        LocomotionModuleStruct police_bear_trot_struct1;
        LocomotionModuleStruct police_bear_canter_struct1;
        LocomotionModuleStruct police_bear_gallop_struct1;

        std::cout << "Creating hirvi::PoliceBear* police_bear1 ...\n";
        auto* const police_bear1 = hirvi_core.entity_factory.create_holobiont_derivative_with_body<
            ontology::PoliceBear,
            PoliceBearMemoryAllocator,
            ontology::SphereShape,
            ontology::HirviScene,
            ontology::PoliceBearStruct>(
            data::POLICE_BEAR,
            Request(helsinki_scene),
            police_bear_struct1,
            helsinki_non_emancipated_control_center->get_generic_master_module<AbstractMovable>(),
            police_bear1_rigid_body_module_struct,
            police_bear_walk_struct1,
            police_bear_trot_struct1,
            police_bear_canter_struct1,
            police_bear_gallop_struct1);

        if (police_bear1 == nullptr)
        {
            std::cerr << "Failed to create police_bear1.\n";
            return false;
        }

        police_bear1->set_global_name("police_bear1");
        police_bear1->set_local_name("karhu1");

        Entity* const turbo_polizei_png_symbiosis_entity = hirvi_core.get_universe().get_entity(
            "turbo_polizei_png_symbiosis");

        const auto turbo_polizei_png_symbiosis = dynamic_cast<Symbiosis*>(turbo_polizei_png_symbiosis_entity);

        if (turbo_polizei_png_symbiosis == nullptr)
        {
            std::cerr << "Failed to create turbo_polizei_png_symbiosis.\n";
            return false;
        }

        Symbiosis::create_ability(*turbo_polizei_png_symbiosis, "drive-forward");
        Symbiosis::create_ability(*turbo_polizei_png_symbiosis, "drive-backward");
        Symbiosis::create_ability(*turbo_polizei_png_symbiosis, "steer");
        Symbiosis::create_ability(*turbo_polizei_png_symbiosis, "use-handbrake");
        Symbiosis::create_ability(*turbo_polizei_png_symbiosis, "tx-on-radio");

        ontology::PoliceCarStruct turbo_polizei_png_police_car_struct1 {
            Request<Scene>("helsinki_scene"),
            Request(rest_movable_controller),
            Request(turbo_polizei_png_symbiosis),
            Request<ontology::SphereShape>("sphere_half_meter_radius")
        };
        turbo_polizei_png_police_car_struct1.initial_rotate_vectors = { glm::vec3(0.0f, 0.0f, 1.0f) };
        turbo_polizei_png_police_car_struct1.initial_rotate_angles = { static_cast<float>(std::numbers::pi) };
        turbo_polizei_png_police_car_struct1.original_scale_vector = glm::vec3(1.0f, 1.0f, 1.0f);
        turbo_polizei_png_police_car_struct1.cartesian_coordinates = CartesianCoordinatesModule(
            85.00f, -160.00f, 30.00f);

        ontology::RigidBodyModuleStruct turbo_polizei1_rigid_body_module_struct {
            Request<ontology::SphereShape>("sphere_half_meter_radius"),
            JPH::RVec3 {
                turbo_polizei_png_police_car_struct1.cartesian_coordinates.get_x(),
                turbo_polizei_png_police_car_struct1.cartesian_coordinates.get_y(),
                turbo_polizei_png_police_car_struct1.cartesian_coordinates.get_z()
            },
            JPH::Quat::sIdentity(),
            JPH::EMotionType::Dynamic,
            yli::physics::layers::MOVING
        };

        LocomotionModuleStruct road_vehicle_struct1;

        std::cout << "Creating hirvi::PoliceCar* turbo_polizei_png1 ...\n";
        auto* const turbo_polizei_png1 = hirvi_core.entity_factory.create_holobiont_derivative_with_body<
            ontology::PoliceCar,
            PoliceCarMemoryAllocator,
            ontology::SphereShape,
            ontology::HirviScene,
            ontology::PoliceCarStruct>(
            data::POLICE_CAR,
            Request(helsinki_scene),
            turbo_polizei_png_police_car_struct1,
            helsinki_non_emancipated_control_center->get_generic_master_module<AbstractMovable>(),
            turbo_polizei1_rigid_body_module_struct,
            road_vehicle_struct1);

        if (turbo_polizei_png1 == nullptr)
        {
            std::cerr << "Failed to create turbo_polizei_png1.\n";
            return false;
        }

        turbo_polizei_png1->set_global_name("turbo_polizei_png1");
        turbo_polizei_png1->set_local_name("sinivuokko1");

        ontology::PoliceCarStruct turbo_polizei_png_police_car_struct2 {
            Request<Scene>("helsinki_scene"),
            Request(rest_movable_controller),
            Request(turbo_polizei_png_symbiosis),
            Request<ontology::SphereShape>("sphere_half_meter_radius")
        };
        turbo_polizei_png_police_car_struct2.initial_rotate_vectors = { glm::vec3(0.0f, 0.0f, 1.0f) };
        turbo_polizei_png_police_car_struct2.initial_rotate_angles = { static_cast<float>(std::numbers::pi) };
        turbo_polizei_png_police_car_struct2.original_scale_vector = glm::vec3(1.0f, 1.0f, 1.0f);
        turbo_polizei_png_police_car_struct2.cartesian_coordinates = CartesianCoordinatesModule(
            85.00f, -175.00f, 30.00f);

        ontology::RigidBodyModuleStruct turbo_polizei2_rigid_body_module_struct {
            Request<ontology::SphereShape>("sphere_half_meter_radius"),
            JPH::RVec3 {
                turbo_polizei_png_police_car_struct2.cartesian_coordinates.get_x(),
                turbo_polizei_png_police_car_struct2.cartesian_coordinates.get_y(),
                turbo_polizei_png_police_car_struct2.cartesian_coordinates.get_z()
            },
            JPH::Quat::sIdentity(),
            JPH::EMotionType::Dynamic,
            yli::physics::layers::MOVING
        };

        LocomotionModuleStruct road_vehicle_struct2;

        std::cout << "Creating hirvi::PoliceCar* turbo_polizei_png2 ...\n";
        auto* const turbo_polizei_png2 = hirvi_core.entity_factory.create_holobiont_derivative_with_body<
            ontology::PoliceCar,
            PoliceCarMemoryAllocator,
            ontology::SphereShape,
            ontology::HirviScene,
            ontology::PoliceCarStruct>(
            data::POLICE_CAR,
            Request(helsinki_scene),
            turbo_polizei_png_police_car_struct2,
            helsinki_non_emancipated_control_center->get_generic_master_module<AbstractMovable>(),
            turbo_polizei2_rigid_body_module_struct,
            road_vehicle_struct2);

        if (turbo_polizei_png2 == nullptr)
        {
            std::cerr << "Failed to create turbo_polizei_png2.\n";
            return false;
        }

        turbo_polizei_png2->set_global_name("turbo_polizei_png2");
        turbo_polizei_png2->set_local_name("sinivuokko2");

        CameraStruct cat_camera_struct { Request<Scene>("helsinki_scene") };
        cat_camera_struct.cartesian_coordinates = CartesianCoordinatesModule(800.00f, -950.00f, 400.00f);
        cat_camera_struct.orientation.yaw = -0.90f;
        cat_camera_struct.orientation.pitch = -1.00f;

        std::cout << "Creating Camera* cat_camera ...\n";
        Camera* const cat_camera = hirvi_core.entity_factory.create_camera(cat_camera_struct);

        if (cat_camera == nullptr)
        {
            std::cerr << "Failed to create cat_camera.\n";
            return false;
        }

        cat_camera->set_global_name("cat_camera");

        CameraStruct turbo_polizei_camera_struct { Request<Scene>("helsinki_scene") };
        turbo_polizei_camera_struct.cartesian_coordinates = CartesianCoordinatesModule(87.00f, -169.00f, 28.00f);
        turbo_polizei_camera_struct.orientation.yaw = -0.45f;
        turbo_polizei_camera_struct.orientation.pitch = -0.05f;

        std::cout << "Creating Camera* turbo_polizei_camera ...\n";
        Camera* const turbo_polizei_camera = hirvi_core.entity_factory.create_camera(turbo_polizei_camera_struct);

        if (turbo_polizei_camera == nullptr)
        {
            std::cerr << "Failed to create turbo_polizei_camera.\n";
            return false;
        }

        turbo_polizei_camera->set_global_name("turbo_polizei_camera");

        return true;
        // Helsinki `Scene` ends here.
    }
}
