#include <vector>
#include <unordered_map>
using namespace std;
class Solution {
public:
    vector<int> twoSum(vector<int>& nums, int target) {
      
        unordered_map<int, int> seen;
        for(int l=0; l< nums.size(); l++) {
            int r = target -nums[l];
            if(seen.find(r) != seen.end()) {
                return {seen[r], l};
            } else {
                seen[nums[l]] = l;
            }

            
        }
        return {0, 0};
    }
};
