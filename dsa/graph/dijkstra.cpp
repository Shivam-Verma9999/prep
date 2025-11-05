#include "bits/stdc++.h"

using namespace std;

streambuf *cinbuf;
streambuf *coutbuf;

ifstream in;
ofstream out;

void redirectStreamsToFiles(string inputFileName, string outputFileName)
{
    in.open(inputFileName);
    if (!in)
    {
        cerr << "Failed to open input file\n";
        exit(1);
    }
    cinbuf = cin.rdbuf();  // Save old cin buffer
    cin.rdbuf(in.rdbuf()); // Redirect cin

    out.open(outputFileName);
    if (!out)
    {
        cerr << "Failed to open output file\n";
        exit(1);
    }
    coutbuf = cout.rdbuf();  // Save old cout buffer
    cout.rdbuf(out.rdbuf()); // Redirect cout
};

void resetStream()
{
    cin.rdbuf(cinbuf);
    cout.rdbuf(coutbuf);

    in.close();
    out.close();
}

class Dijkstra{
    public:
        vector<int> d;
        vector<int> p;
        vector<vector<pair<int,int>>> graph;
        const int INFINITE = 1e9;
        int sourceNode;

        Dijkstra(int source, vector<vector<pair<int,int>>> graph){
            d.resize(graph.size(), INFINITE);
            p.resize(graph.size(), -1);
            this->graph = graph;
            this->sourceNode = source;
            d[source] = 0;
        }

        void solve(){
            d[sourceNode] =0;
            vector<bool> u(graph.size(), false);
            priority_queue<pair<int,int>, vector<pair<int,int>>, greater<pair<int,int>>> q;
            q.push({0,sourceNode});
            
            while(!q.empty()){
                auto closestNode = q.top();
                q.pop();
                int current_node = closestNode.second;
                if(u[current_node]) continue;

                u[current_node] = true;

                for(auto neighbour_node : graph[current_node]){
                    int next_node = neighbour_node.first, next_weight = neighbour_node.second;

                    if(d[next_node]  > d[current_node] + next_weight){
                        d[next_node] = d[current_node] + next_weight;
                        q.push({d[next_node], next_node});
                        p[next_node] = current_node;
                    }
                }
            }
        }
};

int main()
{
    redirectStreamsToFiles("input.txt", "output.txt");

    int nodes, edges;
    cin >> nodes >> edges;

    vector<vector<pair<int, int>>> graph(nodes + 1, vector<pair<int, int>>());
    for (int i = 0; i < edges; i++)
    {
        int x, y, weight;
        cin >> x >> y >> weight;
        graph[x].push_back({y, weight});
        // graph[y].push_back({x, weight});
    }
    int source = 1;
    Dijkstra* dij = new Dijkstra(source, graph);
    dij->solve();

    for(int i =1; i <= nodes; i++){
        if(i == source) continue;
        cout<< dij->d[i] << endl; 
    }

    resetStream();
    return 0;
}
