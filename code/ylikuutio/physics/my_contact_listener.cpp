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

#include "my_contact_listener.hpp"

#include "Jolt/Jolt.h"
#include "Jolt/Physics/Collision/ContactListener.h"

namespace yli::physics
{
    JPH::ValidateResult MyContactListener::OnContactValidate(const JPH::Body& inBody1,
                                                             const JPH::Body& inBody2,
                                                             JPH::RVec3Arg inBaseOffset,
                                                             const JPH::CollideShapeResult& inCollisionResult)
    {
        return JPH::ValidateResult::AcceptAllContactsForThisBodyPair;
    }

    void MyContactListener::OnContactAdded(const JPH::Body& inBody1,
                                           const JPH::Body& inBody2,
                                           const JPH::ContactManifold& inManifold,
                                           JPH::ContactSettings& ioSettings)
    {
        // TODO.
    }

    void MyContactListener::OnContactPersisted(const JPH::Body& inBody1,
                                               const JPH::Body& inBody2,
                                               const JPH::ContactManifold& inManifold,
                                               JPH::ContactSettings& ioSettings)
    {
        // TODO.
    }

    void MyContactListener::OnContactRemoved(const JPH::SubShapeIDPair& inSubShapePair)
    {
        // TODO.
    }
}
