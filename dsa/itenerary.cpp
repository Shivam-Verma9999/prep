#include <bits/stdc++.h>
using namespace std;


class Solution {
public:

    bool dfsHelper(string node, map<string,multiset<string>> &graph, map<pair<string, string>, int> &edgeCount, vector<string> &res, int totalEdges){

        res.push_back(node);
        cout << " " << node ;
        if(totalEdges+1 == res.size()){
            return true;
        } 

        
        for(auto to : graph[node]){
            if(edgeCount[{node, to}] > 0){
                // res.push_back(to);
                edgeCount[{node, to}]--;
                //if(edgeCount[{node, to}] == 0) graph[node].erase(to);
                // cout << " ["<< node <<","<< to << "]" << edgeCount[{node, to}] << endl;
                bool foundPath = dfsHelper(to, graph, edgeCount, res, totalEdges);
                if(foundPath){
                    return true;
                }
                edgeCount[{node, to}]++;
                // res.pop_back();
            }
        }
        res.pop_back();
        return false;

    }

    vector<string> findItinerary(vector<vector<string>>& tickets) {
        vector<string> res;
        map<pair<string, string>, int> edgeCount;

        map<string,multiset<string>> graph;

        for(auto tk: tickets){
            //cout<<tk.size()<<endl;
            graph[tk[0]].insert(tk[1]);
            //cout<<"inserted in graph"<<endl;
            edgeCount[{tk[0], tk[1]}]++;
            //cout << "["<< tk[0] <<","<< tk[1] << "]" << edgeCount[{tk[0], tk[1]}] << endl;
        }

        string startingPoint ="1";
        //cout << "fgg";
        dfsHelper(startingPoint, graph, edgeCount, res, tickets.size() );

        return res;
    }
};



int main(){
    // vector<vector<string>> tickets = {{"JFK","SFO"},{"JFK","ATL"},{"SFO","JFK"},{"ATL","AAA"},{"AAA","ATL"},{"ATL","BBB"},{"BBB","ATL"},{"ATL","CCC"},{"CCC","ATL"},{"ATL","DDD"},{"DDD","ATL"},{"ATL","EEE"},{"EEE","ATL"},{"ATL","FFF"},{"FFF","ATL"},{"ATL","GGG"},{"GGG","ATL"},{"ATL","HHH"},{"HHH","ATL"},{"ATL","III"},{"III","ATL"},{"ATL","JJJ"},{"JJJ","ATL"},{"ATL","KKK"},{"KKK","ATL"},{"ATL","LLL"},{"LLL","ATL"},{"ATL","MMM"},{"MMM","ATL"},{"ATL","NNN"},{"NNN","ATL"}};
    vector<vector<string>> tickets = {{"1", "2"},{"2", "3"},{"1","4"},{"4","1"}};

    Solution sol;
    for(auto route : sol.findItinerary(tickets)){
        cout << route << " > ";
    }
    cout << endl;
}