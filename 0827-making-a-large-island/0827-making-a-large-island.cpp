class Disjointset{
    vector<int> size,parent;

public:
   Disjointset(int n){
       size.resize(n+1,1);
       parent.resize(n+1);
       for(int i = 0;i<=n;i++){
           parent[i] = i;
       }
   }
     int findulp(int node){
         if(node == parent[node]){
             return node;
         }

         return parent[node] = findulp(parent[node]);
     }  

     void unionbysize(int u ,int v){
         int ulp_u = findulp(u);
         int ulp_v = findulp(v);

         if(ulp_u == ulp_v){
             return;
         }
         if(size[ulp_u] < size[ulp_v]){
             parent[ulp_u] = ulp_v;
             size[ulp_v] += size[ulp_u];
         }

         else{
             parent[ulp_v] = ulp_u;
             size[ulp_u] += size[ulp_v];
         }
     }
     int getsize(int ulp){
    return size[ulp];
}
   };
class Solution {
public:
    int largestIsland(vector<vector<int>>& grid) {
      int n = grid.size();
      int m = grid[0].size();
      Disjointset ds(n*m);
      for(int i = 0;i<n;i++){
        for(int j = 0;j<m;j++){
            if(grid[i][j] == 1){
                int row[4] = {-1,0,1,0};
                int col[4] = {0,1,0,-1};
                for(int k = 0;k<4;k++){
                    int rrow = i+row[k];
                    int ccol = j+col[k];
                    if(rrow >= 0 && rrow < n && ccol >= 0 && ccol < m && grid[rrow][ccol] == 1){
                    int node1 = i*m+j;
                    int node2 = rrow*m+ccol;
                    ds.unionbysize(node1,node2); 
                    }  
                }
            }
        }

      }
      vector<int> ans;
      for(int i = 0;i<n;i++){
        for(int j = 0;j<m;j++){
            set<int> st;
            int cnt = 0;
            if(grid[i][j] == 0){
                int row[4] = {-1,0,1,0};
                int col[4] = {0,1,0,-1};
                for(int k = 0;k<4;k++){
                    int rrow = i+row[k];
                    int ccol = j+col[k];
                    if(rrow >= 0 && rrow < n && ccol >= 0 && ccol < m && grid[rrow][ccol] == 1){
                    int node = rrow*m+ccol;
                    int ulp = ds.findulp(node);
                    st.insert(ulp);
                    }  
                }
                for(auto it : st){
                        cnt = cnt+ ds.getsize(it);
                    }
                    cnt = cnt+1;
                    ans.push_back(cnt);
            }
        }
      }
      if(ans.size() == 0) {
    return n*m;
}
      int maxi = INT_MIN;
      for(int i = 0;i<ans.size();i++){
        if(ans[i]>maxi){
            maxi = ans[i];
        }
      }
      return maxi;
    }
};