#pragma once

#include "BaseGUIDGenerator.hpp"
#include "stduuid/uuid.h"

#include <algorithm>
#include <array>
#include <functional>
#include <random>

//------------------------------------------------------------------------------
// Version 4 GUIDs from stduuid, over a Mersenne Twister seeded from the
// system's random device.
//
// The engine is seeded once, when the generator is built, rather than per GUID:
// seeding reads mt19937::state_size words out of random_device, which costs
// more than every GUID the app then goes on to produce.
class StandardGUIDGenerator final : public BaseGUIDGenerator
{
public:
    StandardGUIDGenerator()
    {
        random_device randomDevice;

        array<int, mt19937::state_size> seedData{};
        generate(seedData.begin(), seedData.end(), ref(randomDevice));

        seed_seq seedSequence(seedData.begin(), seedData.end());
        _engine.seed(seedSequence);
    }

    [[nodiscard]] string Generate() override
    {
        uuids::uuid_random_generator generator{ _engine };

        return uuids::to_string(generator());
    }

private:
    mt19937 _engine;
};
