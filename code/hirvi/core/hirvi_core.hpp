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

#ifndef HIRVI_CORE_HIRVI_CORE_HPP_INCLUDED
#define HIRVI_CORE_HIRVI_CORE_HPP_INCLUDED

#include "hirvi_application_callback.hpp"
#include "code/hirvi/data/datatype.hpp"
#include "code/hirvi/ontology/hirvi_ecosystem.hpp"
#include "code/hirvi/ontology/hirvi_scene.hpp"
#include "code/hirvi/ontology/police_control_center.hpp"
#include "code/ylikuutio/core/system_factory.hpp"
#include "code/ylikuutio/memory/memory_system.hpp"
#include "code/ylikuutio/memory/memory_allocator.hpp"
#include "code/ylikuutio/ontology/entity_factory.hpp"

namespace yli::audio
{
    class AudioSystem;
}

namespace yli::core
{
    class Application;
    template<typename TypeEnumType>
    class SystemFactory;
}

namespace yli::event
{
    class EventSystem;
}

namespace yli::input
{
    class InputSystem;
}

namespace yli::ontology
{
    class Universe;
    class Ecosystem;
    class Scene;
    struct UniverseStruct;
}

namespace yli::physics
{
    class PhysicsSystem;
}

namespace hirvi::ontology
{
    class HirviEcosystem;
    class SphereShape;
    class BoxShape;
    class CapsuleShape;
    class Cat;
    class Elk;
    class PoliceBear;
    class PoliceCar;
    class PoliceDog;
    class PoliceHelicopter;
    class PoliceHorse;
    class PoliceTrain;
    class PoliceTram;
}

namespace hirvi::core
{
    // Allocators for custom types.
    using HirviEcosystemMemoryAllocator = yli::memory::MemoryAllocator<ontology::HirviEcosystem, 256>;
    using SphereShapeMemoryAllocator = yli::memory::MemoryAllocator<ontology::SphereShape, 256>;
    using BoxShapeMemoryAllocator = yli::memory::MemoryAllocator<ontology::BoxShape, 256>;
    using CapsuleShapeMemoryAllocator = yli::memory::MemoryAllocator<ontology::CapsuleShape, 256>;
    using HirviSceneMemoryAllocator = yli::memory::MemoryAllocator<ontology::HirviScene, 256>;
    using PoliceControlCenterMemoryAllocator = yli::memory::MemoryAllocator<ontology::PoliceControlCenter, 256>;
    using CatMemoryAllocator = yli::memory::MemoryAllocator<ontology::Cat, 256>;
    using ElkMemoryAllocator = yli::memory::MemoryAllocator<ontology::Elk, 256>;
    using PoliceBearMemoryAllocator = yli::memory::MemoryAllocator<ontology::PoliceBear, 256>;
    using PoliceCarMemoryAllocator = yli::memory::MemoryAllocator<ontology::PoliceCar, 256>;
    using PoliceDogMemoryAllocator = yli::memory::MemoryAllocator<ontology::PoliceDog, 256>;
    using PoliceHelicopterMemoryAllocator = yli::memory::MemoryAllocator<ontology::PoliceHelicopter, 256>;
    using PoliceHorseMemoryAllocator = yli::memory::MemoryAllocator<ontology::PoliceHorse, 256>;
    using PoliceTrainMemoryAllocator = yli::memory::MemoryAllocator<ontology::PoliceTrain, 256>;
    using PoliceTramMemoryAllocator = yli::memory::MemoryAllocator<ontology::PoliceTram, 256>;

    class HirviCore
    {
    public:
        HirviCore(yli::core::Application& application, const yli::ontology::UniverseStruct& universe_struct);

        [[nodiscard]] yli::ontology::Universe& get_universe() const;

        bool create_and_start_simulation(HirviApplicationCallback hirvi_application_callback);

        [[nodiscard]] ontology::HirviScene* create_helsinki_scene() const;

        [[nodiscard]] ontology::HirviEcosystem* create_earth_ecosystem() const;

        yli::memory::MemorySystem<data::Datatype> memory_system { data::UNIVERSE };
        yli::ontology::EntityFactory<data::Datatype> entity_factory;
        yli::core::SystemFactory<data::Datatype> system_factory;
        yli::ontology::Universe* const universe;
        yli::event::EventSystem* const event_system;
        yli::input::InputSystem* const input_system;
        yli::audio::AudioSystem* const audio_system;
        yli::physics::PhysicsSystem* const physics_system;
    };
}

#endif
