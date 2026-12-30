#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> getConcatenation(vector<int>& nums) {
        vector<int> output;
        output.reserve(2 * nums.size()); 
        output.insert(output.end(), nums.begin(), nums.end());
        output.insert(output.end(), nums.begin(), nums.end());
        
        return output;
    }
};

