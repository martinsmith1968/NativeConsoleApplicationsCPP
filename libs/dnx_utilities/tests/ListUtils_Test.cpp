#include <gtest/gtest.h>

#include "src/ListUtils.h"
#include "src/Strings.h"

using namespace DNX::Utilities;

// ToList used to measure its argument with sizeof on a pointer, so it read
// eight elements out of every array whatever its real length.
TEST(ListUtils_ToList, ReadsUpToTheTerminatingNull)
{
    const char* three[] = { "one", "two", "three", nullptr };

    const auto result = ListUtils::ToList(three);

    EXPECT_EQ(3u, result.size());
    EXPECT_EQ("one,two,three", Strings::JoinText(result, ","));
}

TEST(ListUtils_ToList, HandlesAnEmptyArray)
{
    const char* none[] = { nullptr };

    EXPECT_EQ(0u, ListUtils::ToList(none).size());
}

TEST(ListUtils_ToList, HandlesANullArray)
{
    EXPECT_EQ(0u, ListUtils::ToList(nullptr).size());
}

// IsOneOf had its branches the wrong way round: it compared case-insensitively
// when asked for a case-sensitive match, and exactly when asked to ignore case.
TEST(ListUtils_IsOneOf, CaseSensitiveMatchesExactlyOnly)
{
    const std::list<std::string> values { "true", "yes" };

    EXPECT_TRUE(ListUtils::IsOneOf("true", values, true));
    EXPECT_FALSE(ListUtils::IsOneOf("TRUE", values, true));
    EXPECT_FALSE(ListUtils::IsOneOf("nope", values, true));
}

TEST(ListUtils_IsOneOf, CaseInsensitiveIgnoresCase)
{
    const std::list<std::string> values { "true", "yes" };

    EXPECT_TRUE(ListUtils::IsOneOf("TRUE", values, false));
    EXPECT_TRUE(ListUtils::IsOneOf("Yes", values, false));
    EXPECT_FALSE(ListUtils::IsOneOf("nope", values, false));
}

TEST(ListUtils_IsOneOf, HandlesAnEmptyCandidateList)
{
    const std::list<std::string> values {};

    EXPECT_FALSE(ListUtils::IsOneOf("true", values, true));
    EXPECT_FALSE(ListUtils::IsOneOf("true", values, false));
}
