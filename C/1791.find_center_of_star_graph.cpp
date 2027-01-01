#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int findCenter(vector<vector<int>>& edges) {
        // center is whatever node gets shared between the first two edges
        int a = edges[0][0];
        int b = edges[0][1];
        int c = edges[1][0];
        int d = edges[1][1];
        if( a == c || a == d) return a;
        else return b;
    }
    int naiveCenter(vector<vector<int>>& edges) {
        // center has to be the most frequently mentioned node
        // basically the node that is accessed by every other node in the graph right
        int center = 0;
        map<int, int> connections;
        for(int i = 0; i < edges.size(); i++) {
            connections[edges[i][0]] += 1;
            connections[edges[i][1]] += 1;
        }
        int max = 0;

        for(auto con : connections) {
            if(con.second > max) {
                center = con.first;
                max = con.second;
            }
        }
        return center;
    }
};
