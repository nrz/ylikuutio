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
#include "code/hirvi/data/datatype.hpp"
#include "code/hirvi/ontology/hirvi_ecosystem.hpp"
#include "code/hirvi/ontology/hirvi_scene.hpp"
#include "code/hirvi/ontology/cat.hpp"
#include "code/hirvi/ontology/hirvi_ecosystem_struct.hpp"
#include "code/hirvi/ontology/sphere_shape_struct.hpp"
#include "code/hirvi/ontology/hirvi_scene_struct.hpp"
#include "code/hirvi/ontology/cat_struct.hpp"
#include "code/hirvi/ontology/rigid_body_module_struct.hpp"
#include "code/ylikuutio/snippets/movable_controller_snippets.hpp"
#include "code/ylikuutio/memory/allocation_data.hpp"
#include "code/ylikuutio/ontology/cartesian_coordinates_module.hpp"
#include "code/ylikuutio/ontology/callback_engine.hpp"
#include "code/ylikuutio/ontology/request.hpp"
#include "code/ylikuutio/ontology/texture_file_format.hpp"
#include "code/ylikuutio/ontology/movable_controller_struct.hpp"
#include "code/ylikuutio/ontology/scene_struct.hpp"
#include "code/ylikuutio/ontology/pipeline_struct.hpp"
#include "code/ylikuutio/ontology/material_struct.hpp"
#include "code/ylikuutio/ontology/species_struct.hpp"
#include "code/ylikuutio/ontology/locomotion_module_struct.hpp"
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
#include <cstdint> // uintptr_t
#include <numbers> // std::numbers::pi

namespace yli::ontology
{
    class MovableController;
    class Scene;
    class Pipeline;
    class Material;
    class Species;
}

TEST(cat_must_be_initialized_appropriately, hirvi_cat)
{
    using namespace yli::ontology;

    constexpr int argc { 0 };
    const char** const argv { nullptr };
    hirvi::HirviApplication hirvi_application(argc, argv);

    // Create a spherical shape.
    hirvi::ontology::SphereShapeStruct sphere_shape_struct { 0.5f };
    sphere_shape_struct.global_name = "sphere_half_meter_radius";

    hirvi::ontology::HirviEcosystemStruct earth_ecosystem_struct;
    earth_ecosystem_struct.global_name = "earth_ecosystem";
    earth_ecosystem_struct.sphere_shape_structs = { sphere_shape_struct };

    hirvi::ontology::HirviEcosystem* const earth_ecosystem =
            hirvi_application.get_entity_factory().create_ecosystem_derivative<
                hirvi::ontology::HirviEcosystem,
                hirvi::core::HirviEcosystemMemoryAllocator,
                hirvi::ontology::HirviEcosystemStruct>(
                hirvi::data::HIRVI_ECOSYSTEM,
                earth_ecosystem_struct,
                hirvi_application.core);

    hirvi::ontology::HirviSceneStruct scene_struct;
    scene_struct.global_name = "helsinki_scene";
    scene_struct.light_position = { 0.0f, -100000.0f, 100000.0f, 1.0f };
    scene_struct.water_level = 0.9f;
    hirvi::ontology::HirviScene* const helsinki_scene = hirvi_application.get_entity_factory().create_scene_derivative<
        hirvi::ontology::HirviScene,
        hirvi::core::HirviSceneMemoryAllocator,
        hirvi::ontology::HirviSceneStruct>(
        hirvi::data::HIRVI_SCENE,
        scene_struct,
        hirvi_application.core);

    CallbackEngineStruct rest_callback_engine_struct;
    auto rest_callback_engine = hirvi_application.get_entity_factory().create_callback_engine(
        rest_callback_engine_struct);
    rest_callback_engine->create_callback_object(&yli::snippets::rest);

    MovableControllerStruct rest_movable_controller_struct {
        Request<Scene>(helsinki_scene), Request(rest_callback_engine)
    };
    rest_movable_controller_struct.global_name = "rest_movable_controller";
    rest_movable_controller_struct.local_name = "rest";
    MovableController* const rest_movable_controller = hirvi_application.get_entity_factory().create_movable_controller(
        rest_movable_controller_struct);

    PipelineStruct helsinki_pipeline_struct { Request<Scene>(helsinki_scene) };
    helsinki_pipeline_struct.global_name = "helsinki_pipeline";
    helsinki_pipeline_struct.local_name = "helsinki_regular_pipeline";
    helsinki_pipeline_struct.vertex_shader = "standard_shading.vert";
    helsinki_pipeline_struct.fragment_shader = "standard_shading.frag";
    Pipeline* const helsinki_pipeline =
            hirvi_application.get_entity_factory().create_pipeline(helsinki_pipeline_struct);

    MaterialStruct orange_fur_material_struct {
        Request<Scene>(helsinki_scene), Request(helsinki_pipeline), TextureFileFormat::PNG
    };
    orange_fur_material_struct.texture_filename = "orange_fur_texture.png";
    Material* const orange_fur_material = hirvi_application.get_entity_factory().create_material(
        orange_fur_material_struct);

    SpeciesStruct cat_species_struct { Request<Scene>(helsinki_scene), Request(orange_fur_material) };
    cat_species_struct.global_name = "cat_species";
    cat_species_struct.local_name = "cat";
    cat_species_struct.model_loader_struct.model_file_format = "fbx";
    cat_species_struct.model_loader_struct.model_filename = "cat.fbx";
    Species* const cat_species = hirvi_application.get_entity_factory().create_species(cat_species_struct);

    hirvi::ontology::CatStruct cat1_object_struct {
        Request<Scene>(helsinki_scene),
        Request(rest_movable_controller),
        Request(cat_species),
        Request<hirvi::ontology::SphereShape>("sphere_half_meter_radius")
    };
    cat1_object_struct.global_name = "cat1";
    cat1_object_struct.local_name = "kissa1";
    cat1_object_struct.initial_rotate_vectors = { glm::vec3(0.0f, 1.0f, 1.0f), glm::vec3(0.0f, 0.0f, 1.0f) };
    cat1_object_struct.initial_rotate_angles = {
        static_cast<float>(std::numbers::pi), -0.5f * static_cast<float>(std::numbers::pi)
    };
    cat1_object_struct.original_scale_vector = glm::vec3(10.0f, 10.0f, 10.0f);
    cat1_object_struct.cartesian_coordinates = CartesianCoordinatesModule(500.00f, 100.00f, 1000.00f);

    hirvi::ontology::RigidBodyModuleStruct cat1_rigid_body_module_struct {
        Request<hirvi::ontology::SphereShape>("sphere_half_meter_radius"),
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

    ASSERT_FALSE(hirvi_application.has_memory_allocator(hirvi::data::OBJECT));
    ASSERT_FALSE(hirvi_application.has_memory_allocator(hirvi::data::CAT));

    auto* const cat1 = hirvi_application.get_entity_factory().create_object_derivative_with_body<
        hirvi::ontology::Cat,
        hirvi::core::CatMemoryAllocator,
        hirvi::ontology::SphereShape,
        hirvi::ontology::HirviScene,
        hirvi::ontology::CatStruct>(
        hirvi::data::CAT,
        Request(helsinki_scene),
        cat1_object_struct,
        cat1_rigid_body_module_struct,
        cat1_walk_struct,
        cat1_trot_struct,
        cat1_canter_struct,
        cat1_gallop_struct,
        cat1_climb_struct);
    ASSERT_NE(cat1, nullptr);
    ASSERT_EQ(reinterpret_cast<uintptr_t>(cat1) % alignof(hirvi::ontology::Cat), 0);

    ASSERT_FALSE(hirvi_application.has_memory_allocator(hirvi::data::OBJECT));
    ASSERT_TRUE(hirvi_application.has_memory_allocator(hirvi::data::CAT));

    // Even though `Cat` is derived from `Object`. `Cat` should be allocated using its own allocator.
    yli::memory::MemoryAllocator<hirvi::ontology::Cat*>& cat_memory_allocator =
            hirvi_application.get_memory_allocator<hirvi::ontology::Cat*>(hirvi::data::CAT);
    ASSERT_EQ(cat_memory_allocator.get_number_of_instances(), 1);

    const yli::memory::AllocationData cat1_allocation_data = cat1->get_allocation_data();
    ASSERT_EQ(cat1_allocation_data.handle.get_type(), hirvi::data::CAT);
    ASSERT_EQ(cat1_allocation_data.handle.get_slot_i(), 0);
    ASSERT_EQ(cat1_allocation_data.alive, true);
}
