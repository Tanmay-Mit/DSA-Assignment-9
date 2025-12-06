/*
A graph G is defined as a pair (V, E) where V is a set of nodes/vertices and E is a set of edges connecting
pairs of vertices. Graphs may be directed or undirected and may have weighted or unweighted edges.
They can be represented using an adjacency matrix, adjacency list, or edge list.
Write a program to implement the following graph algorithms:
3. Give the structure to implement Minimum Spanning Tree (Kruskal)
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

// ---------- Disjoint Set Union (Union-Find) ----------
class DSU
{
private:
    vector<int> parent;
    vector<int> rank; // or size

public:
    DSU(int n)
    {
        parent.resize(n);
        rank.assign(n, 0);
        for (int i = 0; i < n; i++)
            parent[i] = i;
    }

    int findSet(int v)
    {
        if (parent[v] == v)
            return v;
        return parent[v] = findSet(parent[v]); // path compression
    }

    bool unionSet(int a, int b)
    {
        a = findSet(a);
        b = findSet(b);
        if (a == b)
            return false; // already in same set

        if (rank[a] < rank[b])
            swap(a, b);

        parent[b] = a;
        if (rank[a] == rank[b])
            rank[a]++;

        return true; // merged successfully
    }
};

// ---------- Edge structure ----------
struct Edge
{
    int u, v, w; // from u to v with weight w
};

// sort edges by weight (for Kruskal)
bool compareEdge(const Edge &a, const Edge &b)
{
    return a.w < b.w;
}

// ---------- Kruskal's MST structure ----------
int kruskalMST(int n, vector<Edge> &edges, vector<Edge> &mstEdges)
{
    // n = number of vertices (assume 0 to n-1)
    // edges = list of all edges
    // mstEdges = will store edges of the MST
    sort(edges.begin(), edges.end(), compareEdge);

    DSU dsu(n);
    int totalWeight = 0;

    for (const auto &e : edges)
    {
        // if u and v are in different sets -> include this edge
        if (dsu.unionSet(e.u, e.v))
        {
            mstEdges.push_back(e);
            totalWeight += e.w;
        }
    }
    return totalWeight;
}

// ---------- Example usage ----------
int main()
{
    int n, m;
    cout << "Enter number of vertices and edges: ";
    cin >> n >> m;

    vector<Edge> edges(m);

    cout << "Enter edges as: u v w (0-based vertices)\n";
    for (int i = 0; i < m; i++)
    {
        cin >> edges[i].u >> edges[i].v >> edges[i].w;
    }

    vector<Edge> mstEdges;
    int mstWeight = kruskalMST(n, edges, mstEdges);

    cout << "\nEdges in MST:\n";
    for (const auto &e : mstEdges)
    {
        cout << e.u << " -- " << e.v << " (weight " << e.w << ")\n";
    }

    cout << "Total weight of MST = " << mstWeight << "\n";

    return 0;
}