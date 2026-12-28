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

#ifndef YLIKUUTIO_ONTOLOGY_ENTITY_FACTORY_HPP_INCLUDED
#define YLIKUUTIO_ONTOLOGY_ENTITY_FACTORY_HPP_INCLUDED

#include "abstract_entity_factory.hpp"
#include "generic_master_module.hpp"
#include "entity.hpp"
#include "abstract_movable.hpp"
#include "universe.hpp"
#include "variable.hpp"
#include "callback_engine.hpp"
#include "callback_object.hpp"
#include "callback_parameter.hpp"
#include "ecosystem.hpp"
#include "scene.hpp"
#include "movable_controller.hpp"
#include "waypoint.hpp"
#include "camera.hpp"
#include "pipeline.hpp"
#include "material.hpp"
#include "species.hpp"
#include "object.hpp"
#include "heightmap.hpp"
#include "heightmap_sector.hpp"
#include "symbiosis.hpp"
#include "symbiont_material.hpp"
#include "symbiont_species.hpp"
#include "ability.hpp"
#include "holobiont.hpp"
#include "biont.hpp"
#include "skill.hpp"
#include "shapeshifter_transformation.hpp"
#include "shapeshifter_sequence.hpp"
#include "shapeshifter_form.hpp"
#include "shapeshifter.hpp"
#include "font_2d.hpp"
#include "text_2d.hpp"
#include "vector_font.hpp"
#include "glyph.hpp"
#include "text_3d.hpp"
#include "glyph_object.hpp"
#include "input_mode.hpp"
#include "audio_track.hpp"
#include "console.hpp"
#include "console_callback_engine.hpp"
#include "console_callback_object.hpp"
#include "console_callback_parameter.hpp"
#include "compute_task.hpp"
#include "console_lisp_function.hpp"
#include "abstract_console_lisp_function_overload.hpp"
#include "console_lisp_special_form.hpp"
#include "abstract_console_lisp_special_form_overload.hpp"
#include "request.hpp"
#include "request_resolver.hpp"
#include "variable_struct.hpp"
#include "callback_engine_struct.hpp"
#include "callback_object_struct.hpp"
#include "callback_parameter_struct.hpp"
#include "ecosystem_struct.hpp"
#include "scene_struct.hpp"
#include "movable_controller_struct.hpp"
#include "waypoint_struct.hpp"
#include "camera_struct.hpp"
#include "pipeline_struct.hpp"
#include "material_struct.hpp"
#include "species_struct.hpp"
#include "object_struct.hpp"
#include "heightmap_struct.hpp"
#include "heightmap_sector_struct.hpp"
#include "symbiosis_struct.hpp"
#include "symbiont_material_struct.hpp"
#include "symbiont_species_struct.hpp"
#include "ability_struct.hpp"
#include "holobiont_struct.hpp"
#include "biont_struct.hpp"
#include "skill_struct.hpp"
#include "shapeshifter_transformation_struct.hpp"
#include "shapeshifter_sequence_struct.hpp"
#include "shapeshifter_form_struct.hpp"
#include "shapeshifter_struct.hpp"
#include "font_struct.hpp"
#include "text_struct.hpp"
#include "vector_font_struct.hpp"
#include "glyph_struct.hpp"
#include "text_3d_struct.hpp"
#include "glyph_object_struct.hpp"
#include "input_mode_struct.hpp"
#include "audio_track_struct.hpp"
#include "console_struct.hpp"
#include "console_callback_engine_struct.hpp"
#include "console_callback_object_struct.hpp"
#include "console_callback_parameter_struct.hpp"
#include "compute_task_struct.hpp"
#include "console_lisp_function_struct.hpp"
#include "console_lisp_special_form_struct.hpp"
#include "code/ylikuutio/data/any_value.hpp"
#include "code/ylikuutio/lisp/special_form_type.hpp"
#include "code/ylikuutio/memory/memory_system.hpp"
#include "code/ylikuutio/memory/memory_allocator.hpp"
#include "code/ylikuutio/memory/memory_allocator_types.hpp"

// Include standard headers
#include <concepts>  // std::derived_from, std::same_as
#include <iostream>  // std::cerr
#include <optional>  // std::optional
#include <stdexcept> // std::runtime_error
#include <string>    // std::string
#include <utility>   // std::forward, std::move
#include <variant>   // std::holds_alternative, std::variant, std::visit

namespace yli::lisp
{
    enum class SpecialFormType;
}

namespace yli::core
{
    class Application;
}

namespace yli::memory
{
    class AbstractMemoryAllocator;
}

namespace yli::ontology
{
    struct UniverseStruct;

    template<typename T>
    concept EntityNotUniverse =
            std::derived_from<T, Entity> && (!std::same_as<T, Universe>);

    template<typename T>
    concept EcosystemDerivative =
            std::derived_from<T, Ecosystem> && (!std::same_as<T, Ecosystem>);

    template<typename T>
    concept EcosystemOrEcosystemDerivative =
            std::derived_from<T, Ecosystem>;

    template<typename T>
    concept SceneDerivative =
            std::derived_from<T, Scene> && (!std::same_as<T, Scene>);

    template<typename T>
    concept SceneOrSceneDerivative =
            std::derived_from<T, Scene>;

    template<typename T>
    concept ObjectDerivative =
            std::derived_from<T, Object> && (!std::same_as<T, Object>);

    template<typename T>
    concept ObjectOrObjectDerivative =
            std::derived_from<T, Object>;

    template<typename T>
    concept HolobiontOrHolobiontDerivative =
            std::derived_from<T, Holobiont>;

    template<typename T>
    concept EcosystemStructDerivativeOrEcosystemStruct =
            std::derived_from<T, EcosystemStruct>;

    template<typename T>
    concept SceneStructDerivativeOrSceneStruct =
            std::derived_from<T, SceneStruct>;

    template<typename T>
    concept ObjectStructDerivativeOrObjectStruct =
            std::derived_from<T, ObjectStruct>;

    template<typename T>
    concept HolobiontStructDerivativeOrHolobiontStruct =
            std::derived_from<T, HolobiontStruct>;

    template<typename TypeEnumType>
    class EntityFactory : public AbstractEntityFactory
    {
    public:
        EntityFactory(
            core::Application& application,
            memory::MemorySystem<TypeEnumType>& memory_system)
            : application { application },
              memory_system { memory_system }
        { }

        ~EntityFactory() override = default;

        EntityFactory& get() const
        {
            return const_cast<EntityFactory&>(*this);
        }

        template<EntityNotUniverse ChildType, typename ParentType>
        GenericParentModule* get_generic_parent_module(const Request<ParentType>& entity_request) const
        {
            ParentType* const parent = resolve_request<ParentType>(entity_request, this->get_universe().registry);

            if (parent != nullptr) [[likely]]
            {
                return parent->template get_generic_parent_module<ChildType>();
            }

            std::cerr << "ERROR: `EntityFactory::get_generic_parent_module`: `parent` is `nullptr`!\n";
            return nullptr;
        }

        template<EntityNotUniverse ApprenticeType, EntityNotUniverse MasterType>
        GenericMasterModule* get_generic_master_module(const Request<MasterType>& entity_request) const
        {
            MasterType* const master = resolve_request<MasterType>(entity_request, this->get_universe().registry);

            if (master != nullptr) [[likely]]
            {
                return master->template get_generic_master_module<ApprenticeType>();
            }

            std::cerr << "ERROR: `EntityFactory::get_generic_master_module`: `master` is `nullptr`!\n";
            return nullptr;
        }

        template<typename ChildType, typename... Requests>
        GenericParentModule* get_generic_parent_module_from_variant(const std::variant<Requests...>& variant) const
        {
            auto lambda = [this](const auto& request)
            {
                return this->template get_generic_parent_module<ChildType>(request);
            };
            return std::visit(lambda, variant);
        }

        template<typename ApprenticeType, typename... Requests>
        GenericMasterModule* get_generic_master_module_from_variant(const std::variant<Requests...>& variant) const
        {
            auto lambda = [this](const auto& request)
            {
                return this->template get_generic_master_module<ApprenticeType>(request);
            };
            return std::visit(lambda, variant);
        }

        Universe* create_universe(const UniverseStruct& universe_struct)
        {
            memory::AbstractMemoryAllocator& generic_allocator =
                    this->memory_system.template get_or_create_allocator<memory::UniverseMemoryAllocator>(
                        TypeEnumType::UNIVERSE);
            auto& allocator = static_cast<memory::UniverseMemoryAllocator&>(generic_allocator);

            this->universe = allocator.build_in(
                this->application,
                universe_struct);

            return this->universe;
        }

        Universe& get_universe() const
        {
            if (this->universe == nullptr) [[unlikely]]
            {
                throw std::runtime_error("ERROR: `EntityFactory::get_universe`: `this->universe` is `nullptr`!");
            }

            return *this->universe;
        }

        Variable* create_variable(
            const VariableStruct& variable_struct,
            data::AnyValue&& any_value) const final
        {
            memory::AbstractMemoryAllocator& generic_allocator =
                    this->memory_system.template get_or_create_allocator<memory::VariableMemoryAllocator>(
                        TypeEnumType::VARIABLE);
            auto& allocator = static_cast<memory::VariableMemoryAllocator&>(generic_allocator);

            Entity* entity_parent { nullptr };
            if (std::holds_alternative<Entity*>(variable_struct.entity_parent))
            {
                entity_parent = std::get<Entity*>(variable_struct.entity_parent);
            }
            else if (std::holds_alternative<std::string>(variable_struct.entity_parent))
            {
                entity_parent = this->get_universe().registry.get_entity(
                    std::get<std::string>(variable_struct.entity_parent));
            }

            // The `Universe&` needs to be taken from `VariableStruct`
            // because `Universe` constructor creates its `Variable`
            // instances using `EntityFactory` before `EntityFactory::create_universe`
            // has initialized `universe` member variable of `EntityFactory`.
            Variable* const variable = allocator.build_in(
                this->application,
                variable_struct.universe,
                variable_struct,
                ((entity_parent != nullptr) ? &entity_parent->parent_of_variables : nullptr),
                std::move(any_value));

            if (variable_struct.is_variable_of_universe)
            {
                // OK, this is a `Variable` of the `Universe`.

                if (!variable_struct.global_name.empty() && variable_struct.local_name.empty())
                {
                    // Only `global_name` given, OK.
                    variable->set_global_name(variable_struct.global_name);
                }
                else if (variable_struct.global_name.empty() && !variable_struct.local_name.empty())
                {
                    // Only `local_name` given, OK.
                    variable->set_local_name(variable_struct.local_name);
                }
                else if (!variable_struct.global_name.empty() && !variable_struct.local_name.empty())
                {
                    std::cerr <<
                            "ERROR: `EntityFactory::create_variable`: both global and local names given for a `Variable`\n";
                    std::cerr <<
                            "which is a child of `Universe`. For children of the `Universe` global and local names\n";
                    std::cerr << "are the same and only 1 of them can be given. No name given to this `Variable`!\n";
                }
            }
            else
            {
                // This is not a `Variable` of the `Universe`.

                variable->set_global_name(variable_struct.global_name);
                variable->set_local_name(variable_struct.local_name);
            }

            if (variable_struct.should_call_activate_callback_now)
            {
                variable->activate();
            }

            return variable;
        }

        CallbackEngine* create_callback_engine(
            const CallbackEngineStruct& callback_engine_struct) const final
        {
            return this->create_child_of_universe<
                CallbackEngine, GenericParentModule, memory::CallbackEngineMemoryAllocator, CallbackEngineStruct>(
                TypeEnumType::CALLBACK_ENGINE,
                callback_engine_struct,
                &this->get_universe().parent_of_callback_engines);
        }

        CallbackObject* create_callback_object(
            const CallbackObjectStruct& callback_object_struct) const final
        {
            return this->create_child_of_known_parent_type<
                CallbackObject, CallbackObject, CallbackEngine, memory::CallbackObjectMemoryAllocator,
                CallbackObjectStruct>(
                TypeEnumType::CALLBACK_OBJECT,
                callback_object_struct.callback_engine_parent,
                callback_object_struct);
        }

        CallbackParameter* create_callback_parameter(
            const CallbackParameterStruct& callback_parameter_struct,
            data::AnyValue&& any_value) const final
        {
            return this->create_child_of_known_parent_type<
                CallbackParameter, CallbackParameter, CallbackObject, memory::CallbackParameterMemoryAllocator,
                CallbackParameterStruct>(
                TypeEnumType::CALLBACK_PARAMETER,
                callback_parameter_struct.callback_object_parent,
                callback_parameter_struct,
                std::move(any_value));
        }

        // TODO: implement `create_window` here!

        // TODO: implement `create_widget` here!

        Ecosystem* create_ecosystem(const EcosystemStruct& ecosystem_struct) const final
        {
            return this->create_child_of_universe<
                Ecosystem, GenericParentModule, memory::EcosystemMemoryAllocator, EcosystemStruct>(
                TypeEnumType::ECOSYSTEM,
                ecosystem_struct,
                &this->get_universe().parent_of_ecosystems);
        }

        Scene* create_scene(const SceneStruct& scene_struct) const final
        {
            return this->create_child_of_universe<
                Scene, GenericParentModule, memory::SceneMemoryAllocator, SceneStruct>(
                TypeEnumType::SCENE,
                scene_struct,
                &this->get_universe().parent_of_scenes);
        }

        MovableController*
        create_movable_controller(const MovableControllerStruct& movable_controller_struct) const final
        {
            return this->template create_child_of_known_parent_type<
                MovableController, MovableController, Scene, memory::MovableControllerMemoryAllocator,
                MovableControllerStruct>(
                TypeEnumType::MOVABLE_CONTROLLER,
                movable_controller_struct.scene_parent,
                movable_controller_struct,
                this->get_generic_master_module<MovableController, CallbackEngine>(
                    movable_controller_struct.callback_engine_master));
        }

        Waypoint* create_waypoint(const WaypointStruct& waypoint_struct) const final
        {
            return this->template create_child_of_known_parent_type<
                Waypoint, Waypoint, Scene, memory::WaypointMemoryAllocator, WaypointStruct>(
                TypeEnumType::WAYPOINT,
                waypoint_struct.scene,
                waypoint_struct,
                this->get_generic_master_module<AbstractMovable, MovableController>(
                    waypoint_struct.movable_controller_master));
        }

        Camera* create_camera(const CameraStruct& camera_struct) const final
        {
            return this->template create_child_of_known_parent_type<
                Camera, Camera, Scene, memory::CameraMemoryAllocator, CameraStruct>(
                TypeEnumType::CAMERA,
                camera_struct.scene,
                camera_struct,
                this->get_generic_master_module<AbstractMovable, MovableController>(
                    camera_struct.movable_controller_master));
        }

        Camera* create_default_camera(const CameraStruct& camera_struct) const final
        {
            return this->template create_child_of_known_parent_type<
                Camera, Camera, Scene, memory::CameraMemoryAllocator, CameraStruct>(
                TypeEnumType::CAMERA,
                camera_struct.scene,
                camera_struct,
                this->get_generic_master_module<AbstractMovable, MovableController>(
                    camera_struct.movable_controller_master));
        }

        // TODO: implement `create_camera_widget` here!

        Pipeline* create_pipeline(const PipelineStruct& pipeline_struct) const final
        {
            return this->create_child_of_ecosystem_or_scene<
                Pipeline, memory::PipelineMemoryAllocator, PipelineStruct>(
                TypeEnumType::PIPELINE,
                pipeline_struct);
        }

        Material* create_material(const MaterialStruct& material_struct) const final
        {
            return this->template create_child_of_ecosystem_or_scene<
                Material, memory::MaterialMemoryAllocator, MaterialStruct>(
                TypeEnumType::MATERIAL,
                material_struct,
                this->get_generic_master_module<Material, Pipeline>(material_struct.pipeline_master));
        }

        Species* create_species(const SpeciesStruct& species_struct) const final
        {
            return this->template create_child_of_ecosystem_or_scene<
                Species, memory::SpeciesMemoryAllocator, SpeciesStruct>(
                TypeEnumType::SPECIES,
                species_struct,
                this->get_generic_master_module<Species, Material>(species_struct.material_master));
        }

        Object* create_object(const ObjectStruct& object_struct) const final
        {
            return this->create_object_derivative<
                Object, memory::ObjectMemoryAllocator, Scene, ObjectStruct>(
                TypeEnumType::OBJECT,
                object_struct.scene,
                object_struct);
        }

        Heightmap* create_heightmap(const HeightmapStruct& heightmap_struct) const final
        {
            return static_cast<Heightmap*>(this->template create_child_of_known_parent_type<
                Heightmap, Heightmap, Scene, memory::HeightmapMemoryAllocator, HeightmapStruct>(
                TypeEnumType::HEIGHTMAP,
                heightmap_struct.scene,
                heightmap_struct,
                // `MovableController` master.
                this->get_generic_master_module<AbstractMovable,
                    MovableController>(heightmap_struct.movable_controller_master)));
        }

        HeightmapSector* create_heightmap_sector(const HeightmapSectorStruct& heightmap_sector_struct) const final
        {
            return static_cast<HeightmapSector*>(this->template create_child_of_known_parent_type<
                HeightmapSector, HeightmapSector, Heightmap, memory::HeightmapSectorMemoryAllocator,
                HeightmapSectorStruct>(
                TypeEnumType::HEIGHTMAP_SECTOR,
                heightmap_sector_struct.heightmap_parent,
                heightmap_sector_struct,
                // `MovableController` master.
                this->get_generic_master_module<AbstractMovable,
                    MovableController>(heightmap_sector_struct.movable_controller_master)));
        }

        Symbiosis* create_symbiosis(const SymbiosisStruct& symbiosis_struct) const final
        {
            return this->template create_child_of_ecosystem_or_scene<
                Symbiosis, memory::SymbiosisMemoryAllocator, SymbiosisStruct>(
                TypeEnumType::SYMBIOSIS,
                symbiosis_struct,
                this->get_generic_master_module<Symbiosis, Pipeline>(symbiosis_struct.pipeline_master));
        }

        SymbiontMaterial* create_symbiont_material(const SymbiontMaterialStruct& symbiont_material_struct) const final
        {
            return this->create_child_of_known_parent_type<
                SymbiontMaterial,
                SymbiontMaterial,
                Symbiosis,
                memory::SymbiontMaterialMemoryAllocator,
                SymbiontMaterialStruct>(
                TypeEnumType::SYMBIONT_MATERIAL,
                symbiont_material_struct.symbiosis_parent,
                symbiont_material_struct);
        }

        SymbiontSpecies* create_symbiont_species(const SymbiontSpeciesStruct& symbiont_species_struct) const final
        {
            return this->create_child_of_known_parent_type<
                SymbiontSpecies, SymbiontSpecies, SymbiontMaterial, memory::SymbiontSpeciesMemoryAllocator,
                SymbiontSpeciesStruct>(
                TypeEnumType::SYMBIONT_SPECIES,
                symbiont_species_struct.symbiont_material_parent,
                symbiont_species_struct);
        }

        Ability* create_ability(const AbilityStruct& ability_struct) const final
        {
            memory::AbstractMemoryAllocator& generic_allocator =
                    this->memory_system.template get_or_create_allocator<memory::AbilityMemoryAllocator>(
                        TypeEnumType::ABILITY);
            auto& allocator = static_cast<memory::AbilityMemoryAllocator&>(generic_allocator);

            return allocator.build_in(
                this->application,
                this->get_universe(),
                ability_struct,
                this->get_generic_parent_module<Ability, Symbiosis>(ability_struct.symbiosis_parent));
        }

        Holobiont* create_holobiont(const HolobiontStruct& holobiont_struct) const final
        {
            return this->create_holobiont_derivative<
                Holobiont, memory::HolobiontMemoryAllocator, Scene, HolobiontStruct>(
                TypeEnumType::HOLOBIONT,
                holobiont_struct.scene,
                holobiont_struct);
        }

        Biont* create_biont(const BiontStruct& biont_struct) const final
        {
            memory::AbstractMemoryAllocator& generic_allocator =
                    this->memory_system.template get_or_create_allocator<memory::BiontMemoryAllocator>(
                        TypeEnumType::BIONT);
            auto& allocator = static_cast<memory::BiontMemoryAllocator&>(generic_allocator);

            return allocator.build_in(
                this->application,
                this->get_universe(),
                biont_struct,
                this->get_generic_parent_module<Biont, Holobiont>(biont_struct.holobiont_parent),
                this->get_generic_master_module<Biont, SymbiontSpecies>(biont_struct.symbiont_species_master));
        }

        Skill* create_skill(const SkillStruct& skill_struct) const final
        {
            memory::AbstractMemoryAllocator& generic_allocator =
                    this->memory_system.template get_or_create_allocator<memory::SkillMemoryAllocator>(
                        TypeEnumType::SKILL);
            auto& allocator = static_cast<memory::SkillMemoryAllocator&>(generic_allocator);

            return allocator.build_in(
                this->application,
                this->get_universe(),
                skill_struct,
                this->get_generic_parent_module<Skill, Holobiont>(skill_struct.holobiont_parent));
        }

        ShapeshifterTransformation* create_shapeshifter_transformation(
            const ShapeshifterTransformationStruct& shapeshifter_transformation_struct) const final
        {
            return this->create_child_of_known_parent_type<
                ShapeshifterTransformation, ShapeshifterTransformation, Material,
                memory::ShapeshifterTransformationMemoryAllocator,
                ShapeshifterTransformationStruct>(
                TypeEnumType::SHAPESHIFTER_TRANSFORMATION,
                shapeshifter_transformation_struct.material_parent,
                shapeshifter_transformation_struct);
        }

        ShapeshifterSequence* create_shapeshifter_sequence(
            const ShapeshifterSequenceStruct& shapeshifter_sequence_struct) const final
        {
            return this->create_child_of_known_parent_type<
                ShapeshifterSequence, ShapeshifterSequence, ShapeshifterTransformation,
                memory::ShapeshifterSequenceMemoryAllocator,
                ShapeshifterSequenceStruct>(
                TypeEnumType::SHAPESHIFTER_SEQUENCE,
                shapeshifter_sequence_struct.shapeshifter_transformation_parent,
                shapeshifter_sequence_struct);
        }

        ShapeshifterForm* create_shapeshifter_form(
            const ShapeshifterFormStruct& shapeshifter_form_struct) const final
        {
            return this->create_child_of_known_parent_type<
                ShapeshifterForm, ShapeshifterForm, ShapeshifterTransformation, memory::ShapeshifterFormMemoryAllocator,
                ShapeshifterFormStruct>(
                TypeEnumType::SHAPESHIFTER_FORM,
                shapeshifter_form_struct.shapeshifter_transformation_parent,
                shapeshifter_form_struct);
        }

        Shapeshifter* create_shapeshifter(const ShapeshifterStruct& shapeshifter_struct) const final
        {
            return this->template create_child_of_known_parent_type<
                Shapeshifter, Shapeshifter, Scene, memory::ShapeshifterMemoryAllocator, ShapeshifterStruct>(
                TypeEnumType::SHAPESHIFTER,
                shapeshifter_struct.scene,
                shapeshifter_struct,
                // `MovableController` master.
                this->get_generic_master_module<AbstractMovable, MovableController>(
                    shapeshifter_struct.movable_controller_master),
                // `ShapeshifterSequence` master.
                this->get_generic_master_module<Shapeshifter, ShapeshifterSequence>(
                    shapeshifter_struct.shapeshifter_sequence_master));
        }

        Font2d* create_font_2d(const FontStruct& font_struct) const final
        {
            return this->create_child_of_universe<
                Font2d, GenericParentModule, memory::Font2dMemoryAllocator, FontStruct>(
                TypeEnumType::FONT_2D,
                font_struct,
                &this->get_universe().parent_of_font_2ds);
        }

        Text2d* create_text_2d(const TextStruct& text_struct) const final
        {
            return this->create_child_of_known_parent_type<
                Text2d, Text2d, Font2d, memory::Text2dMemoryAllocator, TextStruct>(
                TypeEnumType::TEXT_2D,
                text_struct.font_2d_parent,
                text_struct);
        }

        VectorFont* create_vector_font(const VectorFontStruct& vector_font_struct) const final
        {
            return this->create_child_of_known_parent_type<
                VectorFont, VectorFont, Material, memory::VectorFontMemoryAllocator, VectorFontStruct>(
                TypeEnumType::VECTOR_FONT,
                vector_font_struct.material_parent,
                vector_font_struct);
        }

        Glyph* create_glyph(const GlyphStruct& glyph_struct) const final
        {
            return this->template create_child_of_known_parent_type<
                Glyph, Glyph, VectorFont, memory::GlyphMemoryAllocator, GlyphStruct>(
                TypeEnumType::GLYPH,
                glyph_struct.vector_font_parent,
                glyph_struct,
                this->get_generic_master_module<Glyph, Material>(glyph_struct.material_master));
        }

        GlyphObject* create_glyph_object(const GlyphObjectStruct& glyph_object_struct) const final
        {
            return this->template create_child_of_known_parent_type<
                GlyphObject, GlyphObject, Scene, memory::GlyphObjectMemoryAllocator, GlyphObjectStruct>(
                TypeEnumType::GLYPH_OBJECT,
                glyph_object_struct.scene_parent,
                glyph_object_struct,
                this->get_generic_master_module<GlyphObject, Glyph>(glyph_object_struct.glyph_master),
                this->get_generic_master_module<GlyphObject, Text3d>(glyph_object_struct.text_3d_master));
        }

        Text3d* create_text_3d(const Text3dStruct& text_3d_struct) const final
        {
            return this->template create_child_of_known_parent_type<
                Text3d, Text3d, Scene, memory::Text3dMemoryAllocator, Text3dStruct>(
                TypeEnumType::TEXT_3D,
                text_3d_struct.scene,
                text_3d_struct,
                this->get_generic_master_module<AbstractMovable, MovableController>(
                    text_3d_struct.movable_controller_master),
                this->get_generic_master_module<Text3d, VectorFont>(text_3d_struct.vector_font_master));
        }

        InputMode* create_input_mode(const InputModeStruct& input_mode_struct) const final
        {
            return this->template create_child_of_universe<
                InputMode, ParentOfInputModesModule, memory::InputModeMemoryAllocator, InputModeStruct>(
                TypeEnumType::INPUT_MODE,
                input_mode_struct,
                &this->get_universe().parent_of_input_modes,
                this->get_generic_master_module<InputMode, Console>(input_mode_struct.console_master));
        }

        // TODO: implement `create_key_binding` here!

        // TODO: implement `create_playlist` here!

        AudioTrack* create_audio_track(const AudioTrackStruct& audio_track_struct) const final
        {
            return this->create_child_of_universe<
                AudioTrack, GenericParentModule, memory::AudioTrackMemoryAllocator, AudioTrackStruct>(
                TypeEnumType::AUDIO_TRACK,
                audio_track_struct,
                &this->get_universe().parent_of_audio_tracks);
        }

        Console* create_console(const ConsoleStruct& console_struct) const final
        {
            return this->template create_child_of_universe<
                Console, GenericParentModule, memory::ConsoleMemoryAllocator, ConsoleStruct>(
                TypeEnumType::CONSOLE,
                console_struct,
                &this->get_universe().parent_of_consoles,
                this->get_generic_master_module<Console, Font2d>(console_struct.font_2d_master));
        }

        ConsoleCallbackEngine* create_console_callback_engine(
            const ConsoleCallbackEngineStruct& console_callback_engine_struct) const final
        {
            return this->create_child_of_known_parent_type<
                ConsoleCallbackEngine, ConsoleCallbackEngine, Console, memory::ConsoleCallbackEngineMemoryAllocator,
                ConsoleCallbackEngineStruct>(
                TypeEnumType::CONSOLE_CALLBACK_ENGINE,
                console_callback_engine_struct.console_parent,
                console_callback_engine_struct);
        }

        ConsoleCallbackObject* create_console_callback_object(
            const ConsoleCallbackObjectStruct& console_callback_object_struct) const final
        {
            return this->create_child_of_known_parent_type<
                ConsoleCallbackObject, ConsoleCallbackObject, ConsoleCallbackEngine,
                memory::ConsoleCallbackObjectMemoryAllocator,
                ConsoleCallbackObjectStruct>(
                TypeEnumType::CONSOLE_CALLBACK_OBJECT,
                console_callback_object_struct.console_callback_engine_parent,
                console_callback_object_struct);
        }

        ConsoleCallbackParameter* create_console_callback_parameter(
            const ConsoleCallbackParameterStruct& console_callback_parameter_struct,
            const data::AnyValue& any_value) const final
        {
            return this->create_child_of_known_parent_type<
                ConsoleCallbackParameter, ConsoleCallbackParameter, ConsoleCallbackObject,
                memory::ConsoleCallbackParameterMemoryAllocator,
                ConsoleCallbackParameterStruct>(
                TypeEnumType::CONSOLE_CALLBACK_PARAMETER,
                console_callback_parameter_struct.console_callback_object_parent,
                console_callback_parameter_struct,
                any_value);
        }

        // TODO: implement `create_graph` here!

        // TODO: implement `create_node` here!

        ComputeTask* create_compute_task(const ComputeTaskStruct& compute_task_struct) const final
        {
            return this->create_child_of_known_parent_type<
                ComputeTask, ComputeTask, Pipeline, memory::ComputeTaskMemoryAllocator, ComputeTaskStruct>(
                TypeEnumType::COMPUTE_TASK,
                compute_task_struct.pipeline_parent,
                compute_task_struct);
        }

        ConsoleLispFunction* create_console_lisp_function(
            const ConsoleLispFunctionStruct& console_lisp_function_struct) const final
        {
            return this->create_child_of_known_parent_type<
                ConsoleLispFunction, ConsoleLispFunction, Console, memory::ConsoleLispFunctionMemoryAllocator,
                ConsoleLispFunctionStruct>(
                TypeEnumType::CONSOLE_LISP_FUNCTION,
                console_lisp_function_struct.console_parent,
                console_lisp_function_struct);
        }

        template<typename... Args>
        AbstractConsoleLispFunctionOverload* create_console_lisp_function_overload(
            const std::string& name,
            const Request<Console>& console_request,
            std::optional<data::AnyValue> (*callback)(Args...))
        {
            Console* const console = resolve_request<Console>(console_request, this->get_universe().registry);

            if (console == nullptr)
            {
                std::cerr << "ERROR: `EntityFactory::create_console_lisp_function_overload`: `console` is `nullptr`!\n";
                return nullptr;
            }

            Entity* const console_lisp_function_entity = this->get_universe().get_entity(name);

            ConsoleLispFunction* console_lisp_function = nullptr;

            if (console_lisp_function_entity == nullptr)
            {
                // There was not any `Entity` with that name.
                const ConsoleLispFunctionStruct console_lisp_function_struct { Request(console) };
                console_lisp_function = this->create_console_lisp_function(console_lisp_function_struct);

                if (console_lisp_function == nullptr)
                {
                    // Creating `ConsoleLispFunction` failed.
                    std::cerr <<
                            "ERROR: `EntityFactory::create_console_lisp_function_overload`: creating `ConsoleLispFunction` failed!\n";
                    return nullptr;
                }

                // OK, set a name for the newly created `ConsoleLispFunction`.
                console_lisp_function->set_global_name(name);
            }
            else
            {
                console_lisp_function = dynamic_cast<ConsoleLispFunction*>(console_lisp_function_entity);

                if (console_lisp_function == nullptr)
                {
                    // The name is in use and the `Entity` is not a `ConsoleLispFunction`.
                    std::cerr <<
                            "ERROR: `EntityFactory::create_console_lisp_function_overload`: referred `Entity` is not a `ConsoleLispFunction`!\n";
                    return nullptr;
                }
            }

            memory::AbstractMemoryAllocator& generic_allocator =
                    this->memory_system.template get_or_create_allocator<
                        memory::GenericConsoleLispFunctionOverloadMemoryAllocator>(
                        TypeEnumType::GENERIC_CONSOLE_LISP_FUNCTION_OVERLOAD);

            auto& allocator =
                    static_cast<memory::GenericConsoleLispFunctionOverloadMemoryAllocator&>(generic_allocator);

            AbstractConsoleLispFunctionOverload* const abstract_console_lisp_function_overload = allocator.build_in(
                this->application,
                this->get_universe(),
                &console_lisp_function->parent_of_generic_console_lisp_function_overloads,
                callback);
            abstract_console_lisp_function_overload->set_global_name(name);
            return abstract_console_lisp_function_overload;
        }

        ConsoleLispSpecialForm* create_console_lisp_special_form(
            const ConsoleLispSpecialFormStruct& console_lisp_special_form_struct) const final
        {
            return this->create_child_of_known_parent_type<
                ConsoleLispSpecialForm, ConsoleLispSpecialForm, Console, memory::ConsoleLispSpecialFormMemoryAllocator,
                ConsoleLispSpecialFormStruct>(
                TypeEnumType::CONSOLE_LISP_SPECIAL_FORM,
                console_lisp_special_form_struct.console_parent,
                console_lisp_special_form_struct);
        }

        template<typename... Args>
        AbstractConsoleLispSpecialFormOverload* create_console_lisp_special_form_overload(
            const lisp::SpecialFormType special_form_type,
            const std::string& name,
            const Request<Console>& console_request,
            std::optional<data::AnyValue> (*callback)(Args...))
        {
            Console* const console = resolve_request<Console>(console_request, this->get_universe().registry);

            if (console == nullptr)
            {
                std::cerr <<
                        "ERROR: `EntityFactory::create_console_lisp_special_form_overload`: `console` is `nullptr`!\n";
                return nullptr;
            }

            Entity* const console_lisp_special_form_entity = this->get_universe().get_entity(name);

            ConsoleLispSpecialForm* console_lisp_special_form = nullptr;

            if (console_lisp_special_form_entity == nullptr)
            {
                // There was not any `Entity` with that name.
                const ConsoleLispSpecialFormStruct console_lisp_special_form_struct { Request(console), special_form_type };
                console_lisp_special_form = this->create_console_lisp_special_form(console_lisp_special_form_struct);

                if (console_lisp_special_form == nullptr)
                {
                    // Creating `ConsoleLispSpecialForm` failed.
                    std::cerr <<
                            "ERROR: `EntityFactory::create_console_lisp_special_form_overload`: creating `ConsoleLispSpecialForm` failed!\n";
                    return nullptr;
                }

                // OK, set a name for the newly created `ConsoleLispSpecialForm`.
                console_lisp_special_form->set_global_name(name);
            }
            else
            {
                console_lisp_special_form = dynamic_cast<ConsoleLispSpecialForm*>(console_lisp_special_form_entity);

                if (console_lisp_special_form == nullptr)
                {
                    // The name is in use and the `Entity` is not a `ConsoleLispSpecialForm`.
                    std::cerr <<
                            "ERROR: `EntityFactory::create_console_lisp_special_form_overload`: referred `Entity` is not a `ConsoleLispSpecialForm`!\n";
                    return nullptr;
                }
            }

            memory::AbstractMemoryAllocator& generic_allocator =
                    this->memory_system.template get_or_create_allocator<
                        memory::GenericConsoleLispSpecialFormOverloadMemoryAllocator>(
                        TypeEnumType::GENERIC_CONSOLE_LISP_SPECIAL_FORM_OVERLOAD);

            auto& allocator =
                    static_cast<memory::GenericConsoleLispSpecialFormOverloadMemoryAllocator&>(generic_allocator);

            AbstractConsoleLispSpecialFormOverload* const abstract_console_lisp_special_form_overload = allocator.
                    build_in(
                        this->application,
                        this->get_universe(),
                        &console_lisp_special_form->parent_of_generic_console_lisp_special_form_overloads,
                        callback);
            abstract_console_lisp_special_form_overload->set_global_name(name);
            return abstract_console_lisp_special_form_overload;
        }

        template<EcosystemDerivative T, typename EcosystemDerivativeMemoryAllocator,
            EcosystemStructDerivativeOrEcosystemStruct EcosystemDerivativeStruct, typename... ModuleArgs>
        T* create_ecosystem_derivative(
            TypeEnumType ecosystem_derivative_type,
            const EcosystemDerivativeStruct& ecosystem_derivative_struct,
            ModuleArgs&&... module_args) const
        {
            return static_cast<T*>(this->template create_child_of_known_parent_type<
                T, Ecosystem, Universe, EcosystemDerivativeMemoryAllocator, EcosystemDerivativeStruct>(
                ecosystem_derivative_type,
                Request<Universe>(&this->get_universe()),
                ecosystem_derivative_struct,
                // Feature modules.
                std::forward<ModuleArgs>(module_args)...));
        }

        template<SceneDerivative T, typename SceneDerivativeMemoryAllocator,
            SceneStructDerivativeOrSceneStruct SceneDerivativeStruct, typename... ModuleArgs>
        T* create_scene_derivative(
            TypeEnumType scene_derivative_type,
            const SceneDerivativeStruct& scene_derivative_struct,
            ModuleArgs&&... module_args) const
        {
            return static_cast<T*>(this->template create_child_of_known_parent_type<
                T, Scene, Universe, SceneDerivativeMemoryAllocator, SceneDerivativeStruct>(
                scene_derivative_type,
                Request<Universe>(&this->get_universe()),
                scene_derivative_struct,
                // Feature modules.
                std::forward<ModuleArgs>(module_args)...));
        }

        template<ObjectOrObjectDerivative T,
            typename ObjectDerivativeMemoryAllocator,
            SceneOrSceneDerivative SceneType,
            ObjectStructDerivativeOrObjectStruct ObjectDerivativeStruct,
            typename... ModuleArgs>
        T* create_object_derivative(
            TypeEnumType object_derivative_type,
            const Request<SceneType>& scene,
            const ObjectDerivativeStruct& object_derivative_struct,
            ModuleArgs&&... module_args) const
        {
            T* const object_derivative = static_cast<T*>(this->template create_child_of_known_parent_type<
                T, T, SceneType, ObjectDerivativeMemoryAllocator, ObjectDerivativeStruct>(
                object_derivative_type,
                scene,
                object_derivative_struct,
                this->get_generic_master_module<AbstractMovable, MovableController>(
                    object_derivative_struct.movable_controller_master),
                this->get_generic_master_module<Object, Species>(object_derivative_struct.species_master),
                std::forward<ModuleArgs>(module_args)...));

            return object_derivative;
        }

        template<ObjectOrObjectDerivative T,
            typename ObjectDerivativeMemoryAllocator,
            typename ShapeType,
            SceneOrSceneDerivative SceneType,
            ObjectStructDerivativeOrObjectStruct ObjectDerivativeStruct,
            typename... ModuleArgs>
        T* create_object_derivative_with_body(
            TypeEnumType object_derivative_type,
            const Request<SceneType>& scene,
            const ObjectDerivativeStruct& object_derivative_struct,
            ModuleArgs&&... module_args) const
        {
            T* const object_derivative = static_cast<T*>(this->template create_child_of_known_parent_type<
                T, T, SceneType, ObjectDerivativeMemoryAllocator, ObjectDerivativeStruct>(
                object_derivative_type,
                scene,
                object_derivative_struct,
                this->get_generic_master_module<AbstractMovable, MovableController>(
                    object_derivative_struct.movable_controller_master),
                this->get_generic_master_module<Object, Species>(object_derivative_struct.species_master),
                this->get_generic_master_module<AbstractMovable, ShapeType>(
                    object_derivative_struct.sphere_shape_master),
                std::forward<ModuleArgs>(module_args)...));

            return object_derivative;
        }

        template<HolobiontOrHolobiontDerivative T,
            typename HolobiontDerivativeMemoryAllocator,
            SceneOrSceneDerivative SceneType,
            HolobiontStructDerivativeOrHolobiontStruct HolobiontDerivativeStruct, typename... ModuleArgs>
        T* create_holobiont_derivative(
            TypeEnumType holobiont_derivative_type,
            const Request<SceneType>& scene,
            const HolobiontDerivativeStruct& holobiont_derivative_struct,
            ModuleArgs&&... module_args) const
        {
            T* const holobiont_derivative = static_cast<T*>(this->template create_child_of_known_parent_type<
                T, T, SceneType, HolobiontDerivativeMemoryAllocator, HolobiontDerivativeStruct>(
                holobiont_derivative_type,
                scene,
                holobiont_derivative_struct,
                this->get_generic_master_module<AbstractMovable, MovableController>(
                    holobiont_derivative_struct.movable_controller_master),
                this->get_generic_master_module<Holobiont, Symbiosis>(holobiont_derivative_struct.symbiosis_master),
                std::forward<ModuleArgs>(module_args)...));

            if (holobiont_derivative != nullptr)
            {
                Holobiont::create_bionts(*holobiont_derivative,
                                         holobiont_derivative_struct.should_render_bionts_vector);
            }

            return holobiont_derivative;
        }

        template<HolobiontOrHolobiontDerivative T,
            typename HolobiontDerivativeMemoryAllocator,
            typename ShapeType,
            SceneOrSceneDerivative SceneType,
            HolobiontStructDerivativeOrHolobiontStruct HolobiontDerivativeStruct, typename... ModuleArgs>
        T* create_holobiont_derivative_with_body(
            TypeEnumType holobiont_derivative_type,
            const Request<SceneType>& scene,
            const HolobiontDerivativeStruct& holobiont_derivative_struct,
            ModuleArgs&&... module_args) const
        {
            T* const holobiont_derivative = static_cast<T*>(this->template create_child_of_known_parent_type<
                T, T, SceneType, HolobiontDerivativeMemoryAllocator, HolobiontDerivativeStruct>(
                holobiont_derivative_type,
                scene,
                holobiont_derivative_struct,
                this->get_generic_master_module<AbstractMovable, MovableController>(
                    holobiont_derivative_struct.movable_controller_master),
                this->get_generic_master_module<Holobiont, Symbiosis>(holobiont_derivative_struct.symbiosis_master),
                this->get_generic_master_module<AbstractMovable, ShapeType>(
                    holobiont_derivative_struct.sphere_shape_master),
                std::forward<ModuleArgs>(module_args)...));

            if (holobiont_derivative != nullptr)
            {
                Holobiont::create_bionts(*holobiont_derivative,
                                         holobiont_derivative_struct.should_render_bionts_vector);
            }

            return holobiont_derivative;
        }

        template<EntityNotUniverse T, typename TypeAllocator, typename DataStruct, typename... Args>
        T* create_custom_entity_derivative(
            const TypeEnumType type,
            const DataStruct& data_struct,
            GenericParentModule* const generic_parent_module,
            Args&&... args) const
        {
            memory::AbstractMemoryAllocator& generic_allocator =
                    this->memory_system.template get_or_create_allocator<TypeAllocator>(type);
            auto& allocator = static_cast<TypeAllocator&>(generic_allocator);

            T* instance = allocator.build_in(
                this->application,
                this->get_universe(),
                data_struct,
                generic_parent_module,
                std::forward<Args>(args)...);

            instance->set_global_name(data_struct.global_name);
            instance->set_local_name(data_struct.local_name);
            return instance;
        }

    private:
        template<EntityNotUniverse T, typename ParentModuleType, typename TypeAllocator, typename DataStruct,
            typename... Args>
        T* create_child_of_universe(
            const TypeEnumType type,
            const DataStruct& data_struct,
            ParentModuleType* const parent_module,
            Args&&... args) const
        {
            memory::AbstractMemoryAllocator& generic_allocator =
                    this->memory_system.template get_or_create_allocator<TypeAllocator>(type);
            auto& allocator = static_cast<TypeAllocator&>(generic_allocator);

            T* const instance = allocator.build_in(
                this->application,
                this->get_universe(),
                data_struct,
                parent_module,
                std::forward<Args>(args)...);

            if (!data_struct.global_name.empty() && data_struct.local_name.empty())
            {
                // Only `global_name` given, OK.
                instance->set_global_name(data_struct.global_name);
            }
            else if (data_struct.global_name.empty() && !data_struct.local_name.empty())
            {
                // Only `local_name` given, OK.
                instance->set_local_name(data_struct.local_name);
            }
            else if (!data_struct.global_name.empty() && !data_struct.local_name.empty())
            {
                std::cerr <<
                        "ERROR: `EntityFactory::create_child_of_universe`: both global and local names given for type: "
                        << instance->get_type() << "\n";
                std::cerr <<
                        "which is a child of `Universe`. For children of the `Universe` global and local names\n";
                std::cerr <<
                        "are the same and only 1 of them can be given. No name given to this instance of type: " <<
                        instance->get_type() << " !\n";
            }

            return instance;
        }

        template<EntityNotUniverse T, typename TypeAllocator, typename DataStruct, typename... Args>
        T* create_child_of_ecosystem_or_scene(
            const TypeEnumType type,
            const DataStruct& data_struct,
            Args&&... args) const
        {
            memory::AbstractMemoryAllocator& generic_allocator =
                    this->memory_system.template get_or_create_allocator<TypeAllocator>(type);
            auto& allocator = static_cast<TypeAllocator&>(generic_allocator);

            T* instance = allocator.build_in(
                this->application,
                this->get_universe(),
                data_struct,
                this->template get_generic_parent_module_from_variant<T>(data_struct.parent),
                std::forward<Args>(args)...);

            instance->set_global_name(data_struct.global_name);
            instance->set_local_name(data_struct.local_name);
            return instance;
        }

        template<EntityNotUniverse DerivedType, EntityNotUniverse ChildType, typename ParentType,
            typename TypeAllocator, typename DataStruct, typename... Args>
        DerivedType* create_child_of_known_parent_type(
            const TypeEnumType allocator_type,
            const Request<ParentType>& parent,
            const DataStruct& data_struct,
            Args&&... args) const
        {
            // Create an instance of a derived class of `Entity`.
            // The type of the `Entity` must not be `Universe`.
            // The type of the parent of the `Entity` must not be `Universe`.

            memory::AbstractMemoryAllocator& generic_allocator =
                    this->memory_system.template get_or_create_allocator<TypeAllocator>(allocator_type);
            auto& allocator = static_cast<TypeAllocator&>(generic_allocator);

            DerivedType* const instance = allocator.build_in(
                this->application,
                this->get_universe(),
                data_struct,
                this->get_generic_parent_module<ChildType, ParentType>(parent),
                std::forward<Args>(args)...);

            instance->set_global_name(data_struct.global_name);
            instance->set_local_name(data_struct.local_name);
            return instance;
        }

        core::Application& application;
        memory::MemorySystem<TypeEnumType>& memory_system;
        Universe* universe { nullptr };
    };
}

#endif
