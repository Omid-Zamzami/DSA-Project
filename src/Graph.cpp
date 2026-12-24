#include "Graph.hpp"
#include <iostream>

Edge* Graph::findEdge(Node* from, Node* to) const {
    if (from == nullptr || to == nullptr) return nullptr;
    for (DynamicList<Edge>::Item* item = from->edges.head(); item != nullptr; item = item->next) {
        if (item->value.target == to) return &(item->value);
    }
    return nullptr;
}

bool Graph::addNode(int number) {
    if (nodes_.find(number) != nullptr) return false;
    Node* node = new Node(number);
    nodes_.insert(node);
    if (start_ == nullptr) start_ = node;
    return true;
}

bool Graph::addEdge(int a, int b, int cost) {
    if (a == b || cost < 0) return false;
    Node* nodeA = nodes_.find(a);
    Node* nodeB = nodes_.find(b);
    if (nodeA == nullptr || nodeB == nullptr) return false;
    if (findEdge(nodeA, nodeB) != nullptr) return false;
    
    nodeA->edges.pushBack(Edge{nodeB, cost,false});
    nodeB->edges.pushBack(Edge{nodeA, cost, false});
    invalidateDijkstraCache();
    return true;
}

bool Graph::updateEdge(int /*a*/, int /*b*/, int /*cost*/) {
    // TODO: keep open/closed state; invalidate cache on real change.
    return false;
}

bool Graph::closeEdge(int /*a*/, int /*b*/) {
    // TODO: keep cost; invalidate cache on real change.
    return false;
}

bool Graph::openEdge(int /*a*/, int /*b*/) {
    // TODO: keep cost; invalidate cache on real change.
    return false;
}

bool Graph::hasNode(int number) const {
    return nodes_.find(number) != nullptr;
}

void Graph::printDfsOrder() {
    if (start_ == nullptr) {std::cout << '\n'; return;}
    DynamicList<Node*> visitedNodes;
    bool isFirst = true;
    dfs(start_, visitedNodes, isFirst);
    std::cout << '\n';
    resetVisited(visitedNodes);
}

void Graph::printFairMeetingNodes(const DynamicList<int>& /*participants*/) {
    // TODO: skip cafes unreachable for anyone; print all best cafes
    // in ascending order (ties within kScoreTolerance), else "None".
    // Use cached distances when the version matches.
}

void Graph::setFairMode() {
    // TODO
}

bool Graph::setWeightedMode(double /*alpha*/) {
    // TODO: alpha must be in [0, 1].
    return false;
}

void Graph::invalidateDijkstraCache() {
    ++graphVersion_;
}

void Graph::dfs(Node* node, DynamicList<Node*>& visitedNodes, bool& isFirst) {
    if (node == nullptr || node->visited) return;
    node->visited = true;
    visitedNodes.pushFront(node);
    if (!isFirst) std::cout << ' ';
    std::cout << node->number;
    isFirst = false;

    for (DynamicList<Edge>::Item* item = node->edges.head(); item != nullptr; item = item->next) {
        const Edge& edge = item->value;
        if (!edge.closed && !edge.target->visited) {
            dfs(edge.target, visitedNodes, isFirst);
        }
    }
}

void Graph::resetVisited(DynamicList<Node*>& visitedNodes) {
    for (DynamicList<Node*>::Item* item = visitedNodes.head(); item != nullptr; item = item->next) item->value->visited = false;
    visitedNodes.clear();
}