#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    bool isAnagram_old(string s, string t) {
        sort(s.begin(), s.end());
        sort(t.begin(), t.end());
        return (s == t);
    }
    bool isAnagram(const string& s, const string& t) {
        // could they be the same string if their length, and sum of chars is
        // equivalent? could equivalency be checked against a bitmask of the
        // strings?
        vector<int> chars(26);

        for (char c : s) {
            chars[c - 'a'] += 1;
        }
        for (char c : t) {
            chars[c - 'a'] -= 1;
        }

        for (int x : chars) {
            if (x) { // NOTE: C++/C implicitly convert nonzero ints to True
                return false;
            }
        }
        return true;
    }
};
