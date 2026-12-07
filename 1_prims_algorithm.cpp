# Lab-12-Minimum-Spanning-Tree
Implementation of Minimum Spanning Tree (MST) using Prim's Algorithm.
# Lab 12: Minimum Spanning Tree

## Objective
This lab introduces the concept of Minimum Spanning Trees (MST) and its implementation using greedy algorithms.

## Activity Outcomes
* Understand the concept of a Minimum Spanning Tree.
* Implement Prim's Algorithm to find the MST of a weighted graph.

## Concept
A **Minimum Spanning Tree (MST)** is a subset of the edges of a connected, edge-weighted undirected graph that connects all the vertices together, without any cycles, and with the minimum possible total edge weight.

**Prim's Algorithm** is a greedy algorithm that finds the MST for a weighted undirected graph. It starts from a single vertex and grows the spanning tree by adding the cheapest edge from the tree to a new vertex, repeating until all vertices are included.

## Files Included
1. `1_prims_algorithm.cpp`: Implements Prim's Algorithm using an Adjacency Matrix representation and a Min-Key approach.
  Lab Task 1
Implement the MST part of your project.
#include <iostream>
#include <vector>
#include <climits>
#include <map>
using namespace std;

// Number of vertices in the project graph
#define V 8 

// Function to find the vertex with the minimum key value,
// from the set of vertices not yet included in MST
int minKey(int key[], bool mstSet[], char nodes[]) {
    int min = INT_MAX, min_index = -1;

    for (int v = 0; v < V; v++) {
        if (mstSet[v] == false && key[v] < min) {
            min = key[v];
            min_index = v;
        }
    }
    return min_index;
}

// Function to print the constructed MST
void printMST(int parent[], int graph[V][V], char nodes[]) {
    cout << "Edge \tWeight (Distance)\n";
    int totalDistance = 0;
    
    for (int i = 1; i < V; i++) {
        cout << nodes[parent[i]] << " - " << nodes[i] << " \t" << graph[i][parent[i]] << " km\n";
        totalDistance += graph[i][parent[i]];
    }
    cout << "---------------------------------\n";
    cout << "Total Distance of MST: " << totalDistance << " km\n";
}

// Function to construct and print MST for the project graph
void primMST(int graph[V][V], char nodes[]) {
    int parent[V];  // Array to store constructed MST
    int key[V];     // Key values used to pick minimum weight edge
    bool mstSet[V]; // To represent set of vertices included in MST

    // Initialize all keys as INFINITE
    for (int i = 0; i < V; i++) {
        key[i] = INT_MAX;
        mstSet[i] = false;
    }

    // Always include first vertex (A) in MST
    key[0] = 0;     
    parent[0] = -1; // First node is always root of MST

    // The MST will have V vertices
    for (int count = 0; count < V - 1; count++) {
        // Pick the minimum key vertex
        int u = minKey(key, mstSet, nodes);

        // Add the picked vertex to the MST Set
        mstSet[u] = true;

        // Update key value and parent index of the adjacent vertices
        for (int v = 0; v < V; v++) {
            // graph[u][v] is non-zero for adjacent vertices
            // Update the key only if graph[u][v] is smaller than key[v]
            if (graph[u][v] && mstSet[v] == false && graph[u][v] < key[v]) {
                parent[v] = u;
                key[v] = graph[u][v];
            }
        }
    }

    // Print the constructed MST
    printMST(parent, graph, nodes);
}

int main() {
    char nodes[] = {'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H'};
    
    // Index Mapping: A=0, B=1, C=2, D=3, E=4, F=5, G=6, H=7
    // Graph data (Adjacency Matrix) based on the project picture
    // 0 means no direct edge
    int graph[V][V] = {
        // A    B    C    D    E    F    G    H
        {  0,   1,   2,   3,   0,   0,   0,   0}, // A
        {  1,   0,   0,   5,   0,   0,   0,  12}, // B
        {  2,   0,   0,   2,   4,   0,   0,   0}, // C
        {  3,   5,   2,   0,   1,   1,   0,   0}, // D
        {  0,   0,   4,   1,   0,   0,   6,   0}, // E
        {  0,   0,   0,   1,   0,   0,   0,   0}, // F
        {  0,   0,   0,   0,   6,   0,   0,   2}, // G
        {  0,  12,   0,   0,   0,   0,   2,   0}  // H
    };

    cout << "--- Lab Task 1: Travel Planner MST (Prim's Algorithm) ---\n\n";
    primMST(graph, nodes);

    return 0;
}
Procedure for Lab Task 1: Implementing the MST Part of the Project

Graph Representation: The Travel Planner graph (A to H) is represented using an Adjacency Matrix graph[V][V], where V = 8. The value at graph[i][j] represents the distance between node i and node j. If there is no direct route, the value is 0.

Initialization: Three arrays are initialized:

key[]: Set to infinity (INT_MAX) for all nodes, except the starting node 'A' which is set to 0.

parent[]: Set to -1 to store the MST structure.

mstSet[]: Set to false for all nodes to track which nodes are already included in the MST.

Select Minimum Key Node: The minKey() function iterates through all unvisited nodes and finds the node with the smallest distance (key value).

Include Node in MST: The selected node is marked as true in mstSet.

Update Adjacent Nodes: For all adjacent nodes not yet in the MST, if the edge weight is smaller than the current key value, the key is updated and the current node is saved as the parent.

Repeat: Steps 3 to 5 are repeated V-1 (7) times until all cities are connected.

Output: The printMST() function displays the selected edges, their distances, and the total minimum distance required to connect all cities.
