//https://codeforces.com/contest/1213/problem/G

#include <bits/stdc++.h>

using namespace std;


class Dsu{
    public:
        vector<pair<int, int>> parent_and_size;
        vector<int> parent;
        vector<int> size;


        Dsu(int nodes){
            dsu.clear();
            for(int i=0; i< nodes; i++)
                dsu.push_back({i,1});
        }

        pair<int,int> parent(int node) {
            pair<int, int> p =dsu[node];

            if(p.first == node) return p;

            p = parent(p.first);
            dsu[node].first = p.first;
            return p;
             
        }

        void union1(int x, int y){
            auto p1 = parent(x);
            auto p2 = parent(y);
            
            if(p1.first != p2.first){

                if(p1.second < p2.second){
                    dsu[p1.first].first = p2.first;
                    dsu[p2.first].second = p1.second + p2.second;
                }else {
                    dsu[p2.first].first = p1.first;
                    dsu[p1.first].second = p1.second + p2.second;
                }
            }
            
        } 
};

int main(){
    int nodes, q;
    cin >> nodes >> q;
    vector<vector<pair<int, int>>> graph(nodes, vector<pair<int,int>>());

    vector< pair<int, pair<int,int> > > edges;
    for(int i=0 ; i < nodes-1; i++ ){
        int a,b,w;
        cin >> a >> b >> w;
        graph[a-1].push_back({b-1,w});
    }

    vector<pair<int, int>> queries;
    for(int i=0; i < q; i++){
        int temp;
        cin >> temp;
        queries.push_back({temp,i});
    }

    sort(queries.begin(), queries.end());
    
    Dsu dsu(nodes);

    vector<long long> res(q);
    set<pair<int,int>> visited;
    for(pair<int,int> x : queries)
    {
        long long  count =0;
        for(int i =0; i < graph.size(); i++){
            for(auto edge: graph[i]){
                if(visited.find({i,edge.first}) != visited.end()) continue;
                if(edge.second > x.first) continue;
                dsu.union1(i, edge.first);
                visited.insert({i,edge.first});
            }
        }
        set<int> set;
        for(auto s: dsu.dsu){
            if(s.second <=1) continue;
            auto parent = dsu.parent(s.first);
            if(set.find(parent.first) != set.end()) continue;
            set.insert(parent.first);
            int node_count = parent.second;
         
            count += (node_count * (node_count-1))/2;
        }
        res[x.second] = count;
    }

    for(auto a : res){
        cout << a <<" ";
    }

    return 0;
}