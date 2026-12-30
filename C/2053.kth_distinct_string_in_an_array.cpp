#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    string kthDistinct(vector<string>& arr, int k) {
        std::unordered_map<string, int> map;
        int distinct = 0;
        for (auto& str : arr) {
            int c = ++map[str];
            // above pre-increments the look up (including our current string)
            if(c == 1) distinct++;
            else if (c==2) distinct-=1;
        }
        if(distinct < k) return "";
        for(auto&str : arr) {
            if(map[str] == 1 && --k == 0) { // again pre-decrement to include current one we are checking
                return str;
            }
        }
        return "";
    }
};
