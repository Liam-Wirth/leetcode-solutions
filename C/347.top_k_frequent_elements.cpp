#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> topKFrequent(vector<int>& nums, int k) {
        priority_queue<pair<int,int>> pq;
        unordered_map<int, int> mp;
        for(auto& i: nums) {
            mp[i] += 1;
        }
        for (auto& [num, freq] : mp) {
            pq.push({freq, num});
        }

        vector<int> out;
        for(int i = 0; i < k; i++) {
            out.push_back(pq.top().second);
            pq.pop();
        }
        return out;
    
    }
};
