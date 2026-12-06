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
    //--------------------------------------------------------------------------
    class Maps
    {
    public:
        template<typename K, typename V>
        static list<K> KeysToList(map<K, V> items)
        {
            list<K> result;

            for (auto item: items)
                result.push_back(item.first);

            return result;
        }

        template<typename T, typename V>
        static vector<T> KeysToVector(map<T, V> items)
        {
            vector<T> result;

            for (auto item: items)
                result.push_back(item.first);

            return result;
        }

        template<typename T, typename V>
        static list<V> ValuesToList(map<T, V> items)
        {
            list<V> result;

            for (auto item: items)
                result.push_back(item.second);

            return result;
        }

        template<typename T, typename V>
        static vector<V> ValuesToVector(map<T, V> items)
        {
            vector<V> result;

            for (auto item: items)
                result.push_back(item.second);

            return result;
        }

        template<typename K, typename V>
        static V FindFirstByKey(K key, map<K, V> items, bool (*comparator)(K, K))
        {
            V result;

            for (auto item: items)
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
        static V FindFirstByKey(K key, map<K, V> items)
        {
            return FindFirstByKey(key, items, Comparator::DefaultComparator<K>);
        }

        template<typename T, typename V>
        static T FindByValue(V value, map<T, V> items, bool (*comparator)(V, V))
        {
            T result;

            for (auto item: items)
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
        static K FindByValue(V value, map<K, V> items)
        {
            return FindByValue(value, items, Comparator::DefaultComparator<V>);
        }
    };
}
