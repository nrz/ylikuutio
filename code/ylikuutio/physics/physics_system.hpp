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

#ifndef YLIKUUTIO_PHYSICS_PHYSICS_SYSTEM_HPP_INCLUDED
#define YLIKUUTIO_PHYSICS_PHYSICS_SYSTEM_HPP_INCLUDED

#include "code/ylikuutio/memory/allocation_data.hpp"

#include "Jolt/Jolt.h"
#include "Jolt/Core/Factory.h"
#include "Jolt/Physics/Collision/ObjectLayer.h"

// Include standard headers
#include <cstddef> // std::size_t

namespace JPH
{
    class PhysicsSystem;
    class TempAllocatorImpl;
    class JobSystemThreadPool;
}

namespace yli::memory
{
    template<typename T1, std::size_t DataSize>
    class MemoryAllocator;

    struct AllocationData;
}

namespace yli::ontology
{
    class Universe;
}

namespace yli::physics
{
    class MyContactListener;
    class BroadPhaseLayerInterfaceImpl;
    class ObjectVsBroadPhaseLayerFilterImpl;
    class ObjectLayerPairFilterImpl;
    class MyBodyActivationListener;

    class PhysicsSystem final
    {
    public:
        PhysicsSystem(memory::AllocationData&& allocation_data, ontology::Universe& universe);

        PhysicsSystem(const PhysicsSystem&) = delete;            // Delete copy constructor.
        PhysicsSystem& operator=(const PhysicsSystem&) = delete; // Delete copy assignment.

        ~PhysicsSystem();

        void terminate();

        void update();

        JPH::PhysicsSystem* get_jph_physics_system() const;

        template<typename T1, std::size_t DataSize>
        friend class memory::MemoryAllocator;

    private:
        memory::AllocationData allocation_data;

        ontology::Universe& universe;

        JPH::TempAllocatorImpl* temp_allocator { nullptr };
        JPH::JobSystemThreadPool* job_system { nullptr };
        BroadPhaseLayerInterfaceImpl* broad_phase_layer_interface { nullptr };
        ObjectVsBroadPhaseLayerFilterImpl* object_vs_broad_phase_layer_filter { nullptr };
        ObjectLayerPairFilterImpl* object_layer_pair_filter { nullptr };
        JPH::PhysicsSystem* jph_physics_system { nullptr };
        MyBodyActivationListener* body_activation_listener { nullptr };
        MyContactListener* contact_listener { nullptr };
    };
}

namespace JPH
{
    JPH_EXPORT void RegisterDefaultAllocator();
}

#endif
