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

#include "rigid_body_module.hpp"
#include "rigid_body_module_struct.hpp"
#include "code/ylikuutio/core/application.hpp"
#include "code/ylikuutio/ontology/entity.hpp"
#include "code/ylikuutio/ontology/universe.hpp"
#include "code/ylikuutio/ontology/abstract_movable.hpp"
#include "code/ylikuutio/ontology/request_resolver.hpp"
#include "code/ylikuutio/physics/physics_system.hpp"

#include "Jolt/Jolt.h"
#include "Jolt/Physics/PhysicsSystem.h"
#include "Jolt/Physics/Body/BodyCreationSettings.h"
#include "Jolt/Physics/Body/BodyID.h"
#include "Jolt/Physics/Body/BodyInterface.h"
#include "Jolt/Physics/Collision/Shape/SphereShape.h"

namespace hirvi::ontology
{
    RigidBodyModule::RigidBodyModule(const RigidBodyModuleStruct& rigid_body_module_struct,
                                     yli::ontology::GenericMasterModule* sphere_master,
                                     yli::ontology::Entity* abstract_movable)
        : ApprenticeModule(sphere_master, abstract_movable)
    {
        const SphereShape* const sphere_shape = yli::ontology::resolve_request(
            rigid_body_module_struct.sphere_shape_master,
            abstract_movable->get_universe().registry);

        if (sphere_shape == nullptr)
        {
            throw std::runtime_error("ERROR: `RigidBodyModule::RigidBodyModule`: `sphere_shape` is `nullptr`!");
        }

        JPH::SphereShape* const jph_sphere_shape = sphere_shape->get_jph_sphere_shape();

        if (jph_sphere_shape == nullptr)
        {
            throw std::runtime_error("ERROR: `RigidBodyModule::RigidBodyModule`: `jph_sphere_shape` is `nullptr`!");
        }

        const JPH::BodyCreationSettings body_creation_settings {
            jph_sphere_shape,
            rigid_body_module_struct.cartesian,
            rigid_body_module_struct.rotation,
            rigid_body_module_struct.motion_type,
            rigid_body_module_struct.object_layer
        };

        const yli::ontology::Universe& universe = abstract_movable->get_universe();
        const yli::core::Application& application = universe.get_application();

        const yli::physics::PhysicsSystem* const physics_system = application.get_physics_system();

        if (physics_system == nullptr)
        {
            throw std::runtime_error("ERROR: `RigidBodyModule::RigidBodyModule`: `physics_system` is `nullptr`!");
        }

        JPH::PhysicsSystem* const jph_physics_system = physics_system->get_jph_physics_system();

        if (jph_physics_system == nullptr)
        {
            throw std::runtime_error("ERROR: `RigidBodyModule::RigidBodyModule`: `jph_physics_system` is `nullptr`!");
        }

        JPH::BodyInterface& body_interface = jph_physics_system->GetBodyInterface();
        this->jph_body_interface = &body_interface;

        // FIXME
        // const JPH::Body* const body = body_interface.CreateBody(body_creation_settings);

        // if (body == nullptr)
        // {
        //     throw std::runtime_error("ERROR: `RigidBodyModule::RigidBodyModule`: `body` is `nullptr`!");
        // }

        // this->jph_body_id = body->GetID();
        // body_interface.AddBody(this->jph_body_id, JPH::EActivation::Activate);
    }

    RigidBodyModule::~RigidBodyModule()
    {
        // FIXME Fix adding bodies and then enable removing and destroying them afterwards.
        // this->jph_body_interface->RemoveBody(this->jph_body_id);
        // this->jph_body_interface->DestroyBody(this->jph_body_id);
    }
}
