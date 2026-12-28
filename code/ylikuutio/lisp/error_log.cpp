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

#include "error_log.hpp"
#include "error.hpp"

// Include standard headers
#include <cstddef> // std::size_t

namespace yli::lisp
{
    void ErrorLog::add_error(Error&& error)
    {
        this->errors.emplace_back(error);
    }

    const Error& ErrorLog::at(const std::size_t index) const
    {
        return this->errors.at(index);
    }

    bool ErrorLog::empty() const
    {
        return this->errors.empty();
    }

    std::size_t ErrorLog::size() const
    {
        return this->errors.size();
    }

    const std::vector<Error>& ErrorLog::get_errors() const
    {
        return this->errors;
    }
}
