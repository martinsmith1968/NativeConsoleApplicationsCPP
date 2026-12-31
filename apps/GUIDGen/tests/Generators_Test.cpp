#include <gtest/gtest.h>

#include "Generators/GUIDGeneratorFactory.hpp"

#include <regex>
#include <set>
#include <string>

using namespace std;

namespace
{
    // 8-4-4-4-12 lowercase hex, with the version 4 nibble and the variant bits
    // both as RFC 4122 requires them. Every mode has to produce this, because
    // GuidFormat is what the user's options then act on - a mode that produced
    // braces or upper case would make --case and --format mean something
    // different depending on --mode.
    const regex CanonicalVersion4(
        "^[0-9a-f]{8}-[0-9a-f]{4}-4[0-9a-f]{3}-[89ab][0-9a-f]{3}-[0-9a-f]{12}$");

    void ExpectCanonicalAndDistinct(BaseGUIDGenerator& generator, const int count)
    {
        set<string> seen;

        for (auto index = 0; index < count; ++index)
        {
            const auto value = generator.Generate();

            EXPECT_TRUE(regex_match(value, CanonicalVersion4)) << "not a canonical v4 GUID: " << value;
            EXPECT_TRUE(seen.insert(value).second) << "generated twice: " << value;
        }
    }
}

TEST(StandardGUIDGenerator, ProducesCanonicalVersion4Guids)
{
    StandardGUIDGenerator generator;

    ExpectCanonicalAndDistinct(generator, 100);
}

TEST(KashmirGUIDGenerator, ProducesCanonicalVersion4Guids)
{
    KashmirGUIDGenerator generator;

    ExpectCanonicalAndDistinct(generator, 100);
}

// The engine is seeded in the constructor, so two generators built in the same
// run must not go on to produce the same sequence.
TEST(StandardGUIDGenerator, SeedsEachGeneratorSeparately)
{
    StandardGUIDGenerator first;
    StandardGUIDGenerator second;

    EXPECT_NE(first.Generate(), second.Generate());
}

//------------------------------------------------------------------------------
// --mode reaches the generator it names. The factory used to be commented out
// in main.cpp, so every mode produced a stduuid GUID.
TEST(GUIDGeneratorFactory, BuildsTheStandardGeneratorForStandardMode)
{
    const auto generator = GUIDGeneratorFactory::Create(GUIDGenerationModeType::Standard);

    ASSERT_NE(nullptr, generator);
    EXPECT_NE(nullptr, dynamic_cast<StandardGUIDGenerator*>(generator.get()));
}

TEST(GUIDGeneratorFactory, BuildsTheKashmirGeneratorForKashmirMode)
{
    const auto generator = GUIDGeneratorFactory::Create(GUIDGenerationModeType::Kashmir);

    ASSERT_NE(nullptr, generator);
    EXPECT_NE(nullptr, dynamic_cast<KashmirGUIDGenerator*>(generator.get()));
}
