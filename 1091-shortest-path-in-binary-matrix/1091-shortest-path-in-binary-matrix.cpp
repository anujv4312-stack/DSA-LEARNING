class Solution {
public:
    int shortestPathBinaryMatrix(vector<vector<int>>& grid) {
        if(grid[0][0]== 1){
            return -1;
        }
       queue<pair<int,pair<int,int>>> q;
       int r = grid.size();
       int c = grid[0].size();
       vector<vector<int>> dist(r,vector<int>(c,INT_MAX));
       q.push({1,{0,0}});
       dist[0][0] = 1;
       while(q.empty() != true){
        int distance = q.front().first;
        int row = q.front().second.first;
        int col = q.front().second.second;
        q.pop();
        if(row == r-1 && col == c-1){
            return distance;
        }
        int drow[] = {-1,-1,0,1,1,1,0,-1};
        int dcol[] = {0,1,1,1,0,-1,-1,-1};
        for(int i = 0;i<8;i++){
            int newrow = row+drow[i];
            int newcol = col+dcol[i];

            if(newrow >= 0 && newcol >=0 && newrow <r && newcol <c && grid[newrow][newcol]==0){
                if(dist[newrow][newcol]>distance+1){
                    q.push({distance+1,{newrow,newcol}});
                    dist[newrow][newcol] = distance+1;
                }
            }
        }
       }
       return -1;
    }
};