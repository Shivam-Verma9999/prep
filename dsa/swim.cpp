#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    
    vector<vector<int>> path =  {{0,1}, {0,-1},{1,0},{-1,0}};

    bool isValid(int x, int y, vector<vector<int>>&grid){
        return x >=0 && x < grid.size() && y >=0 && y < grid.size();
    }

    int swimInWater(vector<vector<int>>& grid) {
        int n  = grid.size();
        int INF = n*n+1;
        vector<vector<int>> dist(n, vector<int>(n,INF));
        vector<vector<bool>> visited(n, vector<bool>(n,false));
        priority_queue<vector<int>, vector<vector<int>>, greater<vector<int>>> q;

        dist[0][0] = 0;
        q.push({0,0,0});

        while(!q.empty()){
            auto top = q.top();
            q.pop();
            int w = top[0];
            int i = top[1];
            int j = top[2];

            if(visited[i][j]) continue;

            visited[i][j] = true;

            for(auto p : path){
                int new_i = i+ p[0];
                int new_j = j + p[1];
                
                if(!isValid(new_i, new_j, grid)) continue;

                int next_w = abs(grid[i][j]-grid[new_i][new_j]);

                if(dist[new_i][new_j] > max(dist[i][j],next_w)){
                    dist[new_i][new_j] = max(dist[i][j],next_w);
                    q.push({dist[new_i][new_j], new_i, new_j});
                }
            }

        }


        return dist[n-1][n-1];



    }
};


int main(){
    vector<vector<int>> grid = {};
    Solution sol;
    cout << sol.swimInWater(grid);
}