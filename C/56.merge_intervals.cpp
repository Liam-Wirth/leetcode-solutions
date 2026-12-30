#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<vector<int>> merge(vector<vector<int>>& intervals) {
        //quickSort(intervals, 0, intervals.size() -1);
        sort(intervals.begin(), intervals.end());
        // now that we have a sorted list, we will "munch" our way through the array, continuously comparing our current, and next intervals to see if they overlap, and if they do, then merging them and removing the element.
        vector<vector<int>> out;
        out.push_back(intervals[0]);
        for(int i = 1; i< intervals.size(); i++) {
            vector<int> cur = intervals[i];
            vector<int> last = out.back();
            if(last[1] >= cur[0]){ // these intervals are touching
                // now we need to determine how they are overlapping.
                out.back()[0] = min(cur[0], last[0]);
                out.back()[1] = max(cur[1], last[1]);


            } else { // the largest possible interval so far is done!
                out.push_back(cur);
            }
        }
        return out;
    }
    void quickSort(vector<vector<int>>& vec, int low, int high) {
        if(low < high) {
            int pi = part(vec, low, high);
            quickSort(vec, low, pi -1);
            quickSort(vec, pi+1, high);
        }
    }
    int part(vector<vector<int>> & vec, int low, int high) {
        int pivot = vec[high][0];
        int i = low -1;
        for (int j = low; j< high; j++) {
            if(vec[j][0] <= pivot) {
                i++;
                swap(vec[i], vec[j]);
            }
        }
        swap(vec[i+1], vec[high]);
        return i+1;
    }
};
