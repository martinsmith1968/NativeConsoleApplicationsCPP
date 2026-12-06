#include <gtest/gtest.h>

#include "src/Maps.h"

#include <map>
#include <string>

using namespace DNX::Utilities;

// Maps is a set of function templates. Their bodies used to live in Maps.cpp,
// so only that file could instantiate them and no other translation unit could
// link against them - this file could not have existed.
namespace
{
    const std::map<std::string, bool> Sample
    {
        { "no",  false },
        { "yes", true  },
    };
}

TEST(Maps_KeysToList, ReturnsEveryKey)
{
    const auto keys = Maps::KeysToList(Sample);

    EXPECT_EQ(2u, keys.size());
    EXPECT_EQ("no", keys.front());
    EXPECT_EQ("yes", keys.back());
}

TEST(Maps_ValuesToList, ReturnsEveryValue)
{
    const auto values = Maps::ValuesToList(Sample);

    EXPECT_EQ(2u, values.size());
    EXPECT_FALSE(values.front());
    EXPECT_TRUE(values.back());
}

TEST(Maps_KeysToVector, ReturnsEveryKey)
{
    const auto keys = Maps::KeysToVector(Sample);

    EXPECT_EQ(2u, keys.size());
    EXPECT_EQ("no", keys[0]);
}

TEST(Maps_FindFirstByKey, ReturnsTheMappedValue)
{
    EXPECT_TRUE((Maps::FindFirstByKey<std::string, bool>("yes", Sample)));
    EXPECT_FALSE((Maps::FindFirstByKey<std::string, bool>("no", Sample)));
}

TEST(Maps_FindByValue, ReturnsTheKey)
{
    EXPECT_EQ("yes", (Maps::FindByValue<std::string, bool>(true, Sample)));
    EXPECT_EQ("no", (Maps::FindByValue<std::string, bool>(false, Sample)));
}

TEST(Maps_FindFirstByKey, ReturnsADefaultWhenAbsent)
{
    // No entry matches, so the value-initialised result comes back.
    EXPECT_FALSE((Maps::FindFirstByKey<std::string, bool>("missing", Sample)));
}

namespace
{
    // A scalar key, so a miss returns a scalar rather than a string. This is
    // where the uninitialised result used to be visible.
    const std::map<int, std::string> Numbers
    {
        { 1, "one" },
        { 2, "two" },
    };
}

TEST(Maps_FindByValue, ReturnsAZeroedKeyWhenAbsent)
{
    EXPECT_EQ(0, (Maps::FindByValue<int, std::string>("three", Numbers)));
}

TEST(Maps_FindFirstByKey, ReturnsAnEmptyStringWhenAbsent)
{
    EXPECT_EQ("", (Maps::FindFirstByKey<int, std::string>(3, Numbers)));
}

TEST(Maps_FindFirstByKey, AcceptsACustomComparator)
{
    EXPECT_TRUE((Maps::FindFirstByKey<std::string, bool>(
        "YES", Sample, Comparator::CaseInsensitiveStringComparator)));
}
