#pragma once

#include <algorithm>
#include <list>
#include <string>

using namespace std;

// No AppDetails.h, no CLI11 and no dnx_utilities: this is a tally of what the
// scan found and uses none of them. Including them meant tests/ could not
// compile this header without the app's generated metadata on its include path.

class DirectoriesSummary
{
private:
    list<string> NonExistentDirectories;
    list<string> DuplicateDirectories;
    int          EmptyDirectoriesCount = 0;

    // list::unique() only collapses *adjacent* equal elements. Calling it after
    // every push_back therefore left non-adjacent repeats in place, so a PATH of
    // "A;B;A;B" reported four duplicate directories instead of two.
    static void AddUnique(list<string>& target, const string& value)
    {
        if (std::find(target.begin(), target.end(), value) == target.end())
        {
            target.push_back(value);
        }
    }

public:
    void AddNonExistentDirectory(const string& directory)
    {
        AddUnique(this->NonExistentDirectories, directory);
    }

    void AddDuplicateDirectory(const string& directory)
    {
        AddUnique(this->DuplicateDirectories, directory);
    }

    // Counted rather than collected, unlike the two above, and so takes no
    // directory. Every empty entry has the same value - that is what makes it
    // empty - so a collection of them could only ever hold one, while each one
    // is a separate fault at a separate position in the variable. The argument
    // this used to take was accepted and then ignored, which read as though
    // these were deduplicated the way the others are.
    void AddEmptyDirectory()
    {
        this->EmptyDirectoriesCount++;
    }

    [[nodiscard]] list<string> SummaryMessages(const bool showAll) const
    {
        list<string> summaries;

        if (showAll || !this->NonExistentDirectories.empty())
            summaries.push_back(to_string(this->NonExistentDirectories.size()) + " directories that do not exist");
        if (showAll || !this->DuplicateDirectories.empty())
            summaries.push_back(to_string(this->DuplicateDirectories.size()) + " duplicate directories");
        if (showAll || this->EmptyDirectoriesCount > 0)
            summaries.push_back(to_string(this->EmptyDirectoriesCount) + " empty directories");

        return summaries;
    }

    [[nodiscard]] bool HasAlerts() const
    {
        return !this->NonExistentDirectories.empty()
            || !this->DuplicateDirectories.empty()
        ;
    }
};
