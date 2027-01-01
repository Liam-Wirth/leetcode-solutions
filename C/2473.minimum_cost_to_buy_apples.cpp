#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<long long> minCost(int n, vector<vector<int>>& roads, vector<int>& appleCost, int k) {
        //cities are 1 to n
        vector<vector<pair<int, int>>> adj(n+1);
        for(auto road: roads){
            int a = road[0], b = road[1], c = road[2];
            adj[a].push_back({b, c});
            adj[b].push_back({a, c});
        }
        
        // need to memorize how to implement pqs on c++ like this cause minheaps are quite the challenge to remember syntactically
        
        vector<long long> res(n);
        for(int start = 1; start<= n; start++) {
            res[start-1] = dijkstra(start, adj, appleCost, n, k);
        }
        return res;


    }
    private:
    long long dijkstra(int start, vector<vector<pair<int, int>>>& adj, vector<int>& apple, int n, int k) {
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<>> pq;

        long long result = INT_MAX;
        vector<int> dist(n+1, INT_MAX);
        dist[start] = 0;
        pq.push({0, start});
        while(!pq.empty()) {
            auto current = pq.top();
            pq.pop();
            int travelCost = current.first;
            int curCity = current.second;
            long long totalCost = (long long)travelCost * (k + 1) + apple[curCity - 1];
            result = min(result, totalCost);

            for(auto& [neighbor, appleCost] : adj[curCity]){
                int next = travelCost + appleCost;
                if(next < dist[neighbor]) {
                    dist[neighbor] = next;
                    pq.push({next, neighbor});
                }
            }
        }
        return result;

    }
};
