class Solution {
public:
    int findTheCity(int n, vector<vector<int>>& edges, int distanceThreshold) {
        vector<vector<int>> dist(n, vector<int>(n, 1e8));

for(int i = 0; i < n; i++){
    dist[i][i] = 0;
}

for(auto it : edges){
    int u = it[0];
    int v = it[1];
    int wt = it[2];

    dist[u][v] = wt;
    dist[v][u] = wt;
}
        for(int k = 0;k<n;k++){
            for(int i = 0 ; i<n;i++){
                for(int j = 0;j<n;j++){
                    dist[i][j] = min(dist[i][j],dist[i][k]+dist[k][j]);
                }
            }
        }
        int cnt = 0;
        int node = 0;
        int mini = INT_MAX;
        for(int i = 0;i<n;i++){
            cnt = 0;
            for(int j = 0;j<n;j++){
                if(dist[i][j] <= distanceThreshold ){
                    cnt++;
                }
            }
            if(cnt<=mini){
              mini = cnt;
              node = i;
            }
        }

        return node;
    }
};