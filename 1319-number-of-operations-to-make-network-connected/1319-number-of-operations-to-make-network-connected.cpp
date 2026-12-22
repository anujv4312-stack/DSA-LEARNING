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
   };


class Solution {
public:
    int makeConnected(int n, vector<vector<int>>& connections) {
        Disjointset ds(n);
        int cnt = 0;
        for(auto it : connections){
            int u = it[0];
            int v = it[1];
            if(ds.findulp(u) == ds.findulp(v)){
                cnt++;
            }
            ds.unionbysize(u,v);
        }
        set<int> st;
        for(int i = 0;i<n;i++){
            st.insert(ds.findulp(i));
        }

        int ans = st.size()-1;

        if(cnt>= ans){
            return ans;
        }
        return -1;
    }
};