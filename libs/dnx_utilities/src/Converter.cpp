#include "Converter.h"
#include <iostream>
#include <iomanip>
#include <sstream>
#include <vector>
#include <string>
#include <algorithm>
#include <cctype>
#include <cerrno>
#include <climits>
#include <cstdlib>

#include "Maps.h"
#include "Strings.h"
#include "ListUtils.h"

using namespace DNX::Utilities;

namespace
{
    // An enum constant is spelled like a C++ identifier: a letter or an
    // underscore first, then letters, digits or underscores.
    //
    // Characters are widened to unsigned char before reaching <cctype> -
    // passing a negative char to those functions is undefined, which bites on
    // any non-ASCII input.
    bool IsIdentifier(const string& value)
    {
        if (value.empty())
            return false;

        if (const auto first = static_cast<unsigned char>(value.front());
            std::isalpha(first) == 0 && first != '_')
            return false;

        return std::all_of(value.begin(), value.end(), [](const char ch)
        {
            const auto character = static_cast<unsigned char>(ch);
            return std::isalnum(character) != 0 || character == '_';
        });
    }
}

bool Converter::IsChar(const string& value)
{
    return !value.empty() && value.length() == 1;
}

bool Converter::IsBool(const string& value)
{
    return IsBool(value, Converter::_default_bool_map, false);
}

bool Converter::IsBool(const string& value, bool caseSensitive)
{
    return IsBool(value, Converter::_default_bool_map, caseSensitive);
}

bool Converter::IsBool(const string& value, const map<string, bool>& custom_bool_map)
{
    return IsBool(value, custom_bool_map, false);
}

bool Converter::IsBool(const string& value, const map<string, bool>& custom_bool_map, const bool caseSensitive)
{
    const auto keys = Maps::KeysToList(custom_bool_map);

    return ListUtils::IsOneOf(value, keys, caseSensitive);
}

//------------------------------------------------------------------------------
// Whether the whole value is a long.
//
// This used to return "p != value.c_str()", which only asks whether strtol
// consumed *anything*. strtol stops at the first character it cannot use, so
// "12abc" parsed as 12 and the function said yes - which is how IsEnum came
// to accept "12abc". It also rejected a leading sign, because it required the
// first character to be a digit, and passed a possibly-negative char to
// isdigit, which is undefined.
bool Converter::IsLong(const string& value)
{
    const auto trimmedValue = Strings::Trim(value);

    if (trimmedValue.empty())
        return false;

    const auto* start = trimmedValue.c_str();
    char* end = nullptr;

    errno = 0;
    strtol(start, &end, 10);

    // Every character has to have been consumed, and the value has to fit.
    return end == start + trimmedValue.length()
        && errno != ERANGE;
}

bool Converter::IsInt(const string& value)
{
    if (!IsLong(value))
        return false;

    const auto parsed = ToLong(value);

    // The lower bound matters now that a leading sign is accepted.
    return parsed >= INT_MIN
        && parsed <= INT_MAX;
}

bool Converter::IsDouble(const string& value)
{
    if (value.empty() || ((!isdigit(value[0])) && (value[0] != '-') && (value[0] != '+')))
        return false;

    char* p;
    strtod(value.c_str(), &p);

    return (p != value.c_str());
}

//------------------------------------------------------------------------------
// Whether a string could denote an enum value.
//
// This used to be "!value.empty() || IsInt(value)", which is true for every
// non-empty string - " ", "!!!" and "12abc" all passed - and whose second
// operand was unreachable anyway, because the first had already short
// circuited.
//
// Without the set of permitted names, the only answerable question is the
// general one: an enum value is written either as its underlying integer or
// as an identifier. Use the overload taking the names to check a value
// against a particular enum.
bool Converter::IsEnum(const string& value)
{
    return IsInt(value) || IsIdentifier(value);
}

bool Converter::IsEnum(const string& value, const list<string>& enumNames)
{
    // Case-insensitive by default, as IsBool is.
    return IsEnum(value, enumNames, false);
}

bool Converter::IsEnum(const string& value, const list<string>& enumNames, const bool caseSensitive)
{
    return ListUtils::IsOneOf(value, enumNames, caseSensitive);
}

bool Converter::IsDate(const string& value)
{
    tm temp{ };
    return ToDate(value, &temp);
}

bool Converter::IsDateTime(const string& value)
{
    tm temp { };
    return ToDateTime(value, &temp);
}

char Converter::ToChar(const string& value)
{
    return value.at(0);
}

bool Converter::ToBool(const string& value)
{
    return ToBool(value, _default_bool_map);
}

bool Converter::ToBool(const string& value, const bool caseSensitive)
{
    return ToBool(value, _default_bool_map, caseSensitive);
}

bool Converter::ToBool(const string& value, const map<string, bool>& bool_map)
{
    // Case-insensitive to match IsBool: anything IsBool() accepts should
    // convert, and IsBool() ignores case by default.
    return ToBool(value, bool_map, false);
}

//------------------------------------------------------------------------------
// Convert a recognised boolean word to the value it is mapped to.
//
// Every overload of this used to return IsBool() or IsOneOf() - that is,
// whether the word was a *recognised* boolean rather than the boolean it
// stands for - so ToBool("false") came back true.
//
// An unrecognised value has no boolean to return and there is no error
// channel, so it yields false. Call IsBool() first when the difference
// between "false" and "not a boolean" matters.
bool Converter::ToBool(const string& value, const map<string, bool>& bool_map, const bool caseSensitive)
{
    for (const auto& [fst, snd] : bool_map)
    {
        if (Strings::Equals(fst, value, caseSensitive))
            return snd;
    }

    return false;
}

string Converter::ToText(bool value)
{
    return ToText(value, _default_bool_map);
}

string Converter::ToText(bool value, const map<string, bool>& bool_map)
{
    auto text = Maps::FindByValue(value, bool_map);

    return text;
}

long Converter::ToLong(const string& value)
{
    if (!IsLong(value))
        return 0;

    return strtol(value.c_str(), nullptr, 10);
}

int Converter::ToInt(const string& value)
{
    return IsInt(value) ? stoi(value) : 0;
}

double Converter::ToDouble(const string& value)
{
    return stod(value);
}

// From : https://stackoverflow.com/questions/321849/strptime-equivalent-on-windows
extern "C" char* strptime(const char* s, const char* f, struct tm* tm)
{
    // Isn't the C++ standard lib nice? std::get_time is defined such that its
    // format parameters are the exact same as strptime. Of course, we have to
    // create a string stream first, and imbue it with the current C locale, and
    // we also have to make sure we return the right things if it fails, or
    // if it succeeds, but this is still far simpler an implementation than any
    // of the versions in any of the C standard libraries.
    std::istringstream input(s);
    input.imbue(std::locale(setlocale(LC_ALL, nullptr)));
    input >> std::get_time(tm, f);
    if (input.fail())
    {
        return nullptr;
    }

    return const_cast<char*>(s + input.tellg());
}

bool Converter::ToDate(const string& value, tm* date)
{
    return Converter::ToDate(value, date, _default_date_formats);
}

bool Converter::ToDate(const string& value, tm* date, const list<string>& formats)
{
    tm parsed { };

    for (auto & format : formats)
    {
        if (strptime(value.c_str(), format.c_str(), &parsed) != nullptr)
        {
            *date = parsed;

            return true;
        }
    }

    return false;
}

bool Converter::ToDateTime(const string& value, tm* datetime)
{
    return ToDateTime(value, datetime, _default_date_formats, _default_time_formats);
}

bool Converter::ToDateTime(const string& value, tm* datetime, const list<string>& date_formats, const list<string>& time_formats)
{
    tm parsed { };

    for (auto & date_format : date_formats)
    {
        for (auto & time_format : time_formats)
        {
            auto format = (date_format + " ") + time_format;

            if (strptime(value.c_str(), format.c_str(), &parsed) != nullptr)
            {
                *datetime = parsed;

                return true;
            }
        }
    }

    return false;
}
