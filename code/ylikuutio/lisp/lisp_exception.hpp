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

#ifndef YLIKUUTIO_LISP_LISP_EXCEPTION_HPP_INCLUDED
#define YLIKUUTIO_LISP_LISP_EXCEPTION_HPP_INCLUDED

#include "error.hpp"

// Include standard headers
#include <stdexcept> // std::runtime_error

namespace yli::lisp
{
    class LispException : public std::runtime_error
    {
    public:
        explicit LispException(const Error& error);

        const Error& get_error() const;

    private:
        Error error;
    };
}

#endif
