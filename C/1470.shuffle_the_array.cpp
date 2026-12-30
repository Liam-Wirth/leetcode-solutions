#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> shuffle(vector<int>& nums, int n) {
        // x is from 0 -> n
        // y is from n -> 2n
        // naturally holds that the output would have odd indices hold X, and evens hold Y

        vector<int> out (n*2);
        for(int i = 0; i < n; i++) {
            out[2*i] = nums[i];
            out[2*i+1] = nums[i+n];
        }
        return out;
    }
};
