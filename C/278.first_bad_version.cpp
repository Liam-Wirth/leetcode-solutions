#include <bits/stdc++.h>
using namespace std;
// The API isBadVersion is defined for you.
// bool isBadVersion(int version);

class Solution {
public:
    int firstBadVersion(int n) {
        // apply a binary search so that we dont make unneccessary calls to the api, lets imagine our list is 0 -> N

        int low = 1;
        int high = n;
        int cur = high/2;
        //every version after the version we look at is considered bad if the current version is bad, so we set the upper bound of our next check to cur
        //if the version we are looking at is good, then it's a later version that is bad, so our lower bound is cur
        
        while(low < high) {
            int cur = low + (high - low)/2;
            if(isBadVersion(cur)) {
                // this could be the first bad version:
                high = cur;
            } else {
                // then the first bad one could be after this one
                low = cur + 1;
            }

        }
        return low;
        
    }
};
