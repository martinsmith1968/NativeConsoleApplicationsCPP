#include "Comparator.h"

#include <cctype>

using namespace DNX::Utilities;

bool Comparator::CaseInsensitiveStringComparator(const string& first, const string& second)
{
    if (first.size() != second.size())
        return false;

    for (size_t i = 0; i < first.size(); ++i)
    {
        // Widened to unsigned char before reaching tolower. char is signed on
        // every platform this builds on, so any byte above 127 - anything
        // non-ASCII, including UTF-8 continuation bytes - was being passed as a
        // negative value, which is undefined.
        const auto firstChar  = static_cast<unsigned char>(first[i]);
        const auto secondChar = static_cast<unsigned char>(second[i]);

        if (std::tolower(firstChar) != std::tolower(secondChar))
            return false;
    }

    return true;
}
