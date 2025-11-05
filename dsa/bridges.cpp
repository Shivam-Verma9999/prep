#include <bits/stdc++.h>

using namespace std;

class Solution {
public:
    vector<vector<int>> paths = {{1,0}, {-1,0}, {0,1}, {0,-1}};
    
    bool isValid(int x, int y, vector<vector<int>> &grid){
        return x >=0 && x < grid.size() && y >=0 && y < grid.size();
    }
    
    void bfsHelper(int i, int j, vector<vector<int>> &grid,vector<vector<bool>> &visited, queue<pair<int, pair<int, int>>> &boundary){
        
        queue<vector< int>> q;
        set<pair<int,int>> st;
        q.push({i,j});
        while(!q.empty()){
            auto cell = q.front();
            q.pop();
            int x = cell[0];
            int y = cell[1];

            if(visited[x][y]) continue;
            visited[x][y] = true;

            for(auto p : paths){
                int new_x = x + p[0];
                int new_y = y + p[1];

                if(!isValid(new_x, new_y, grid)) continue;

                if(grid[new_x][new_y] == 1){
                    q.push({new_x, new_y});
                    grid[new_x][new_y] = 2;
                }else if(st.find({new_x, new_y}) == st.end()){
                    st.insert({new_x, new_y});
                    boundary.push({1,{new_x, new_y}});
                }

            }

        }

    } 

    void detectFirstIsland(int id,vector<vector<int>> & grid,vector<vector<bool>> &visited, queue<pair<int, pair<int, int>>> &boundary){
        int n = grid.size();
        for(int i =0; i < n; i++){
            for(int j =0; j < n; j++){
                if(grid[i][j] == 1){
                    bfsHelper(i,j, grid, visited, boundary);
                    return;
                }
            }
        }
    }

    int shortestBridge(vector<vector<int>>& grid) {
        int n = grid.size();
        int id = 2;
        queue<pair<int, pair<int, int>>> boundary;
        vector<vector<bool>> visited(n, vector<bool>(n, false));
        detectFirstIsland( id,grid, visited, boundary);

        int res =0;
        
        while(!boundary.empty()){
            auto b = boundary.front();
            boundary.pop();
            int x = b.second.first;
            int y = b.second.second;
            int dist = b.first;
            if(visited[x][y]) continue;
            visited[x][y] = true;

            for(auto p : paths){
                int new_x = x + p[0];
                int new_y = y + p[1];

                if(!isValid(new_x, new_y, grid) || visited[new_x][new_y]) continue;

                if(grid[new_x][new_y] == 1) return dist;

                boundary.push({dist+1, {new_x, new_y}});

            }
        }

        return res;

    }
};


int main(){
    vector<vector<int>> grid = {
        {1,0},
        {0,1}
    };
    Solution sol;
    cout << sol.shortestBridge(grid);
}