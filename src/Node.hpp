#ifndef NODE_HPP
#define NODE_HPP

#include "DynamicList.hpp"

struct Node;

// A street in a node's adjacency list.
struct Edge {
    Node* target;
    int cost;
    bool closed = false;
};

// Cached shortest-path distance.
struct DijkstraResult {
    int destination;
    long long distance;
};

// A cafe (graph vertex).
struct Node {
    int number;
    bool visited = false;
    bool dijkstraDiscovered = false;
    long long dijkstraDist = 0;
    DynamicList<Edge> edges;

    // TODO (Phase 2): populate and use this cache.
    DynamicList<DijkstraResult> dijkstraResults;
    int dijkstraCacheVersion = -1; // graph version used for the cache

    explicit Node(int number) : number(number) {}
};

// Do not loop over all nodes; traverse the graph instead.
// TODO: reset `visited` without looping over all nodes.

#endif