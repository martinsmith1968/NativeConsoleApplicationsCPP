#pragma once

#include <string>

using namespace std;

//------------------------------------------------------------------------------
// One way of producing a GUID.
//
// Generate() returns it in the canonical 8-4-4-4-12 lowercase form without
// braces, whichever implementation produced it. Everything after that - the
// case, the text around it, the delimiter - is GuidFormat's job.
class BaseGUIDGenerator
{
public:
    virtual ~BaseGUIDGenerator() = default;

    [[nodiscard]] virtual string Generate() = 0;
};
