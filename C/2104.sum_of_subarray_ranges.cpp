#include <iostream>
#include <string>
using namespace std;
class Solution {
public:
    long long subArrayRanges(vector<int>& nums) {
        long long out =0;
        for(int i = 0; i<nums.size(); i++) {
            auto max = nums[i];
            auto min = nums[i];
            for(int j = i; j < nums.size(); j++) {
                max = std::max(max, nums[j]);
                min = std::min(min, nums[j]);
                out += (max - min);   
            }
        }
        return out;
    }
    private:
    template <typename T>
    void printSet(const std::unordered_set<T>& values) {
        std::cout << "{";
        const char* separator = "";

        for (const auto& value : values) {
            std::cout << separator << value;
            separator = ", ";
        }

        std::cout << "}\n";
    }
};

