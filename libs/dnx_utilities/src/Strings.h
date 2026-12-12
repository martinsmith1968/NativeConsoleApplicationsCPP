#pragma once

#include <algorithm>
#include <cctype>
#include <list>
#include <string>

using namespace std;

namespace DNX::Utilities
{
	class Strings
	{
	public:
        static bool IsNullOrEmpty(const string* str);
        static bool IsNullOrWhiteSpace(const string* str);
        static bool IsEmpty(const string& str);
        static bool IsEmptyOrWhiteSpace(const string& str);

        static string Trim(const string& str, char removeChar = ' ');
        static string LTrim(const string& str, char removeChar = ' ');
        static string RTrim(const string& str, char removeChar = ' ');

        // Defined here, not in Strings.cpp. They are inline, so every
        // translation unit that calls them needs the body; with the bodies in
        // the .cpp nothing outside it could link against them.
        // https://stackoverflow.com/questions/216823/how-to-trim-an-stdstring
        static std::string ltrim(const std::string& value)
        {
            std::string str = value;
            str.erase(str.begin(), std::find_if(str.begin(), str.end(), [](unsigned char ch) {
                return !std::isspace(ch);
                }));
            return str;
        }

        static std::string rtrim(const std::string& value)
        {
            std::string str = value;
            str.erase(std::find_if(str.rbegin(), str.rend(), [](unsigned char ch) {
                return !std::isspace(ch);
                }).base(), str.end());
            return str;
        }

        static std::string trim(const std::string& value)
        {
            return ltrim(rtrim(value));
        }

        static string Replace(const string& text, const string& search, const string& replace, bool caseSensitive = true);

        static string ToString(const char ch);

        static string ToLower(const string& text);
        static string ToUpper(const string& text);

        static string Left(const string& text, size_t length);
        static string Right(const string& text, size_t length);
        static bool Contains(const string& text, const string& search);
        static bool Contains(const string& text, const string& search, bool caseSensitive);

        static bool Equals(const string& str1, const string& str2, bool caseSensitive = false);

        static list<string> SplitText(const string& str, char splitChar = ',', char trimChar = '\0', bool keepEmpty = false);
        static string JoinText(const list<string>& list, const string& delimiter);

        static bool StartsWith(const string& str, const string& prefix);
        static bool EndsWith(const string& str, const string& suffix);
        static bool StartsAndEndsWith(const string& str, const string& prefix, const string& suffix);
        static bool StartsAndEndsWith(const string& str, const string& prefixAndSuffix);

        static string EnsureStartsWith(const string& str, const string& prefix);
        static string EnsureEndsWith(const string& str, const string& suffix);
        static string EnsureStartsAndEndsWith(const string& str, const string& prefix, const string& suffix);
        static string EnsureStartsAndEndsWith(const string& str, const string& prefixAndSuffix);

        static string RemoveStartsWith(const string& str, const string& prefix);
        static string RemoveEndsWith(const string& str, const string& suffix);
        static string RemoveStartsAndEndsWith(const string& str, const string& prefix, const string& suffix);
        static string RemoveStartsAndEndsWith(const string& str, const string& prefixAndSuffix);

        static string Before(const string& text, const string& marker);
        static string After(const string& text, const string& marker);
        static string BeforeLast(const string& text, const string& marker);
        static string AfterLast(const string& text, const string& marker);

        static string Between(const string& text, const string& firstMarker, const string& secondMarker);
        static string Between(const string& text, const string& firstAndSecondMarker);
        static string BetweenInner(const string& text, const string& firstAndSecondMarker);
        static string BetweenInner(const string& text, const string& firstMarker, const string& secondMarker);
        static string BetweenOuter(const string& text, const string& firstAndSecondMarker);
        static string BetweenOuter(const string& text, const string& firstMarker, const string& secondMarker);
	};
}
