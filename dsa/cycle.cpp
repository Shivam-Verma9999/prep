#include<bits/stdc++.h>
using namespace std;
class Solution {
public:

    bool dfsHelper(int node, int c,vector<int> &color, vector<vector<int>>&dislikes, vector<bool> &vis){
        vis[node] = true;
        color[node] = c;

        for(auto to : dislikes[node] ){
            if(!vis[to]){
                bool isValid = dfsHelper(to, (c+1)%2, color, dislikes, vis);
                if(!isValid) return false;
            } else if(color[to] == c) {
                return false;
            }
        }
        return true;
    }

    bool possibleBipartition(int n, vector<vector<int>>& dislikes) {
        
        vector<vector<int>> graph(n, vector<int>());
        vector<bool> vis(n, false);
        vector<int> color(n, -1);
        for(auto p : dislikes){
            graph[p[0]-1].push_back(p[1]-1);
        }

        for(int i=0; i < n; i++){
            if(!vis[i]){
                bool valid = dfsHelper(i,0,color, graph, vis);
                if(!valid) return false;
            }
        }

        return true;

    }
};

int main(){
    vector<vector<int>> dislikes=  {{1,2},{1,3},{2,3}};
    Solution sol;
    
    cout << sol.possibleBipartition(3, dislikes);
}