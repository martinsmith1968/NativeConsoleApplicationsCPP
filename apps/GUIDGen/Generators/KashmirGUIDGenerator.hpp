#pragma once

#include "BaseGUIDGenerator.hpp"
#include "ooid/uuid.h"

#include <cstddef>
#include <random>
#include <sstream>

//------------------------------------------------------------------------------
// The random bytes Kashmir asks for, taken from std::random_device.
//
// Not Kashmir's own WinRand or WinRandom: both include <windows.h>, whose
// rpcndr.h declares a global `byte`, and every header in this repository is
// read with `using namespace std` already in effect - so that name and
// std::byte become ambiguous and the translation unit does not compile. A
// randomstream of our own is all Kashmir actually requires, and it is the same
// system entropy either way.
class SystemRandomStream : public kashmir::user::randomstream<SystemRandomStream>
{
public:
    // Each draw from random_device yields four bytes, so a 16 byte uuid costs
    // four of them rather than sixteen.
    void read(char* buffer, const std::size_t count)
    {
        std::size_t index = 0;

        while (index < count)
        {
            auto value = _randomDevice();

            for (std::size_t valueByte = 0; valueByte < sizeof(value) && index < count; ++valueByte, ++index)
            {
                buffer[index] = static_cast<char>(value & 0xff);
                value >>= 8;
            }
        }
    }

private:
    std::random_device _randomDevice;
};

//------------------------------------------------------------------------------
// Version 4 GUIDs from the Kashmir library (extern/ooid), which builds one out
// of system entropy directly rather than out of a seeded engine.
//
// The second mode exists because this is where the application came from: it is
// the generator the C++ version was first written against, and -m Kashmir keeps
// it reachable now that stduuid is the default.
class KashmirGUIDGenerator final : public BaseGUIDGenerator
{
public:
    [[nodiscard]] string Generate() override
    {
        kashmir::uuid_t uuid;

        // Reads 16 random bytes into the uuid and sets its version and variant
        // bits - see uuid_t::get(randomstream&) in extern/ooid/uuid.h.
        _randomSource >> uuid;

        stringstream text;
        text << uuid;
        return text.str();
    }

private:
    SystemRandomStream _randomSource;
};
