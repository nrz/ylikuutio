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

#include "physics_system.hpp"
#include "broad_phase_layer_interface_impl.hpp"
#include "object_vs_broad_phase_layer_filter_impl.hpp"
#include "object_layer_pair_filter_impl.hpp"
#include "my_body_activation_listener.hpp"
#include "my_contact_listener.hpp"
#include "code/ylikuutio/ontology/universe.hpp"

// Jolt includes
#include "Jolt/Jolt.h"
#include "Jolt/RegisterTypes.h"
#include "Jolt/Core/Memory.h"
#include "Jolt/Core/Factory.h"
#include "Jolt/Core/TempAllocator.h"
#include "Jolt/Core/JobSystemThreadPool.h"
#include "Jolt/Physics/PhysicsSettings.h"
#include "Jolt/Physics/PhysicsSystem.h"
#include "Jolt/Physics/Collision/Shape/BoxShape.h"
#include "Jolt/Physics/Collision/Shape/SphereShape.h"
#include "Jolt/Physics/Body/BodyCreationSettings.h"
#include "Jolt/Physics/Body/BodyActivationListener.h"

// Include standard headers
#include <thread> // std::thread

namespace yli::memory
{
    struct AllocationData;
}

inline void RegisterDefaultAllocator()
{ }

static void TraceImpl(const char* inFMT, ...)
{ }

namespace yli::physics
{
    PhysicsSystem::PhysicsSystem(memory::AllocationData&& allocation_data, ontology::Universe& universe)
        : allocation_data { std::move(allocation_data) },
          universe { universe }
    {
        JPH::RegisterDefaultAllocator();
        JPH::Trace = TraceImpl;

        // Factory.
        JPH::Factory::sInstance = new JPH::Factory();

        JPH::RegisterTypes();

        this->temp_allocator = new JPH::TempAllocatorImpl(10 * 1024 * 1024);

        // Job system.
        this->job_system = new JPH::JobSystemThreadPool(JPH::cMaxPhysicsJobs,
                                                        JPH::cMaxPhysicsBarriers,
                                                        static_cast<int>(std::thread::hardware_concurrency() - 1));

        // Max amount of rigid bodies.
        constexpr unsigned int max_bodies { 65536 };

        // Max amount of mutexes. Use 0 for default settings.
        constexpr unsigned int max_body_mutexes { 0 };

        // Max amount of body pairs that can be queued at any time.
        constexpr unsigned int max_body_pairs { 65536 };

        // Max size of contact constraint buffer.
        constexpr unsigned int max_contact_constraints { 16384 };

        // Mapping from object layer to broad phase.
        this->broad_phase_layer_interface = new BroadPhaseLayerInterfaceImpl();

        // Filter for filtering object vs. broad phase layers.
        this->object_vs_broad_phase_layer_filter = new ObjectVsBroadPhaseLayerFilterImpl();

        // Object layer pair filter.
        this->object_layer_pair_filter = new ObjectLayerPairFilterImpl();

        // Create the actual physics system.
        this->jph_physics_system = new JPH::PhysicsSystem();
        this->jph_physics_system->Init(max_bodies,
                                       max_body_mutexes,
                                       max_body_pairs,
                                       max_contact_constraints,
                                       *this->broad_phase_layer_interface,
                                       *this->object_vs_broad_phase_layer_filter,
                                       *this->object_layer_pair_filter);

        // Body activation listener. This is optional.
        this->body_activation_listener = new MyBodyActivationListener();
        this->jph_physics_system->SetBodyActivationListener(this->body_activation_listener);

        // Contact listener. This is optional.
        this->contact_listener = new MyContactListener();
        this->jph_physics_system->SetContactListener(this->contact_listener);
    }

    PhysicsSystem::~PhysicsSystem()
    {
        // Delete JPH physics system
        delete this->jph_physics_system;
        this->jph_physics_system = nullptr;

        // Delete broad phaser layer interface.
        delete this->broad_phase_layer_interface;
        this->broad_phase_layer_interface = nullptr;

        // Delete Object vs. broad phaser layer filter.
        delete this->object_vs_broad_phase_layer_filter;
        this->object_vs_broad_phase_layer_filter = nullptr;

        // Delete Object vs. Object layer filter.
        delete this->object_layer_pair_filter;
        this->object_layer_pair_filter = nullptr;

        // Delete the job system.
        delete this->job_system;
        this->job_system = nullptr;

        // Delete the temp allocator.
        delete this->temp_allocator;
        this->temp_allocator = nullptr;

        //Unregister all types.
        JPH::UnregisterTypes();

        // Delete the factory.
        delete JPH::Factory::sInstance;
        JPH::Factory::sInstance = nullptr;

        this->terminate();
    }

    void PhysicsSystem::terminate()
    {
        this->allocation_data.alive = false;
    }

    void PhysicsSystem::update()
    { }

    JPH::PhysicsSystem* PhysicsSystem::get_jph_physics_system() const
    {
        return this->jph_physics_system;
    }
}
