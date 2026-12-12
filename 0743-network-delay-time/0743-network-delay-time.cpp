class Solution {
public:
    int networkDelayTime(vector<vector<int>>& times, int n, int k) {
      vector<vector<int>> dist(n+1,vector<int>(n+1,INT_MAX));
      for(int i = 0;i<=n;i++){
        dist[i][0] = 0;
        dist[0][i] = 0;
      }
      for(int i = 0;i<=n;i++){
        dist[i][i] = 0;
      }
      for(auto it : times){
        int u = it[0];
        int v = it[1];
        int wt = it[2];
        dist[u][v] = wt;
      }
    for(int p = 1;p<=n;p++){
        for(int i = 1;i<=n;i++){
            for(int j = 1;j<=n;j++){
                if(dist[i][p] != INT_MAX && dist[p][j] != INT_MAX && i!=j){
                  dist[i][j] = min(dist[i][j] , dist[i][p]+dist[p][j]);
            }
        }
    }
    }
    int maxi = INT_MIN;
    for(int i = 1;i<=n;i++){
        if(dist[k][i] == INT_MAX){
            return -1;
        }
        else if(dist[k][i] > maxi){
            maxi = dist[k][i];
        }
    }
    return maxi;
    }
};