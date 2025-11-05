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

class BellmanFord{
    public:
        vector<int> dist;
        vector<int> parent;
        const int INF = INT_MAX;

        void printCycle(int relaxed, int n){
            int temp = relaxed;
            for(int i=0; i < n; i++)
                temp = parent[temp];

            vector<int> path;
            for(int cur = temp;; cur = parent[cur]){
                path.push_back(cur);
                if(cur == temp && path.size() > 1) break;
            }

            reverse(path.begin(), path.end());
            cout << "cycle path "<< endl;
            for(auto a : path){
                cout << a << " ";
            }
            cout << endl;
        }

        void solve(vector<vector<pair<int, int>>> &graph, int src){
            int n = graph.size();
            dist.resize(n,INF);
            dist[src]=0;
            parent.resize(n,-1);
            int relaxed;
            for(int j=0; j< n; j++){
                relaxed = -1;
                for(int i =0;  i < n; i++)
                    for(auto edge : graph[i] )
                    {
                        if(dist[i] == INF) continue;

                        if(dist[edge.first] > dist[i] + edge.second){
                            dist[edge.first] = max(-INF, dist[i]  + edge.second);
                            relaxed = edge.first;
                            parent[edge.first] = i;
                            // cout << " relaxing from " << i << " to " << edge.first << endl; 
                        }
                    }
            }

            if(relaxed != -1){
                cout << "cycle found " << endl;
                printCycle(relaxed, n);
            }else{
                cout << " No cycle present \n";
            }
        }
};

int main()
{
    redirectStreamsToFiles("input.txt", "output.txt");

    int nodes, edges;
    cin >> nodes >> edges;

    vector<vector<pair<int, int>>> graph(nodes, vector<pair<int, int>>());
    for (int i = 0; i < edges; i++)
    {
        int x, y, weight;
        cin >> x >> y >> weight;
        graph[x].push_back({y, weight});
        // graph[y].push_back({x, weight});
    }

    BellmanFord bellman;
    bellman.solve(graph, 1);
   
    resetStream();
    return 0;
}
