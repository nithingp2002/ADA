  #include <iostream> 
#include <vector> 
#include <queue> 
#include <climits> 
 
using namespace std; 
 
class DijkstraSolver { 
private: 
    int vertices; 
    vector<vector<pair<int, int>>> graph; 
 
public: 
    DijkstraSolver(int v) { 
        vertices = v; 
        graph.resize(vertices); 
    } 
 
    void add_edge(int u, int v, int weight) { 
        if (u >= 0 && u < vertices && v >= 0 && v < vertices) { 
            graph[u].push_back({v, weight}); 
            graph[v].push_back({u, weight}); // Undirected graph 
        } else { 
            cout << "Error: Vertices must be between 0 and " 
                 << vertices - 1 << endl; 
        } 
    } 
 
    vector<int> dijkstra(int src) { 
        vector<int> distances(vertices, INT_MAX); 
        distances[src] = 0; 
 
        // Min-heap: (distance, vertex) 
        priority_queue< 
            pair<int, int>, 
            vector<pair<int, int>>, 
            greater<pair<int, int>> 
        > pq; 
 
        pq.push({0, src}); 
 
        cout << "\nFinding shortest paths from vertex " << src << "...\n"; 
 
        while (!pq.empty()) { 
            int current_distance = pq.top().first; 
            int current_vertex = pq.top().second; 
            pq.pop(); 
 
            if (current_distance > distances[current_vertex]) 
                continue; 
 
            for (auto &edge : graph[current_vertex]) { 
                int neighbor = edge.first; 
                int weight = edge.second; 
                int distance = current_distance + weight; 
 
                if (distance < distances[neighbor]) { 
                    distances[neighbor] = distance; 
                    pq.push({distance, neighbor}); 
                } 
            } 
        } 
 
        return distances; 
    } 
}; 
 
int main() { 
    cout << "--- Dijkstra's Algorithm using Binary Heap ---\n"; 
 
    try { 
        int V; 
        cout << "Enter number of vertices: "; 
        cin >> V; 
 
        if (V <= 0) { 
            cout << "Number of vertices must be positive.\n"; 
            return 0; 
        } 
 
        DijkstraSolver solver(V); 
 
        int E; 
        cout << "Enter number of edges: "; 
        cin >> E; 
 
        cout << "Enter edges in format 'u v w' (0-indexed):\n"; 
 
        for (int i = 0; i < E; i++) { 
            int u, v, w; 
            cin >> u >> v >> w; 
            solver.add_edge(u, v, w); 
        } 
 
        int src; 
        cout << "Enter source vertex (0 to " << V - 1 << "): "; 
        cin >> src; 
 
        if (src < 0 || src >= V) { 
            cout << "Invalid source vertex.\n"; 
            return 0; 
        } 
 
        vector<int> result = solver.dijkstra(src); 
 
        cout << "\nShortest distances from source:\n"; 
        cout << "Vertex\tDistance\n"; 
        for (int i = 0; i < V; i++) { 
            if (result[i] == INT_MAX) 
                cout << i << "\tInf\n"; 
            else 
                cout << i << "\t" << result[i] << "\n"; 
        } 
    } 
    catch (...) { 
        cout << "An unexpected error occurred.\n"; 
    } 
 
    return 0; 
}