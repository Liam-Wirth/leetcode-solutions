#include <bits/stdc++.h>
using namespace std;
class Solution {
   //before, 14ms, 89.67
   //mem 24.85, 81.66
public:
    vector<vector<string>> groupAnagrams(const vector<string>& strs) {
        unordered_map<string, vector<string>> map;
        map.reserve(strs.size());
        for (const string &i : strs) {
            string s = i;
            sort(s.begin(), s.end());
            map[s].push_back(i);
        }
        vector<vector<string>> out;
        out.reserve(map.size());
        for(auto& [key, val]:map){
            out.push_back(std::move(val));
        }
        return out;
    }
};
