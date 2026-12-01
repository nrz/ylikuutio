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

#ifndef HIRVI_ONTOLOGY_HIRVI_ECOSYSTEM_STRUCT_HPP_INCLUDED
#define HIRVI_ONTOLOGY_HIRVI_ECOSYSTEM_STRUCT_HPP_INCLUDED

#include "code/ylikuutio/ontology/ecosystem_struct.hpp"
#include "police_control_center_struct.hpp"
#include "sphere_shape_struct.hpp"

// Include standard headers
#include <vector> // std::vector

namespace hirvi::ontology
{
    struct HirviEcosystemStruct final : yli::ontology::EcosystemStruct
    {
        HirviEcosystemStruct()
        = default;

        std::vector<SphereShapeStruct> sphere_shape_structs;
        std::vector<PoliceControlCenterStruct> police_control_center_structs;
    };
}

#endif
