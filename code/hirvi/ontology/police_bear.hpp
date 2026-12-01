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

#ifndef HIRVI_ONTOLOGY_POLICE_BEAR_HPP_INCLUDED
#define HIRVI_ONTOLOGY_POLICE_BEAR_HPP_INCLUDED

#include "code/ylikuutio/ontology/holobiont.hpp"
#include "code/ylikuutio/ontology/child_module.hpp"
#include "code/ylikuutio/snippets/locomotion/gait_module.hpp"
#include "rigid_body_module.hpp"
#include "emancipation_module.hpp"
#include "police_module.hpp"

// Include standard headers
#include <string_view> // std::string_view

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
    struct LocomotionModuleStruct;
}

namespace hirvi::ontology
{
    struct RigidBodyModuleStruct;
    struct PoliceBearStruct;

    class PoliceBear : public yli::ontology::Holobiont
    {
    public:
        explicit PoliceBear(
            yli::memory::AllocationData&& allocation_data,
            yli::core::Application& application,
            yli::ontology::Universe& universe,
            const PoliceBearStruct& police_bear_struct,
            yli::ontology::GenericParentModule* hirvi_scene_parent,
            yli::ontology::GenericMasterModule* movable_controller_master,
            yli::ontology::GenericMasterModule* symbiosis_master,
            yli::ontology::GenericMasterModule* sphere_shape_master,
            yli::ontology::GenericMasterModule* master_of_polices,
            const RigidBodyModuleStruct& rigid_body_module_struct,
            const yli::ontology::LocomotionModuleStruct& walk_struct,
            const yli::ontology::LocomotionModuleStruct& run_struct,
            const yli::ontology::LocomotionModuleStruct& canter_struct,
            const yli::ontology::LocomotionModuleStruct& gallop_struct);

        PoliceBear(const PoliceBear&) = delete; // Delete copy constructor.

        PoliceBear& operator=(const PoliceBear&) = delete; // Delete copy assignment.

        ~PoliceBear() override = default;

        std::string_view get_type() const override;

        yli::ontology::Scene* get_scene() const override;

        Entity* get_parent() const override;

        yli::ontology::ChildModule child_of_hirvi_scene;
        RigidBodyModule rigid_body_apprentice_of_spherical_shape;
        PoliceModule police;
        EmancipationModule emancipation;
        yli::snippets::locomotion::GaitModule walk;
        yli::snippets::locomotion::GaitModule run;
        yli::snippets::locomotion::GaitModule canter;
        yli::snippets::locomotion::GaitModule gallop;
    };
}

#endif
