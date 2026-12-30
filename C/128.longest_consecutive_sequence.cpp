#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int longestConsecutive(vector<int>& nums) {
        unordered_set<int> hs (nums.begin(), nums.end());
        int longest=0;
        for(auto& candidate: hs) {
            if(!hs.contains(candidate-1)) { // only this is the start of the sequence
                //now we count until hs stops having the next element
                int cur = candidate;
                int len = 1;
                while(hs.contains(cur+1)){
                    cur += 1;
                    len += 1;
                }
                longest = max(longest, len);
            }
        }
        return longest;
    }
};
