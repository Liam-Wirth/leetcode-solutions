#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> findErrorNums(vector<int>& nums) {
       int n = nums.size();
       //int expected = n * (n+1)/ 2;
       //int actual = 0;
       vector<bool> vals(n+1);
       vector<int> out(2);
       
       for(int i = 0; i < n; i++) {
            if(vals[nums[i]]) {
                out[0] = nums[i];
            } else {
                vals[nums[i]] = true;
            }
       }
       for(int i = 1; i <= n; i++) {
        //find first false value
        if(!vals[i]) {
            out[1] = i;
        }
       }
       return out;

    }
};
