/*
    A graph G is defined as a pair (V, E) where V is a set of nodes/vertices
    and E is a set of edges connecting pairs of vertices.

    Write a program to implement:
    4. Dijkstra's Shortest Path Algorithm
*/

#include <iostream>
#include <climits>
using namespace std;

#define V 6 // number of vertices

int findMinDistance(int dist[], bool visited[])
{
    int minValue = INT_MAX;
    int minIndex = -1;

    for (int i = 0; i < V; i++)
    {
        if (!visited[i] && dist[i] < minValue)
        {
            minValue = dist[i];
            minIndex = i;
        }
    }
    return minIndex;
}

void dijkstra(int graph[V][V], int source)
{
    int dist[V];
    bool visited[V];

    // Step 1: Initialize distances and visited array
    for (int i = 0; i < V; i++)
    {
        dist[i] = INT_MAX;
        visited[i] = false;
    }

    dist[source] = 0;

    // Step 2: Find shortest path for all vertices
    for (int count = 0; count < V - 1; count++)
    {
        int u = findMinDistance(dist, visited);

        if (u == -1)
            break;

        visited[u] = true;

        // Step 3: Update distances of adjacent vertices
        for (int v = 0; v < V; v++)
        {
            if (!visited[v] &&
                graph[u][v] != 0 &&
                dist[u] != INT_MAX &&
                dist[u] + graph[u][v] < dist[v])
            {
                dist[v] = dist[u] + graph[u][v];
            }
        }
    }

    // Step 4: Print result
    cout << "Vertex\tDistance from Source\n";
    for (int i = 0; i < V; i++)
    {
        cout << i << "\t" << dist[i] << endl;
    }
}

int main()
{
    // Fixed graph using adjacency matrix
    int graph[V][V] =
        {
            {0, 4, 0, 0, 0, 0},
            {4, 0, 8, 0, 0, 0},
            {0, 8, 0, 7, 0, 4},
            {0, 0, 7, 0, 9, 14},
            {0, 0, 0, 9, 0, 10},
            {0, 0, 4, 14, 10, 0}};

    int source = 0;

    dijkstra(graph, source);

    return 0;
}
