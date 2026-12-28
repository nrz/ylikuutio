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

#include "error_type.hpp"

// Include standard headers
#include <cstdint> // std::uint8_t
#include <string>  // std::string

namespace yli::lisp
{
    ErrorType::ErrorType(const Value error_type)
        : value { error_type }
    { }

    ErrorType::Value ErrorType::get_value() const
    {
        return this->value;
    }

    std::string ErrorType::get_type_string()
    {
        switch (this->value)
        {
            case CLOSING_DOUBLE_QUOTE_MISSING:
                return "closing double quote missing";
            case INVALID_UNICODE:
                return "invalid unicode";
            case INVALID_CODEPOINT:
                return "invalid codepoint";
            case INVALID_ESCAPE_SEQUENCE:
                return "invalid escape sequence";
            case INVALID_UNSIGNED_INTEGER_LITERAL:
                return "invalid unsigned integer literal";
            case INVALID_SIGNED_INTEGER_LITERAL:
                return "invalid signed integer literal";
            case INVALID_FLOATING_POINT_LITERAL:
                return "invalid floating point literal";
            case INVALID_NUMBER_LITERAL:
                return "invalid number literal";
            case UNKNOWN_CALLABLE_TYPE:
                return "unknown callable type";
            case CALLABLE_EXPECTED:
                return "callable expected";
            case MATCHING_LEFT_PARENTHESIS_MISSING:
                return "matching left parenthesis missing";
            case MATCHING_RIGHT_PARENTHESIS_MISSING:
                return "matching right parenthesis missing";
            case MATCHING_LEFT_SQUARE_BRACKET_MISSING:
                return "matching left square bracket missing";
            case MATCHING_RIGHT_SQUARE_BRACKET_MISSING:
                return "matching right square bracket missing";
            case MATCHING_LEFT_CURLY_BRACE_MISSING:
                return "matching left curly brace missing";
            case MATCHING_RIGHT_CURLY_BRACE_MISSING:
                return "matching right curly brace missing";
            case LEFT_PARENTHESIS_WITH_RIGHT_SQUARE_BRACKET:
                return "left parenthesis with right square bracket";
            case LEFT_PARENTHESIS_WITH_RIGHT_CURLY_BRACE:
                return "left parenthesis with right curly brace";
            case LEFT_SQUARE_BRACKET_WITH_RIGHT_PARENTHESIS:
                return "left square bracket with right parenthesis";
            case LEFT_SQUARE_BRACKET_WITH_RIGHT_CURLY_BRACE:
                return "left square bracket with right curly brace";
            case LEFT_CURLY_BRACE_WITH_RIGHT_PARENTHESIS:
                return "left curly brace with right parenthesis";
            case LEFT_CURLY_BRACE_WITH_RIGHT_SQUARE_BRACKET:
                return "left curly brace with right square bracket";
            case EMPTY_PARENTHESIS_BLOCK:
                return "empty parenthesis block";
            case BINDING_FAILED:
                return "binding failed";
            case RUNTIME_ERROR:
                return "runtime error";
            default:
                return "some error";
        }
    }

    bool ErrorType::operator==(const ErrorType& other) const
    {
        return this->value == other.value;
    }

    bool ErrorType::operator!=(const ErrorType& other) const
    {
        return this->value != other.value;
    }
};
