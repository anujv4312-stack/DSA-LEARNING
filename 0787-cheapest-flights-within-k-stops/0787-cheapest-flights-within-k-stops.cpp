class Solution {
public:
    int findCheapestPrice(int n, vector<vector<int>>& flights, int src, int dst, int k) {
        vector<vector<pair<int,int>>> adjls(n);
        for(auto it : flights){
            adjls[it[0]].push_back({it[1],it[2]});
        }

        queue<pair<int,pair<int,int>>> q;
        vector<int> dist(n,INT_MAX);
        q.push({0,{src,0}});
        dist[src] = 0;
        while(q.empty()!=true){
            int steps = q.front().first;
            int node = q.front().second.first;
            int wt = q.front().second.second;
            q.pop();
            if(steps >k) continue;
            for(auto it : adjls[node]){
                int adjnode = it.first;
                int adjwt = it.second;
                if(adjwt+wt < dist[adjnode] && steps<=k){
                    q.push({steps+1,{adjnode,adjwt+wt}});
                    dist[adjnode] = adjwt+wt;
                }
            }
        }

        if(dist[dst] == INT_MAX){
            return -1;
        }

        return dist[dst];
    }
};