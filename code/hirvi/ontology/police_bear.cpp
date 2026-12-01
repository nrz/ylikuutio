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

#include "police_bear.hpp"
#include "police_bear_struct.hpp"

// Include standard headers
#include <string_view> // std::string_view
#include <utility>     // std::move

namespace yli::core
{
    class Application;
}

namespace yli::memory
{
    struct AllocationData;
}

namespace yli::ontology
{
    class GenericParentModule;
    class GenericMasterModule;
    class Entity;
    class Universe;
    class Scene;
    class Holobiont;
    struct LocomotionModuleStruct;
}

namespace hirvi::ontology
{
    struct RigidBodyModuleStruct;

    PoliceBear::PoliceBear(
        yli::memory::AllocationData&& allocation_data,
        yli::core::Application& application,
        yli::ontology::Universe& universe,
        const PoliceBearStruct& police_bear_struct,
        yli::ontology::GenericParentModule* const hirvi_scene_parent,
        yli::ontology::GenericMasterModule* const movable_controller_master,
        yli::ontology::GenericMasterModule* const symbiosis_master,
        yli::ontology::GenericMasterModule* const sphere_shape_master,
        yli::ontology::GenericMasterModule* const master_of_polices,
        const RigidBodyModuleStruct& rigid_body_module_struct,
        const yli::ontology::LocomotionModuleStruct& walk_struct,
        const yli::ontology::LocomotionModuleStruct& run_struct,
        const yli::ontology::LocomotionModuleStruct& canter_struct,
        const yli::ontology::LocomotionModuleStruct& gallop_struct)
        : Holobiont(
              std::move(allocation_data),
              application,
              universe,
              police_bear_struct,
              nullptr,
              movable_controller_master,
              symbiosis_master),
          child_of_hirvi_scene(hirvi_scene_parent, *this),
          rigid_body_apprentice_of_spherical_shape(rigid_body_module_struct, sphere_shape_master, this),
          police(master_of_polices, this),
          emancipation(this->police),
          walk(walk_struct),
          run(run_struct),
          canter(canter_struct),
          gallop(gallop_struct)
    {
    }

    std::string_view PoliceBear::get_type() const
    {
        return "hirvi::ontology::PoliceBear*";
    }

    yli::ontology::Scene* PoliceBear::get_scene() const
    {
        return this->child_of_hirvi_scene.get_scene();
    }

    yli::ontology::Entity* PoliceBear::get_parent() const
    {
        return this->child_of_hirvi_scene.get_parent();
    }
}
