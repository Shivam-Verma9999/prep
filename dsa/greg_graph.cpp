//https://codeforces.com/problemset/problem/295/B

#include <bits/stdc++.h>

using namespace std;

int main(){
    int nodes;
    cin >> nodes;
    const int INF = INT_MAX;
    vector<vector<int>> graph(nodes , vector<int>());
    vector<vector<int>> dist(nodes, vector<int>(nodes, INT_MAX));
    vector<int> active(nodes, true);
    for(int i=0; i < nodes; i++){
        for(int j=0; j < nodes; j++)
        {
            int weight;
            cin >> weight;
            graph[i].push_back(weight);
            dist[i][i] = 0;
            dist[j][j] =0;
            dist[i][j] = weight;
        }
    }

    vector<int> remove(nodes);
    for(int i=nodes-1; i >=0; i--){
        int temp;
        cin >> temp;
        remove[i] = temp-1;
        active[i] = false;
    }

    for(int k=0; k < nodes; k++){
        if(!active[k]) continue;
        for(int i=0; i < nodes; i++){
            if(!active[i]) continue;
            for(int j=0; j <nodes; j++){
                if(!active[i]) continue;
                if(dist[i][k] < INF && dist[k][j] < INF){
                    dist[i][j] = min(dist[i][j], dist[i][k] + dist[k][j]);
                }
            }
        }
    }

    vector<int> res;
    set<pair<string, string>> st;
    for(auto a : remove){
        active[a] = true;
        // cout <<" new active node " << a << endl;

        // dist from i to new_node
        for(int i=0; i < nodes; i++){
                if(!active[i]) continue;
                for(int j=0; j < nodes; j++){
                    if(!active[j]) continue;
                    if(dist[j][i] < INF && dist[i][a] < INF)
                        dist[j][a] = min(dist[j][a], dist[j][i] + dist[i][a]);
                }
        }


        // dist from new_node to i
        for(int i=0; i < nodes; i++){
                if(!active[i]) continue;
                for(int j=0; j < nodes; j++){
                    if(!active[j]) continue;
                    if(dist[a][i] < INF && dist[i][j] < INF)
                        dist[a][j] = min(dist[a][j], dist[a][i] + dist[i][j]);
                }
        }

        for(int i =0; i < nodes; i++){  
            if(!active[i]) continue;
            for(int j=0; j < nodes; j++){
                if(!active[j]) continue;
                if(dist[i][a] < INF && dist[a][j] < INF){
                    dist[i][j] = min(dist[i][j], dist[i][a] + dist[a][j]);
                }
            }
        }

        long long sum =0;

        for(int i=0; i < nodes; i++){
            if(!active[i]) continue;
            for(int j=0; j < nodes; j++){
                if(!active[j]) continue;
                sum += dist[i][j];
            }
        }
        // cout << " inserting " << sum << " for node: " << a << endl; 
        res.push_back(sum);

    }

    for(int i=res.size()-1; i >=0 ; i-- )
    {
        cout << res[i] << " ";
    }

    return 0;
    

}