#include <iostream>
#include <vector>
#include <stack>
#include <algorithm>

using namespace std;

void dfs1(int node, vector<vector<int>>& graph, vector<bool>& visited, stack<int>& order) {
    visited[node] = true;
    for (int next : graph[node]) {
        if (!visited[next]) {
            dfs1(next, graph, visited, order);
        }
    }
    order.push(node); // Push the node into stack once DFS is finished for that node
}

void dfs2(int node, vector<vector<int>>& revGraph, vector<bool>& visited, vector<int>& component) {
    visited[node] = true;
    component.push_back(node);
    for (int next : revGraph[node]) {
        if (!visited[next]) {
            dfs2(next, revGraph, visited, component);
        }
    }
}

int countMagicBoxes(int N, vector<int>& A) {
    // Create the graph and its reversed graph
    vector<vector<int>> graph(N), revGraph(N);
    for (int i = 0; i < N; i++) {
        int next = (i + A[i] + 1) % N;
        graph[i].push_back(next);
        revGraph[next].push_back(i);
    }
    
    // Step 1: Perform DFS to get the finish order in stack
    stack<int> order;
    vector<bool> visited(N, false);
    for (int i = 0; i < N; i++) {
        if (!visited[i]) {
            dfs1(i, graph, visited, order);
        }
    }
    
    // Step 2: Reverse DFS to find SCCs
    fill(visited.begin(), visited.end(), false);
    int magicBoxCount = 0;
    
    while (!order.empty()) {
        int node = order.top();
        order.pop();
        
        if (!visited[node]) {
            vector<int> component;
            dfs2(node, revGraph, visited, component);
            
            // If the component has more than 1 node or a self-loop, it's a magic box
            if (component.size() > 1) {
                magicBoxCount += component.size();
            } else {
                // Check if the single node has a self-loop
                if (graph[component[0]].size() > 0 && graph[component[0]][0] == component[0]) {
                    magicBoxCount++;
                }
            }
        }
    }
    
    return magicBoxCount;
}

int main() {
    int T;
    cin >> T;
    
    while (T--) {
        int N;
        cin >> N;
        vector<int> A(N);
        for (int i = 0; i < N; i++) {
            cin >> A[i];
        }
        
        cout << countMagicBoxes(N, A) << endl;
    }
    
    return 0;
}
