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

#ifndef HIRVI_ONTOLOGY_HIRVI_ECOSYSTEM_HPP_INCLUDED
#define HIRVI_ONTOLOGY_HIRVI_ECOSYSTEM_HPP_INCLUDED

#include "code/ylikuutio/ontology/ecosystem.hpp"
#include "code/ylikuutio/ontology/generic_parent_module.hpp"

// Include standard headers
#include <cstddef> // std::size_t
#include <string_view> // std::string_view

namespace yli::core
{
    class Application;
}

namespace yli::memory
{
    template<typename T1, std::size_t DataSize>
    class MemoryStorage;

    struct AllocationData;
}

namespace yli::ontology
{
    class GenericParentModule;
    class Pipeline;
    class Material;
    class Species;
    class Symbiosis;

    template<typename TypeEnumType>
    class EntityFactory;
}

namespace hirvi::core
{
    class HirviCore;
}

namespace hirvi::ontology
{
    class SphereShape;
    class BoxShape;
    class CapsuleShape;
    class PoliceControlCenter;
    class Cat;
    class Elk;
    class PoliceBear;
    class PoliceCar;
    class PoliceDog;
    class PoliceHelicopter;
    class PoliceHorse;
    class PoliceTrain;
    class PoliceTram;
    class Train;
    struct HirviEcosystemStruct;
    struct SphereShapeStruct;

    class HirviEcosystem final : public yli::ontology::Ecosystem
    {
    public:
        HirviEcosystem(
            yli::memory::AllocationData&& allocation_data,
            yli::core::Application& application,
            yli::ontology::Universe& universe,
            const HirviEcosystemStruct& hirvi_ecosystem_struct,
            yli::ontology::GenericParentModule* universe_parent_module,
            const core::HirviCore& hirvi_core);

        ~HirviEcosystem() override = default;

        std::size_t get_number_of_children() const override;

        std::size_t get_number_of_descendants() const override;

        std::string_view get_type() const override;

        template<typename ChildType>
        yli::ontology::GenericParentModule* get_generic_parent_module() = delete;

        void create_sphere_shapes(const core::HirviCore& hirvi_core,
                                  const std::vector<SphereShapeStruct>& sphere_shape_structs);

        template<typename T1, std::size_t DataSize>
        friend class yli::memory::MemoryStorage;

        template<typename TypeEnumType>
        friend class EntityFactory;

    private:
        yli::ontology::GenericParentModule parent_of_sphere_shapes;
        yli::ontology::GenericParentModule parent_of_box_shapes;
        yli::ontology::GenericParentModule parent_of_capsule_shapes;
    };

    template<>
    inline yli::ontology::GenericParentModule* HirviEcosystem::get_generic_parent_module<yli::ontology::Pipeline>()
    {
        return &this->parent_of_pipelines;
    }

    template<>
    inline yli::ontology::GenericParentModule* HirviEcosystem::get_generic_parent_module<yli::ontology::Material>()
    {
        return &this->parent_of_materials;
    }

    template<>
    inline yli::ontology::GenericParentModule* HirviEcosystem::get_generic_parent_module<yli::ontology::Species>()
    {
        return &this->parent_of_species;
    }

    template<>
    inline yli::ontology::GenericParentModule* HirviEcosystem::get_generic_parent_module<yli::ontology::Symbiosis>()
    {
        return &this->parent_of_symbioses;
    }

    template<>
    inline yli::ontology::GenericParentModule* HirviEcosystem::get_generic_parent_module<SphereShape>()
    {
        return &this->parent_of_sphere_shapes;
    }

    template<>
    inline yli::ontology::GenericParentModule* HirviEcosystem::get_generic_parent_module<BoxShape>()
    {
        return &this->parent_of_box_shapes;
    }

    template<>
    inline yli::ontology::GenericParentModule* HirviEcosystem::get_generic_parent_module<CapsuleShape>()
    {
        return &this->parent_of_box_shapes;
    }
}

#endif
