#pragma once

#include "src/Strings.h"
#include "src/FileUtils.h"
#include <string>

using namespace std;
using namespace DNX::Utilities;

//------------------------------------------------------------------------------
// Comparison key for a PATH entry, used only for duplicate detection.
//
// A trailing separator is not significant, and on Windows paths are
// case-insensitive, so "C:\Windows", "C:\Windows\" and "c:\windows" all name
// the same directory and have to count as duplicates of each other.
//
// Header only, and knowing nothing of CLI11 or the generated AppDetails.h, so
// the rules above can be held to by tests/DirectoryKey_Test.cpp rather than
// only by the snapshots of the whole application.
inline string DirectoryKey(const string& directory)
{
    auto key = Strings::Trim(directory);

    const auto directorySeparator    = FileSystemSettings::Current.DIRECTORY_SEPARATOR;
    const auto altDirectorySeparator = FileSystemSettings::Current.ALT_DIRECTORY_SEPARATOR;

    // length() > 1, so the root directory keeps the separator that is all it is
    // rather than being reduced to an empty key.
    while (key.length() > 1
        && (key.back() == directorySeparator || key.back() == altDirectorySeparator))
    {
        key.pop_back();
    }

#ifdef _WIN32
    key = Strings::ToLower(key);
#endif

    return key;
}
