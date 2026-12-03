#include<iostream>
using namespace std;

/*



*/
vector<int> dijkstra(int start, int V, 
        vector<vector<pair<int,int>>>& adj){
    vector<int> dist(V,INT_MAX);
    dist[start] = 0;
    priority_queue<pair<int,int>,vector<pair<int,int>>,
                        greater<pair<int,int>>> pq;
    pq.push({0,start});
    while(!pq.empty()){
        int curr = pq.top().second;
        int currDist = pq.top().first;
        pq.pop();
        if(currDist > dist[curr]) continue;
        for(auto& edge : adj[curr]){
            int next = edge.first;
            int weight = edge.second;
            if(dist[curr] + weight < dist[next]){
                dist[next] = dist[curr] + weight;
                pq.push({dist[next],next});
            }
        }
    }
    return dist;
}
/*
Bellman ford - finds the shortest paths from a single source 
vertex to all other vertices in weighted directed graph
also detects negative weight cycles in the graph
1. Initialize distances from the source to all vertices as
 infinite and distance to the source itself as 0.
2. Relax all edges |V| - 1 times. A simple shortest path
        from source to any other vertex can have at most |V| - 1 edges
3. Check for negative-weight cycles by checking if we can still relax any edge.
         If we can, then there is a negative-weight cycle in the graph.
Time complexity: O(V*E)
 [[0, 1, 5], [1, 2, 1], [1, 3, 2], [2, 4, 1], [4, 3, -1]], 
*/
void bellmanFord(int start, int V, vector<vector<int>>& edges){
    vector<int> dist(V,INT_MAX);
    dist[start] = 0;
    for(int i=0;i<V-1;i++){
        for(auto& edge : edges){
            int u = edge[0];
            int v = edge[1];
            int weight = edge[2];
            if(dist[u] != INT_MAX && dist[u] + weight < dist[v]){
                dist[v] = dist[u] + weight;
            }
        }
    }
    // check for negative weight cycles
    for(auto& edge : edges){
        int u = edge[0];
        int v = edge[1];
        int weight = edge[2];
        if(dist[u] != INT_MAX && dist[u] + weight < dist[v]){
            cout << "Graph contains negative weight cycle" << endl;
            return;
        }
    }
    for(int i=0;i<V;i++){
        cout << "Distance from " << start << " to " << i << 
        " is " << dist[i] << endl;
    }
}