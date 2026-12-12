#pragma once

#include "Comparator.h"

#include <map>
#include <list>
#include <vector>

using namespace std;

namespace DNX::Utilities
{
    //--------------------------------------------------------------------------
    // Class: Maps
    //
    // Header-only on purpose. These are function templates, so the compiler
    // needs their bodies at every call site. With them in Maps.cpp the only
    // translation unit that could instantiate them was Maps.cpp itself, and no
    // other file could link against them - which is why a test calling
    // Converter::IsBool failed with an undefined reference to
    // Maps::KeysToList. The apps only built because nothing called Converter,
    // so that object was never pulled out of the archive.
    //
    // Everything here reads its arguments and nothing retains them, so the
    // map, the key and the value are taken by const reference. Taken by
    // value, every call deep-copied the caller's entire map - and the loops
    // then copied each pair out of that copy in turn.
    //--------------------------------------------------------------------------
    class Maps
    {
    public:
        template<typename K, typename V>
        static list<K> KeysToList(const map<K, V>& items)
        {
            list<K> result;

            for (const auto& item: items)
                result.push_back(item.first);

            return result;
        }

        template<typename T, typename V>
        static vector<T> KeysToVector(const map<T, V>& items)
        {
            vector<T> result;

            for (const auto& item: items)
                result.push_back(item.first);

            return result;
        }

        template<typename T, typename V>
        static list<V> ValuesToList(const map<T, V>& items)
        {
            list<V> result;

            for (const auto& item: items)
                result.push_back(item.second);

            return result;
        }

        template<typename T, typename V>
        static vector<V> ValuesToVector(const map<T, V>& items)
        {
            vector<V> result;

            for (const auto& item: items)
                result.push_back(item.second);

            return result;
        }

        template<typename K, typename V>
        static V FindFirstByKey(const K& key, const map<K, V>& items, bool (*comparator)(const K&, const K&))
        {
            // Value-initialised, not default-initialised. With a bare
            // declaration a scalar V - an int, a bool, an enum - was left
            // holding an indeterminate value, and returning it when nothing
            // matched was undefined. Only a class type such as string was safe.
            V result{};

            for (const auto& item: items)
            {
                if (comparator(item.first, key))
                {
                    result = item.second;
                    break;
                }
            }

            return result;
        }

        template<typename K, typename V>
        static V FindFirstByKey(const K& key, const map<K, V>& items)
        {
            return FindFirstByKey(key, items, Comparator::DefaultComparator<K>);
        }

        template<typename T, typename V>
        static T FindByValue(const V& value, const map<T, V>& items, bool (*comparator)(const V&, const V&))
        {
            // Value-initialised, for the reason given in FindFirstByKey above.
            T result{};

            for (const auto& item: items)
            {
                if (comparator(item.second, value))
                {
                    result = item.first;
                    break;
                }
            }

            return result;
        }

        template<typename K, typename V>
        static K FindByValue(const V& value, const map<K, V>& items)
        {
            return FindByValue(value, items, Comparator::DefaultComparator<V>);
        }
    };
}
