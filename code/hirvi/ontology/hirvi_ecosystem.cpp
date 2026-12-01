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

#include "hirvi_ecosystem.hpp"
#include "hirvi_ecosystem_struct.hpp"
#include "code/hirvi/hirvi.hpp"
#include "code/hirvi/ontology/sphere_shape.hpp"
#include "code/hirvi/ontology/sphere_shape_struct.hpp"
#include "code/ylikuutio/ontology/get_number_of_descendants.hpp"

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
    class Universe;
}

namespace hirvi::ontology
{
    using namespace yli::core;
    using namespace yli::memory;
    using namespace yli::ontology;

    HirviEcosystem::HirviEcosystem(
        AllocationData&& allocation_data,
        Application& application,
        Universe& universe,
        const HirviEcosystemStruct& hirvi_ecosystem_struct,
        GenericParentModule* const universe_parent_module,
        const core::HirviCore& hirvi_core)
        : Ecosystem(std::move(allocation_data), application, universe, hirvi_ecosystem_struct, universe_parent_module),
          parent_of_sphere_shapes(
              *this,
              this->registry,
              "sphere_shapes"),
          parent_of_box_shapes(
              *this,
              this->registry,
              "box_shapes"),
          parent_of_capsule_shapes(
              *this,
              this->registry,
              "capsule_shapes")
    {
        this->create_sphere_shapes(hirvi_core, hirvi_ecosystem_struct.sphere_shape_structs);
    }

    std::size_t HirviEcosystem::get_number_of_children() const
    {
        return this->Ecosystem::get_number_of_children() +
               this->parent_of_sphere_shapes.get_number_of_children();
    }

    std::size_t HirviEcosystem::get_number_of_descendants() const
    {
        return this->Ecosystem::get_number_of_descendants() +
               ontology::get_number_of_descendants(this->parent_of_sphere_shapes.child_pointer_vector);
    }

    void HirviEcosystem::create_sphere_shapes(const core::HirviCore& hirvi_core,
                                              const std::vector<SphereShapeStruct>&
                                              sphere_shape_structs)
    {
        // Create `SphereShape`s.
        for (const SphereShapeStruct& sphere_shape_struct : sphere_shape_structs)
        {
            hirvi_core.entity_factory.create_custom_entity_derivative<
                SphereShape, core::SphereShapeMemoryAllocator, SphereShapeStruct>(
                data::Datatype::SPHERE_SHAPE,
                sphere_shape_struct,
                &this->parent_of_sphere_shapes);
        }
    }

    std::string_view HirviEcosystem::get_type() const
    {
        return "hirvi::ontology::HirviEcosystem*";
    }
}
