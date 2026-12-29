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
    int removeStones(vector<vector<int>>& stones) {
        int n = stones.size();
        int row = 0;
        int col = 0;
        for(auto it: stones){
            row = max(row,it[0]);
            col = max(col,it[1]);
        }
        Disjointset ds(row+col+1);
        set<int> st;
        for(auto it : stones){
            int rrow = it[0];
            int ccol = row+it[1]+1;
            ds.unionbysize(rrow,ccol);
            st.insert(rrow);
            st.insert(ccol);
        }
        int cnt = 0;
        for(auto it : st){
            if(ds.findulp(it) == it){
                cnt++;
            }
        }
        return n-cnt;
    }
};