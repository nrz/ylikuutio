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

#include "broad_phase_layer_interface_impl.hpp"
#include "broad_phase_layers.hpp"

#include "Jolt/Jolt.h"
#include "Jolt/Physics/Collision/BroadPhase/BroadPhaseLayer.h"

namespace yli::physics
{
    BroadPhaseLayerInterfaceImpl::BroadPhaseLayerInterfaceImpl()
    {
        this->object_to_broad_phase[layers::NON_MOVING] = broad_phase_layers::NON_MOVING;
        this->object_to_broad_phase[layers::MOVING] = broad_phase_layers::MOVING;
    }

    [[nodiscard]] unsigned int BroadPhaseLayerInterfaceImpl::GetNumBroadPhaseLayers() const
    {
        return broad_phase_layers::NUM_LAYERS;
    }

    [[nodiscard]] JPH::BroadPhaseLayer BroadPhaseLayerInterfaceImpl::GetBroadPhaseLayer(JPH::ObjectLayer inLayer) const
    {
        JPH_ASSERT(inLayer < layers::NUM_LAYERS);
        return this->object_to_broad_phase[inLayer];
    }

#if defined(JPH_EXTERNAL_PROFILE) || defined(JPH_PROFILE_ENABLED)
    [[nodiscard]] const char* BroadPhaseLayerInterfaceImpl::GetBroadPhaseLayerName(JPH::BroadPhaseLayer inLayer) const
    {
        switch (static_cast<JPH::BroadPhaseLayer::Type>(inLayer))
        {
            case static_cast<JPH::BroadPhaseLayer::Type>(broad_phase_layers::NON_MOVING):
            {
                return "NON_MOVING";
            }
            case static_cast<JPH::BroadPhaseLayer::Type>(broad_phase_layers::MOVING):
            {
                return "MOVING";
            }
            default:
            {
                JPH_ASSERT(false);
                return "INVALID";
            }
        }
    }
#endif
}
