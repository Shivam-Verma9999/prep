#include <bits/stdc++.h>
using namespace std;



class Dsu{
public:
    
    vector<int> parent;
    vector<int> size;

    Dsu(int n ){
        parent.resize(n);
        size.resize(n);
        for(int i=0; i < n; i++){
            parent[i] = i;
            size[i] = i;
        }
    }

    int find(int a){
        
        int par_a = parent[a];
        if(a == par_a) return par_a;

        return  parent[a] = find(parent[a]);
    }

    bool unionBySize(int a, int b){


        int par_a = find(a);
        int par_b = find(b);

        if(par_a == par_b) return false;

        if(size[par_a] < size[par_b]){
            parent[par_a] = par_b;
            size[par_b] += size[par_a];
        }else{
            parent[par_b] = par_a;
            size[par_a] += size[par_b];
        }
        return true;

    }
};

class Solution {
public:

    vector<vector<int>> paths = {{0,1},{0,-1},{1,0},{-1,0}};
    vector<vector<int>> joinPaths = {{0,1},{0,-1},{1,0},{-1,0}};

    bool isValid(int x, int y, vector<vector<int>> &grid){
        return x >=0 && x < grid.size() && y >=0 && y < grid.size();
    }

    void bfsHelper(int i, int j, vector<vector<bool>> &visited, vector<vector<int>> &grid, Dsu &dsu){
        queue<vector<int>> q;
        q.push({i,j});
        int columns = grid[0].size();

        while(!q.empty()){
            auto point = q.front();
            q.pop();
            int x = point[0];
            int y = point[1];
            if(visited[x][y]) continue;
            visited[x][y] = true;
            int currentNode = i*columns + j;
            for(auto p : paths){
                int new_x = x + p[0];
                int new_y = y + p[1];
                int neighborNode = new_x *columns + new_y;
                if(isValid(new_x, new_y, grid) && !visited[new_x][new_y] && grid[new_x][new_y] == 1){
                    q.push({new_x, new_y});
                    dsu.unionBySize(currentNode, neighborNode);
                }
            }
        }
    }

    int largestIsland(vector<vector<int>>& grid) {
        int n = grid.size();
        int m = grid[0].size();
        vector<vector<bool>> visited(n, vector<bool>(n, false));
        Dsu dsu(n*m);
        int maxRes = INT_MIN;

        for(int i=0; i < n; i++ ){
            for(int j=0; j <n; j++){
                if(grid[i][j] == 1 && !visited[i][j] ){
                    bfsHelper(i,j,visited,grid,dsu);
                    int node = i*m + j;
                    maxRes = max(maxRes, dsu.size[dsu.find(node)]);
                }
            }
        }


        for(int i=0; i < n; i++){
            for(int j=0; j < n ;j++){
                if(grid[i][j] == 0){
                    int temp_res = 1;
                    set<int> st;
                    for(auto p : joinPaths){
                        int new_x = i+ p[0];
                        int new_y = j + p[1];

                        if(!isValid(new_x, new_y, grid) || grid[new_x][new_y] == 0) continue;
                        
                        int n_node = new_x * m + new_y;

                        int point_par = dsu.find(n_node);

                        if(st.find(point_par) == st.end()){
                            st.insert(point_par);
                            temp_res += dsu.size[point_par];
                        }
                     }
                     maxRes = max(maxRes, temp_res);
                }
            }
        } 

        return maxRes;

    }
};

int main(){
    vector<vector<int>> grid = {
        {1,1},
        {1,1}
    };

    Solution sol;
    cout << sol.largestIsland(grid);
}