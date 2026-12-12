#include "ListUtils.h"
#include <algorithm>
#include "Comparator.h"


using namespace DNX::Utilities;

list<string> ListUtils::ToList(const char *array[])
{
    list<string> list;

    // The length cannot be recovered from a pointer - sizeof(array) is the size
    // of the pointer itself, which is how this used to read 8 elements out of
    // every array regardless of its real length - so the array is read up to
    // its terminating null entry, as argv is.
    if (array != nullptr)
    {
        for (auto i = 0; array[i] != nullptr; ++i)
        {
            list.emplace_back(array[i]);
        }
    }

    return list;
}

bool ListUtils::IsOneOf(const string &value, const list<string>& values, bool caseSensitive)
{
    if (caseSensitive)
    {
        return std::find(values.begin(), values.end(), value) != values.end();
    }

    // From: https://stackoverflow.com/questions/36494584/find-string-in-vector-of-strings-case-insensitive-c
    auto predicate = [&](const string &s)
        {
            return Comparator::CaseInsensitiveStringComparator(s, value);
        };

    return std::find_if(values.begin(), values.end(), predicate) != values.end();
}
