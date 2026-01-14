#include <bits/stdc++.h>
using namespace std;

// Simple struct to store a location (node) on the map
struct Location {
    int id; // Unique ID of the location
    string name; // Name of the location (Home, School, etc.)
};

// Struct to represent a road connecting two locations
struct Road {
    int to; // Destination location ID
    int distance; // Distance or cost to travel the road
};

class Graph {
private:
    int V; // Number of locations
    vector<Location> locations; // List of locations
    vector<vector<Road>> adj; // Adjacency list of roads

public:
    // Constructor to initialize graph with given number of locations
    Graph(int vertices) {
        V = vertices;
        adj.resize(V);
        locations.resize(V);
    }

    // Add a location to the map
    void addLocation(int id, const string &name) {
        locations[id].id = id;
        locations[id].name = name;
    }

    // Add a two-way road between two locations
    void addRoad(int u, int v, int distance) {
        adj[u].push_back({v, distance});
        adj[v].push_back({u, distance});
    }

    // Print the map connections for understanding
    void showMap() {
        cout << "\nMap Connections (Adjacency List):\n";
        for (int i = 0; i < V; i++) {
            cout << locations[i].name << " -> ";
            for (auto &road : adj[i])
                cout << locations[road.to].name << "(" << road.distance << ") ";
            cout << "\n";
        }
    }

    // BFS traversal starting from a location
    void BFS(int start) {
        vector<bool> visited(V, false);
        queue<int> q;
        visited[start] = true;
        q.push(start);
        cout << "\nBFS traversal starting from " << locations[start].name << ": ";
        while (!q.empty()) {
            int u = q.front(); q.pop();
            cout << locations[u].name << " ";
            for (auto &road : adj[u])
                if (!visited[road.to]) { visited[road.to] = true; q.push(road.to); }
        }
        cout << "\n";
    }

    // Helper for DFS recursion
    void DFSUtil(int u, vector<bool> &visited) {
        visited[u] = true;
        cout << locations[u].name << " ";
        for (auto &road : adj[u])
            if (!visited[road.to]) DFSUtil(road.to, visited);
    }

    // DFS traversal starting from a location
    void DFS(int start) {
        vector<bool> visited(V, false);
        cout << "\nDFS traversal starting from " << locations[start].name << ": ";
        DFSUtil(start, visited);
        cout << "\n";
    }

    // Dijkstra's algorithm to find shortest path
    void dijkstra(int src, int dest) {
        vector<int> dist(V, INT_MAX);
        vector<int> parent(V, -1);
        vector<bool> visited(V, false);
        dist[src] = 0;

        for (int i = 0; i < V - 1; i++) {
            int u = -1;
            for (int j = 0; j < V; j++)
                if (!visited[j] && (u == -1 || dist[j] < dist[u])) u = j;
            visited[u] = true;

            for (auto &road : adj[u]) {
                int v = road.to, w = road.distance;
                if (!visited[v] && dist[u] + w < dist[v]) { dist[v] = dist[u] + w; parent[v] = u; }
            }
        }

        // Print the shortest distance and path
        cout << "\nShortest distance from " << locations[src].name << " to " << locations[dest].name << " = " << dist[dest] << "\n";
        vector<int> path;
        for (int v = dest; v != -1; v = parent[v]) path.push_back(v);
        reverse(path.begin(), path.end());

        cout << "Shortest path: ";
        for (int node : path) cout << locations[node].name << " ";
        cout << "\n";
    }
};

int main() {
    cout << "Map Visualizer Using Graph Algorithms\n";

    Graph cityMap(6);

    // Adding locations
    cityMap.addLocation(0, "Home");
    cityMap.addLocation(1, "Market");
    cityMap.addLocation(2, "School");
    cityMap.addLocation(3, "Hospital");
    cityMap.addLocation(4, "Office");
    cityMap.addLocation(5, "RailwayStation");

    // Adding roads
    cityMap.addRoad(0, 1, 4);
    cityMap.addRoad(0, 3, 10);
    cityMap.addRoad(1, 2, 5);
    cityMap.addRoad(1, 4, 7);
    cityMap.addRoad(2, 5, 3);
    cityMap.addRoad(3, 4, 2);
    cityMap.addRoad(4, 5, 6);

    // Show map and perform traversals
    cityMap.showMap();
    cityMap.BFS(0);
    cityMap.DFS(0);
    cityMap.dijkstra(0, 5);

    cout << "\nProject completed successfully!\n";
    return 0;
}
