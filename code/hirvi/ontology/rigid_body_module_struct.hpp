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

#ifndef YLIKUUTIO_ONTOLOGY_RIGID_BODY_STRUCT_HPP_INCLUDED
#define YLIKUUTIO_ONTOLOGY_RIGID_BODY_STRUCT_HPP_INCLUDED

#include "sphere_shape.hpp"
#include "code/ylikuutio/ontology/request.hpp"

#include "Jolt/Jolt.h"
#include "Jolt/Math/Real.h"
#include "Jolt/Math/Quat.h"
#include "Jolt/Physics/Body/MotionType.h"
#include "Jolt/Physics/Collision/ObjectLayer.h"

// Include standard headers
#include <utility> // std::move

namespace hirvi::ontology
{
    struct RigidBodyModuleStruct
    {
        explicit RigidBodyModuleStruct(
            yli::ontology::Request<SphereShape>&& sphere_shape_master,
            const JPH::RVec3& cartesian,
            const JPH::Quat& rotation,
            const JPH::EMotionType& motion_type,
            const JPH::ObjectLayer& object_layer)
            : sphere_shape_master { std::move(sphere_shape_master) },
              cartesian { cartesian },
              rotation { rotation },
              motion_type { motion_type },
              object_layer { object_layer }
        { }

        const yli::ontology::Request<SphereShape> sphere_shape_master;
        const JPH::RVec3 cartesian;
        const JPH::Quat rotation;
        const JPH::EMotionType motion_type;
        const JPH::ObjectLayer object_layer;
    };
}

#endif
