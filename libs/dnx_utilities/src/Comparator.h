#pragma once

#include <string>

using namespace std;

namespace DNX::Utilities
{
    class Comparator
    {
    public:
        // Taken by reference so the signature matches
        // CaseInsensitiveStringComparator, which is what lets either be passed
        // as the comparator argument of the Maps lookups. By value they were
        // different function pointer types, so the case-insensitive one could
        // never actually be used there - and every comparison copied its
        // operands.
        template<typename K>
        static bool DefaultComparator(const K& first, const K& second)
        {
            return first == second;
        }

        static bool CaseInsensitiveStringComparator(const string& first, const string& second);
    };
}
