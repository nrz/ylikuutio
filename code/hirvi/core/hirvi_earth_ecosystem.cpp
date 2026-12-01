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

#include "hirvi_core.hpp"
#include "code/hirvi/ontology/hirvi_ecosystem.hpp"
#include "code/hirvi/ontology/sphere_shape.hpp"
#include "code/hirvi/ontology/hirvi_ecosystem_struct.hpp"
#include "code/hirvi/ontology/sphere_shape_struct.hpp"
#include "code/ylikuutio/ontology/pipeline.hpp"
#include "code/ylikuutio/ontology/symbiosis.hpp"
#include "code/ylikuutio/ontology/request.hpp"
#include "code/ylikuutio/ontology/pipeline_struct.hpp"
#include "code/ylikuutio/ontology/symbiosis_struct.hpp"
#include "code/ylikuutio/physics/layers.hpp"
#include <ufbx.h>

// Include standard headers
#include <iostream> // std::cout, std::cerr

namespace yli::ontology
{
    class Entity;
}

namespace hirvi::core
{
    using namespace yli::ontology;

    ontology::HirviEcosystem* HirviCore::create_earth_ecosystem() const
    {
        // Earth `Ecosystem` begins here.

        // Create a spherical shape.
        ontology::SphereShapeStruct sphere_shape_struct { 0.5f };
        sphere_shape_struct.global_name = "sphere_half_meter_radius";

        std::cout << "Creating Entity* earth_ecosystem and its contents ...\n";
        ontology::HirviEcosystemStruct earth_ecosystem_struct;
        earth_ecosystem_struct.global_name = "earth_ecosystem";
        earth_ecosystem_struct.sphere_shape_structs = { sphere_shape_struct };

        std::cout << "Creating HirviEcosystem* earth_ecosystem ...\n";
        ontology::HirviEcosystem* const earth_ecosystem = this->entity_factory.create_ecosystem_derivative<
            ontology::HirviEcosystem,
            HirviEcosystemMemoryAllocator,
            ontology::HirviEcosystemStruct>(
            data::HIRVI_ECOSYSTEM,
            earth_ecosystem_struct,
            *this);

        if (earth_ecosystem == nullptr)
        {
            return nullptr;
        }

        // Create the pipeline, store it in `earth_pipeline`.
        PipelineStruct earth_pipeline_struct { Request<Ecosystem>("earth_ecosystem") };
        earth_pipeline_struct.global_name = "earth_pipeline";
        earth_pipeline_struct.local_name = "helsinki_regular_pipeline";
        earth_pipeline_struct.vertex_shader = "standard_shading.vert";
        earth_pipeline_struct.fragment_shader = "standard_shading.frag";

        std::cout << "Creating Pipeline* earth_pipeline ...\n";

        if (const Pipeline* const earth_pipeline = this->entity_factory.create_pipeline(earth_pipeline_struct);
            earth_pipeline == nullptr)
        {
            std::cerr << "Failed to create `Pipeline`.\n";
            return nullptr;
        }

        SymbiosisStruct elk_symbiosis_struct {
            Request<Ecosystem>("earth_ecosystem"), Request<Pipeline>("earth_pipeline")
        };
        elk_symbiosis_struct.model_file_format = "fbx";
        elk_symbiosis_struct.model_filename = "elk_animated.fbx";
        elk_symbiosis_struct.load_fbx_struct.load_opts.generate_missing_normals = false;
        elk_symbiosis_struct.load_fbx_struct.load_opts.use_root_transform = true;
        constexpr ufbx_vec3 elk_rotations { .x = 0.0f, .y = 0.0f, .z = 90.0f };
        constexpr ufbx_rotation_order elk_rotation_order { UFBX_ROTATION_ORDER_XYZ };
        elk_symbiosis_struct.load_fbx_struct.load_opts.root_transform.rotation = ufbx_euler_to_quat(
            elk_rotations, elk_rotation_order);
        elk_symbiosis_struct.load_fbx_struct.force_apply_to_root_to_vertices = true;
        elk_symbiosis_struct.load_fbx_struct.is_debug_mode = true;

        std::cout << "Creating Symbiosis* elk_symbiosis ...\n";
        Symbiosis* const elk_symbiosis = this->entity_factory.create_symbiosis(
            elk_symbiosis_struct);

        if (elk_symbiosis == nullptr)
        {
            std::cerr << "Failed to create elk Symbiosis.\n";
            return nullptr;
        }

        elk_symbiosis->set_global_name("elk_symbiosis");

        SymbiosisStruct police_bear_symbiosis_struct {
            Request<Ecosystem>("earth_ecosystem"), Request<Pipeline>("earth_pipeline")
        };
        police_bear_symbiosis_struct.model_file_format = "fbx";
        police_bear_symbiosis_struct.model_filename = "bear_animated.fbx";
        police_bear_symbiosis_struct.load_fbx_struct.load_opts.use_root_transform = true;
        constexpr ufbx_vec3 police_bear_rotations { .x = 0.0f, .y = 0.0f, .z = 90.0f };
        constexpr ufbx_rotation_order police_bear_rotation_order { UFBX_ROTATION_ORDER_XYZ };
        police_bear_symbiosis_struct.load_fbx_struct.load_opts.root_transform.rotation = ufbx_euler_to_quat(
            police_bear_rotations, police_bear_rotation_order);
        police_bear_symbiosis_struct.load_fbx_struct.force_apply_to_root_to_vertices = true;
        police_bear_symbiosis_struct.load_fbx_struct.is_debug_mode = true;

        std::cout << "Creating Symbiosis* police_bear_symbiosis ...\n";
        Symbiosis* const police_bear_symbiosis = this->entity_factory.create_symbiosis(
            police_bear_symbiosis_struct);

        if (police_bear_symbiosis == nullptr)
        {
            std::cerr << "Failed to create police_bear Symbiosis.\n";
            return nullptr;
        }

        police_bear_symbiosis->set_global_name("police_bear_symbiosis");

        SymbiosisStruct turbo_polizei_png_symbiosis_struct {
            Request<Ecosystem>("earth_ecosystem"), Request<Pipeline>("earth_pipeline")
        };
        turbo_polizei_png_symbiosis_struct.model_file_format = "fbx";
        turbo_polizei_png_symbiosis_struct.model_filename = "turbo_polizei_png_textures.fbx";

        std::cout << "Creating Symbiosis* turbo_polizei_png_symbiosis ...\n";
        Symbiosis* const turbo_polizei_png_symbiosis = this->entity_factory.create_symbiosis(
            turbo_polizei_png_symbiosis_struct);

        if (turbo_polizei_png_symbiosis == nullptr)
        {
            std::cerr << "Failed to create turbo_polizei_png Symbiosis.\n";
            return nullptr;
        }

        turbo_polizei_png_symbiosis->set_global_name("turbo_polizei_png_symbiosis");

        return earth_ecosystem;
    }
}
