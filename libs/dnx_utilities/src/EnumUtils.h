#pragma once

#include <algorithm>
#include <list>
#include <map>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>
#include "Maps.h"

using namespace std;

namespace DNX::Utilities
{
    // The text a command line option shows for the set of values it accepts,
    // built from the same name-to-value mapping the option is parsed with.
    //
    // CLI11 builds one of these itself, but an entry at a time: two names for
    // the one value appear as two entries, and that value then appears twice in
    // the numeric list as well - BannerText's --text-alignment read
    //
    //     {Left->0,Right->1,Center->2,Centre->2} OR {0,1,2,2}
    //
    // Grouping the names by value gives
    //
    //     {Left->0,Right->1,Center,Centre->2} OR {0,1,2}
    //
    // which says the same thing and says it once. The order is the mapping's
    // own, which is why those mappings are vectors of pairs rather than maps: a
    // value is listed where it is first named.
    //
    // nameSeparator is what goes between two names for the one value, and is a
    // comma like everything else in the list. Pass something else - "/" reads
    // well - where a caller wants the grouping to stand out from the entries
    // around it.
    template<class T>
    string DescribeValueMapping(const vector<pair<string, T>>& mapping, const string& nameSeparator = ",")
    {
        static_assert(is_enum_v<T>, "a value mapping describes an enumeration");

        vector<T>      values;  // each value once, in the order first named
        vector<string> names;   // the names of values[n], joined with /

        for (const auto& [name, value] : mapping)
        {
            const auto existing = find(values.begin(), values.end(), value);

            if (existing == values.end())
            {
                values.push_back(value);
                names.push_back(name);
            }
            else
            {
                names[static_cast<size_t>(distance(values.begin(), existing))] += nameSeparator + name;
            }
        }

        string named;
        string numeric;

        for (size_t index = 0; index < values.size(); ++index)
        {
            if (index > 0)
            {
                named   += ",";
                numeric += ",";
            }

            const auto value = to_string(static_cast<underlying_type_t<T>>(values[index]));

            named   += names[index] + "->" + value;
            numeric += value;
        }

        return "value in {" + named + "} OR {" + numeric + "}";
    }

    // TODO: Introduce text categories by value of T (MetaData ?)
    // TODO: Friendly constructor
    template<class T = int>
    class TextEnum
    {
        map<T, string> _map;

    protected:
        void SetText(const T value, const string text)
        {
            _map[value] = text;
        }

    public:
        string GetText(const T value) const
        {
            return Maps::FindFirstByKey(value, _map);
        }

        T GetValue(const string text) const
        {
            return Maps::FindByValue(text, _map);
        }

        [[nodiscard]] list<string> GetAllText() const
        {
            return Maps::ValuesToList(_map);
        }

        list<T> GetAllValues() const
        {
            return Maps::KeysToList(_map);
        }
    };
}
