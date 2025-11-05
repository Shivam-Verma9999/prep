#include <bits/stdc++.h>
using namespace std;

class Compare
{
public:
    bool operator()(vector<int> a, vector<int> b)
    {
        return a > b; // Swap the comparison to make it a min-heap
    }
};

class Solution
{
public:
    vector<int> dist;
    int findCheapestPrice(int n, vector<vector<int>> &flights, int src, int dst, int k)
    {
        cout << "k " << k << endl;
        if (src == dst)
            return 0;
        vector<vector<pair<int, int>>> graph(n);
        for (const auto &flight : flights)
        {
            int from = flight[0];
            int to = flight[1];
            int price = flight[2];
            graph[from].push_back({to, price});
        }

        priority_queue<vector<int>, vector<vector<int>>, greater<vector<int>>> pq;
        pq.push({0, src, 0});

        dist.resize(n + 1, INT_MAX);

        dist[src] = 0;

        while (!pq.empty())
        {
            auto top = pq.top();
            pq.pop();
            int cost = top[2], city = top[1], stops = top[0];
            cout << "popping " << cost << " " << city << " " << stops << " k: " << k << endl;
            if (stops > k)
            {
                cout << "exiting from popped value as hops are exceeded: stops: " << stops << " k: " << k << " \n";
                continue;
            }

            for (auto _n : graph[city])
            {   
                cout << " from " << city << endl;
                int neighbor = _n.first;
                int price = _n.second;
                int newCost = cost + price;
                int newStops = stops + 1;
                cout << "new " << newCost << " " << neighbor << " " << newStops << "exis_cost_neigh " << dist[neighbor] << endl;
                if (newCost < dist[neighbor])
                {
                    dist[neighbor] = newCost;
                    pq.push({newStops, neighbor, newCost});
                    cout << "inserting " << newCost << " " << neighbor << " " << newStops << endl;
                }
            }
        }

        return dist[dst] == INT_MAX ? -1 : dist[dst];
    }
};

int main()
{
    vector<vector<int>> flights = {{0, 1, 5}, {1, 2, 5}, {0, 3, 2}, {3, 1, 2}, {1, 4, 1}, {4, 2, 1}};
    Solution s;

    cout << s.findCheapestPrice(5, flights, 0, 2, 2) << endl;
    for (auto d : s.dist)
    {
        for (auto x : s.dist)
        {
            cout << x << " ";
        }
        cout << endl;
    }
    cout << " ddd" << endl;
}