class Solution {
public:
    int countPaths(int n, vector<vector<int>>& roads) {
        int mod = (int)(1e9+7);
        vector<vector<pair<int,int>>> adjls(n);
        for(auto it : roads){
            adjls[it[0]].push_back({it[1],it[2]});
            adjls[it[1]].push_back({it[0],it[2]});
        }
        priority_queue<pair<long long,int>,
       vector<pair<long long,int>>,
       greater<pair<long long,int>>> pq;
        vector<long long> dist(n,LLONG_MAX);
        vector<int> ways(n,0);
        ways[0] = 1;
        dist[0] = 0;
        pq.push({0,0});

        while(pq.empty()!=true){
            int node = pq.top().second;
            long long wt = pq.top().first;
            pq.pop();
            
            for(auto it : adjls[node]){
                int adjnode = it.first;
                int adjwt = it.second;
                if(adjwt+wt < dist[adjnode]){
                    dist[adjnode] = adjwt+wt;
                    pq.push({adjwt+wt,adjnode});
                    ways[adjnode] = ways[node];
                }
                else if (adjwt+wt == dist[adjnode]){
                    ways[adjnode] = (ways[adjnode] + ways[node])%mod;
                }
            }
        }
        return ways[n-1]%mod;
    }
};