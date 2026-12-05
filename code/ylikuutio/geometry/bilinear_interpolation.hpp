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

#ifndef YLIKUUTIO_GEOMETRY_BILINEAR_INTERPOLATION_HPP_INCLUDED
#define YLIKUUTIO_GEOMETRY_BILINEAR_INTERPOLATION_HPP_INCLUDED

#include "bilinear_interpolation_struct.hpp"

// Include standard headers
#include <cmath>    // std::floor
#include <cstddef>  // std::ptrdiff_t, std::size_t
#include <iostream> // std::cerr
#include <vector>   // std::vector

namespace yli::geometry
{
    template<typename T1>
    float sample_2d(
        const T1* source_image,
        const float image_width,
        const float /* image_height */,
        const float x,
        const float y)
    {
        // (x,y) coordinates.
        // First texel extends from (0, 0) to (1, 1).
        // Sampling is always done from the center of the texel.

        const float floor_x = std::floor(x);
        const float floor_y = std::floor(y);

        const float weight_x0 =
                (x - floor_x >= 0.5f ? 1.0f - (x - floor_x - 0.5f) : 0.5f - (x - floor_x)); // 0 <= weight_x0 <= 1
        const float weight_x1 =
                1.0f - weight_x0;                                                           // 0 <= weight_x1 <= 1

        const float weight_y0 =
                (y - floor_y >= 0.5f ? 1.0f - (y - floor_y - 0.5f) : 0.5f - (y - floor_y)); // 0 <= weight_y0 <= 1
        const float weight_y1 =
                1.0f - weight_y0;                                                           // 0 <= weight_y1 <= 1

        const std::size_t x0 = (x - floor_x >= 0.5f
                                    ? static_cast<std::size_t>(floor_x)
                                    : static_cast<std::size_t>(floor_x - 1));
        const std::size_t x1 = (x - floor_x <= 0.5f
                                    ? static_cast<std::size_t>(floor_x)
                                    : static_cast<std::size_t>(floor_x + 1));

        const std::size_t z0 = (y - floor_y >= 0.5f
                                    ? static_cast<std::size_t>(floor_y)
                                    : static_cast<std::size_t>(floor_y - 1));
        const std::size_t z1 = (y - floor_y <= 0.5f
                                    ? static_cast<std::size_t>(floor_y)
                                    : static_cast<std::size_t>(floor_y + 1));

        const auto data_sw_ptrdiff_t =
                static_cast<ptrdiff_t>(image_width * static_cast<float>(z0) + static_cast<float>(x0)); // southwest.
        const auto data_se_ptrdiff_t =
                static_cast<ptrdiff_t>(image_width * static_cast<float>(z0) + static_cast<float>(x1)); // southeast.
        const auto data_nw_ptrdiff_t =
                static_cast<ptrdiff_t>(image_width * static_cast<float>(z1) + static_cast<float>(x0)); // northwest.
        const auto data_ne_ptrdiff_t =
                static_cast<ptrdiff_t>(image_width * static_cast<float>(z1) + static_cast<float>(x1)); // northeast.
        const auto data_sw = static_cast<float>(*(source_image + data_sw_ptrdiff_t));
        const auto data_se = static_cast<float>(*(source_image + data_se_ptrdiff_t));
        const auto data_nw = static_cast<float>(*(source_image + data_nw_ptrdiff_t));
        const auto data_ne = static_cast<float>(*(source_image + data_ne_ptrdiff_t));

        // Interpolate.
        return weight_x0 * weight_y0 * data_sw +
               weight_x1 * weight_y0 * data_se +
               weight_x0 * weight_y1 * data_nw +
               weight_x1 * weight_y1 * data_ne;
    }

    template<typename T1>
    std::vector<float> interpolate_bilinearly(
        const T1* source_image,
        const BilinearInterpolationStruct& bilinear_interpolation_struct)
    {
        const std::size_t& input_image_width = bilinear_interpolation_struct.input_image_width;

        if (input_image_width == 0)
        {
            std::cerr << "ERROR: `yli::geometry::interpolate_bilinearly`: the value of `input_image_width` is 0.\n";
            return {};
        }

        const std::size_t& input_image_height = bilinear_interpolation_struct.input_image_height;

        if (input_image_height == 0)
        {
            std::cerr << "ERROR: `yli::geometry::interpolate_bilinearly`: the value of `input_image_height` is 0.\n";
            return {};
        }

        const std::size_t& output_image_width = bilinear_interpolation_struct.output_image_width;

        if (output_image_width == 0)
        {
            std::cerr << "ERROR: `yli::geometry::interpolate_bilinearly`: the value of `output_image_width` is 0.\n";
            return {};
        }

        const std::size_t& output_image_height = bilinear_interpolation_struct.output_image_height;

        if (output_image_height == 0)
        {
            std::cerr << "ERROR: `yli::geometry::interpolate_bilinearly`: the value of `output_image_height` is 0.\n";
            return {};
        }

        if (output_image_width > input_image_width || output_image_height > input_image_height)
        {
            std::cerr << "ERROR: `yli::geometry::interpolate_bilinearly`: enlarging is not currently supported!\n";
            return {};
        }

        const std::size_t n_output_vertices = output_image_width * output_image_height;

        std::vector<float> output_vector;
        output_vector.reserve(n_output_vertices);

        const float delta_x = static_cast<float>(input_image_width) / static_cast<float>(output_image_width);
        const float delta_y = static_cast<float>(input_image_height) / static_cast<float>(output_image_height);

        float y = 0.5f * delta_y;

        for (std::size_t z_index = 0; z_index < output_image_height; z_index++, y += delta_y)
        {
            float x = 0.5f * delta_x;

            for (std::size_t x_index = 0; x_index < output_image_width; x_index++, x += delta_x)
            {
                const float value = geometry::sample_2d(source_image, input_image_width, input_image_height, x, y);

                output_vector.emplace_back(value);
            }
        }

        return output_vector;
    }
}

#endif
