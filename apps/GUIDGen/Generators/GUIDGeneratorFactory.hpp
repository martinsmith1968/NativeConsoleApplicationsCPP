#pragma once

#include "BaseGUIDGenerator.hpp"
#include "KashmirGUIDGenerator.hpp"
#include "StandardGUIDGenerator.hpp"

#include <memory>

using namespace std;

enum GUIDGenerationModeType
{
    Standard = 0,
    Kashmir
};

//------------------------------------------------------------------------------
// The generator for a mode.
//
// Built on demand rather than one of each held ready: the Kashmir generator
// acquires a system random source in its constructor and throws if it cannot,
// and the mode nobody asked for has no business doing either.
class GUIDGeneratorFactory
{
public:
    static unique_ptr<BaseGUIDGenerator> Create(const GUIDGenerationModeType mode)
    {
        switch (mode)
        {
            case Kashmir:
                return make_unique<KashmirGUIDGenerator>();

            case Standard:
            default:
                return make_unique<StandardGUIDGenerator>();
        }
    }
};
