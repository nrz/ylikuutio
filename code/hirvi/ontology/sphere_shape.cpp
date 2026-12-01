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

#include "sphere_shape.hpp"
#include "hirvi_scene.hpp"
#include "sphere_shape_struct.hpp"

#include "Jolt/Jolt.h"
#include "Jolt/Physics/Collision/Shape/SphereShape.h"

// Include standard headers
#include <cstddef> // std::size_t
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
    class Entity;
    class Universe;
}

namespace hirvi::ontology
{
    yli::ontology::Entity* SphereShape::get_parent() const
    {
        return this->child_of_hirvi_ecosystem.get_parent();
    }

    SphereShape::SphereShape(
        yli::memory::AllocationData&& allocation_data,
        yli::core::Application& application,
        yli::ontology::Universe& universe,
        const SphereShapeStruct& sphere_shape_struct,
        yli::ontology::GenericParentModule* const hirvi_ecosystem_parent_module)
        : Entity(std::move(allocation_data), application, universe, sphere_shape_struct),
          child_of_hirvi_ecosystem(hirvi_ecosystem_parent_module, *this),
          master_of_bodies(
              *this,
              &this->registry,
              "bodies")
    {
        this->jph_sphere_shape = new JPH::SphereShape(sphere_shape_struct.radius);
    }

    SphereShape::~SphereShape()
    {
        // FIXME: delete the JPH sphere shape if possible to avoid potential memory leak here!
        // delete this->jph_sphere_shape;
    }

    std::string_view SphereShape::get_type() const
    {
        return "hirvi::ontology::SphereShape*";
    }

    std::size_t SphereShape::get_number_of_children() const
    {
        return 0; // `SphereShape` has no children.
    }

    std::size_t SphereShape::get_number_of_descendants() const
    {
        return 0; // `SphereShape` has no children.
    }

    yli::ontology::Scene* SphereShape::get_scene() const
    {
        return this->child_of_hirvi_ecosystem.get_scene();
    }

    JPH::SphereShape* SphereShape::get_jph_sphere_shape() const
    {
        return this->jph_sphere_shape;
    }
}
