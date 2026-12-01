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

#ifndef YLI_ONTOLOGY_SPHERE_SHAPE_HPP_INCLUDED
#define YLI_ONTOLOGY_SPHERE_SHAPE_HPP_INCLUDED

#include "code/ylikuutio/ontology/child_module.hpp"
#include "code/ylikuutio/ontology/generic_master_module.hpp"
#include "code/ylikuutio/ontology/entity.hpp"

// Include standard headers
#include <cstddef> // std::size_t
#include <memory>      // std::unique_ptr
#include <string_view> // std::string_view

namespace JPH
{
    class SphereShape;
}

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
    class AbstractMovable;
    class Universe;
    class Scene;
}

namespace hirvi::ontology
{
    class HirviScene;
    struct SphereShapeStruct;

    class SphereShape final : public yli::ontology::Entity
    {
    public:
        SphereShape(
            yli::memory::AllocationData&& allocation_data,
            yli::core::Application& application,
            yli::ontology::Universe& universe,
            const SphereShapeStruct& sphere_shape_struct,
            yli::ontology::GenericParentModule* hirvi_ecosystem_parent_module);

        SphereShape(const SphereShape&) = delete;            // Delete copy constructor.
        SphereShape& operator=(const SphereShape&) = delete; // Delete copy assignment.

        ~SphereShape() override;

        template<typename ApprenticeType>
        yli::ontology::GenericMasterModule* get_generic_master_module() = delete;

        std::string_view get_type() const override;

        Entity* get_parent() const override;

        std::size_t get_number_of_children() const override;

        std::size_t get_number_of_descendants() const override;

        yli::ontology::Scene* get_scene() const override;

        JPH::SphereShape* get_jph_sphere_shape() const;

    private:
        yli::ontology::ChildModule child_of_hirvi_ecosystem;
        yli::ontology::GenericMasterModule master_of_bodies;

        JPH::SphereShape* jph_sphere_shape;
    };

    template<>
    inline yli::ontology::GenericMasterModule* SphereShape::get_generic_master_module<yli::ontology::AbstractMovable>()
    {
        return &this->master_of_bodies;
    }
}

#endif
