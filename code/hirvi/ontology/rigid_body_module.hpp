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

#ifndef HIRVI_ONTOLOGY_RIGID_BODY_MODULE_HPP_INCLUDED
#define HIRVI_ONTOLOGY_RIGID_BODY_MODULE_HPP_INCLUDED

#include "code/ylikuutio/ontology/apprentice_module.hpp"

#include "Jolt/Jolt.h"
#include "Jolt/Physics/Body/BodyID.h"

namespace JPH
{
    class BodyInterface;
}

namespace hirvi::ontology
{
    struct RigidBodyModuleStruct;

    class RigidBodyModule : public yli::ontology::ApprenticeModule
    {
    public:
        explicit RigidBodyModule(const RigidBodyModuleStruct& rigid_body_module_struct,
                                 yli::ontology::GenericMasterModule* sphere_master,
                                 yli::ontology::Entity* abstract_movable);

        ~RigidBodyModule() override;
    private:
        JPH::BodyInterface* jph_body_interface { nullptr };
        JPH::BodyID jph_body_id;
    };
}

#endif
