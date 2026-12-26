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
    vector<vector<string>> accountsMerge(vector<vector<string>>& accounts) {
      unordered_map<string,int> mpp;
      int n = accounts.size();
      Disjointset ds(n);
      for(int i = 0;i<n;i++){
        for(int j = 1;j<accounts[i].size();j++){
            if(mpp.find(accounts[i][j]) == mpp.end()){
            mpp[accounts[i][j]] = i;
            }
            else{
                ds.unionbysize(i,mpp[accounts[i][j]]);
            }
        }
      } 
      vector<string> mergedmail[n];
      for(auto it : mpp){
        string mail = it.first;
        int index = ds.findulp(it.second);
        mergedmail[index].push_back(mail);
      } 

      vector<vector<string>> ans;
      for(int i = 0;i<n;i++){
        if(mergedmail[i].size()==0) continue;
        sort(mergedmail[i].begin(),mergedmail[i].end());
        vector<string> temp;
        temp.push_back(accounts[i][0]);
        for(auto it : mergedmail[i]){
            temp.push_back(it);

        }
        ans.push_back(temp);
      }
         return ans;
    }
};