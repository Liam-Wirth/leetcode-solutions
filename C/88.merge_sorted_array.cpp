#include <vector>
using namespace std;

class Solution {
public:
    void merge(vector<int>& nums1, int m, vector<int>& nums2, int n) {
        int pos1 = m -1;
        int pos2 = (n-1);

        if (n == 0) return;
        for (int i = (m + n - 1); i >= 0; i--) {
            if (pos2 < 0) break;
            if (pos1 < 0) {
                nums1[i] = nums2[pos2];
                pos2 -= 1;
                continue;
            }
            if (nums1[pos1] < nums2[pos2]) {
                nums1[i] = nums2[pos2];
                pos2 = pos2 -1;
            } else {
                nums1[i] = nums1[pos1];
                pos1 = pos1 - 1;
            }
        }
    }

};
