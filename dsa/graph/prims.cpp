#include "bits/stdc++.h"

using namespace std;

streambuf* cinbuf;
streambuf* coutbuf;

ifstream in;
ofstream out;

void redirectStreamsToFiles(string inputFileName, string outputFileName){
in.open(inputFileName);
    if (!in) {
        cerr << "Failed to open input file\n";
        exit(1);
    }
    cinbuf = cin.rdbuf(); // Save old cin buffer
    cin.rdbuf(in.rdbuf()); // Redirect cin

    out.open(outputFileName);
    if (!out) {
        cerr << "Failed to open output file\n";
        exit(1);
    }
    coutbuf = cout.rdbuf(); // Save old cout buffer
    cout.rdbuf(out.rdbuf()); // Redirect cout
};

void resetStream(){
	 cin.rdbuf(cinbuf);
    cout.rdbuf(coutbuf);

    in.close();
    out.close();
}


long long prims(vector<vector<pair<long long , int>>> &graph, int node){
    long long cost = 0ll;
    int total_nodes = graph.size();
    vector<bool> visited(total_nodes,false);
    priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<pair<long long, int>>> q;
    q.push({0, node});

    while(!q.empty()){
        auto cur_node = q.top();
        q.pop();
        if(visited[cur_node.second]) continue;

        cost += cur_node.first;
        visited[cur_node.second] = true;

        // cout << " picked node " << cur_node.second << " " << cur_node.first << endl; 

        for(auto n_node : graph[cur_node.second]){

            if(visited[n_node.second] == false){
                q.push({n_node.first,n_node.second});
                // cout << " inserted node " << cur_node.second << " " << n_node.second << " " << n_node.first << endl; 
            }
        }
    }


    return cost;

}

int parent(int x, vector<int> &vec){
    while(vec[x] != x){
        x = vec[x];
    }
    return x;
}

void union1(int x, int y, vector<int> &vec){
    int a = parent(x, vec);
    int b = parent(y, vec);
    vec[a] = vec[b];
}

long long kruskal(vector<pair<long long , pair<int, int>>> &edges, int nodes){
    long long res =0;
    vector<int>  ds(nodes+1);

    for(int i=0; i < nodes; i++)
        ds[i]=i;

    sort(edges.begin(), edges.end());
    int edge_count = edges.size();
    for(int i=0; i< edge_count; i++){
        auto cur_edge = edges[i];
        int x = cur_edge.second.first;
        int y = cur_edge.second.second;
        if(parent(x,ds) != parent(y,ds)){
            res += cur_edge.first;
            union1(x,y,ds);
        }
    }

    return res;
    



}

void print (vector<vector<pair<long long, int>>> &vec){
    for(int i =0 ; i < vec.size(); i++){
        for(int j=0; j < vec[i].size();j++){
            cout << i <<" " << vec[i][j].second << " " << vec[i][j].first << endl ;
        }
    }
    cout << endl;
}


int main(){
	redirectStreamsToFiles("input.txt", "output.txt");

	int nodes, edges;
    cin >> nodes >> edges;

	vector<vector<pair<long long, int>>> graph(nodes+1, vector<pair<long long, int>>());
	for(int i =0 ; i < edges; i++){
			int x, y, weight;
            cin >> x >> y >> weight;
            graph[x].push_back({weight, y});
            graph[y].push_back({weight, x});
	}

    vector<pair<long long, pair<int, int>>> edges;


    long long cost = prims(graph,1);
    cout << " cost " << cost << endl;

	resetStream();
	return 0;
}
