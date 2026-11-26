// 1254. Number of Closed Islands
class Solution {
private:
    vector<vector<int>>dirs = {{0,1},{0,-1},{1,0},{-1,0}};
    bool dfs(vector<vector<int>>& grid,int& m,int& n,vector<vector<bool>>& seen,int x,int y){
        seen[x][y] = true;
        bool ans = true;
        if( x == 0 || x == m-1 || y == 0 || y == n-1) {
            ans = false;
        }
        int newX,newY;
        for(auto& dir: dirs){
            newX = x + dir[0];
            newY = y + dir[1];
            if( newX >= 0 && newX < m && newY >= 0 && newY < n && grid[newX][newY] == 0 && !seen[newX][newY]) 
            ans &= dfs(grid,m,n,seen,newX,newY);
        }
        return ans;
    }

    queue<pair<int,int>>q;
    bool bfs(vector<vector<int>>& grid,int& m,int& n,vector<vector<bool>>& seen,int i,int j){
        q.push({i,j});
        seen[i][j] = true;
        int newX,newY;
        bool ans = true;
        while(!q.empty()){
            auto [x,y] = q.front(); q.pop();
            if( x == 0 || x == m-1 || y == 0 || y == n-1) {
                ans = false;
            }
            for(auto& dir: dirs){
                newX = x + dir[0];
                newY = y + dir[1];
                if( newX >= 0 && newX < m && newY >= 0 && newY < n && grid[newX][newY] == 0 && !seen[newX][newY]){
                    q.push({newX,newY});
                    seen[newX][newY] = true;
                }
            }
        }
        return ans;
    }
public:
    int closedIsland(vector<vector<int>>& grid) {
        // count groups of 0 which is land
        // and one important thing is that the points beyond the grid are not considered as water explicitly
        // therefore any land (0) touching the boundary will not be a island, now we can simply do bfs/dfs
        // and do not perform early stopping, find the complete patch of bad island rather than permaturally returning false
        // since we might return early from a bad island by only covering a part of it (marking seen), due to which 
        // we might explore its other part which might look good and can cause issues.
        int m = grid.size(), n = grid[0].size();
        vector<vector<bool>>seen(m,vector<bool>(n,false));
        int islands = 0;
        bool safeIsland;
        for(int i = 0; i < m; i++){
            for(int j = 0; j < n; j++){
                if(grid[i][j] == 0 && !seen[i][j]){
                    safeIsland = true;
                    
                    // dfs
                    // if(!dfs(grid,m,n,seen,i,j)) safeIsland = false;
                    
                    // bfs
                    if(!bfs(grid,m,n,seen,i,j)) safeIsland = false;
                    
                    if(safeIsland) islands++;
                }
            }
        } 
        return islands;
    }
};