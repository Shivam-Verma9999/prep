#include<bits/stdc++.h>
#include <ostream>
#include <vector>

using namespace std;

class Solution{
public:

	vector<int> dist, low;
	vector<vector<int>> res;
	vector<vector<int>> graph;

	Solution(int n, vector<vector<int>> &edges){
		dist.resize(n,-1);
		low.resize(n,-1);
		graph.resize(n, vector<int>());
		for(int i=0 ; i < edges.size(); i++){
			int u = edges[i][0];
			int v = edges[i][1];

			graph[u].push_back(v);
			graph[v].push_back(u);
		}


	}

	void dfs(int u, int parent, int time){

		// Tarjan's Algorithm to find critical connections/ bridges
		dist[u] = low[u] = time++;

		for(auto v : graph[u]){
			if(v == parent) continue;
			if(dist[v] == -1){
				dfs(v,u,time);
				low[u] = min(low[u], low[v]);
				if(low[v] > dist[u]) res.push_back({u,v});
			}else{
				low[u] = min(low[u], low[v]);
			}
		}

	}


	vector<vector<int>> criticalEdges(){

		dfs(0,-1,0);
		return res;

	}
};

int main(){
	vector<vector<int>> edges = {{0,1}, {1,2}, {1, 3}, {2,0}};
	Solution sol(4,edges);
	for(auto e  : sol.criticalEdges()){
		cout << e[0] << " " << e[1] << endl;
	}
	return 0;
}
