#include <bits/stdc++.h>
using namespace std;
// TODO: revisit!
class Solution {
public:
    int minLights(vector<int>& lights) {
        int n = lights.size();

        vector<vector<int>> intervals;
        for (int i = 0; i < n; i++) {
            if (lights[i] > 0) {
                intervals.push_back(
                    {max(0, i - lights[i]), min(n - 1, i + lights[i])});
            }
        }
        sort(intervals.begin(), intervals.end());
        vector<vector<int>> merged;
        for (auto& cur : intervals) {
            if (!merged.empty() && merged.back()[1] + 1 >= cur[0]) {
                merged.back()[1] = max(merged.back()[1], cur[1]);
            } else {
                merged.push_back(cur);
            }
        }
        int covered = 0;
        int ans = 0;
        for (auto& seg : merged) {
            if (seg[0] > covered) {
                int gap = seg[0] - covered;
                ans += (gap + 2) / 3;
            }
            covered = seg[1] + 1;
        }
        if (covered < n) {
            ans += (n - covered + 2) / 3;
        }

        return ans;
    }
};
