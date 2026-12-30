#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    bool containsDuplicate(vector<int>& nums) {
        /**
        unordered_set<int> seen;
        for (int i : nums) {
            if (seen.contains(i)) {
                return true;
            } else {
                seen.insert(i);
            }
        }
        return false;
        **/
        sort(nums.begin(), nums.end());
        for (int i = 1; i < nums.size(); i++) {
            if (nums[i] == nums[i - 1]) {
                return true;
            }
        }
        return false;
    }
};
