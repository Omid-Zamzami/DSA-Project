#ifndef NODE_HPP
#define NODE_HPP

#include "DynamicList.hpp"

struct Node;

struct Edge {
    Node* target;
    int cost;
    bool closed = false;
};

struct DijkstraResult {
    int destination;
    long long distance;
};

struct Node {
    int number;
    bool visited = false;
    bool dijkstraDiscovered = false;
    long long dijkstraDist = 0;
    DynamicList<Edge> edges;

    DynamicList<DijkstraResult> dijkstraResults;
    int dijkstraCacheVersion = -1;

    explicit Node(int number) : number(number) {}
};

#endif