#include "Graph.hpp"
#include <iostream>
namespace {
struct HeapEntry{
    Node* node;
    long long distance;
};

class MinHeap{
public:
    MinHeap() = default;
    ~MinHeap(){
        delete[] data_;
    }

    MinHeap(const MinHeap&) = delete;
    MinHeap& operator=(const MinHeap&) = delete;

    bool isEmpty() const {
        return size_ == 0;
    }

    void push(Node* node, long long distance) {
        if(size_ == capacity_) {
            grow();
        }
        data_[size_] = HeapEntry{node, distance};
        siftUp(size_);
        ++size_;
    }

    HeapEntry pop() {
        HeapEntry top = data_[0];
        --size_;
        if(size_ > 0) {
            data_[0] = data_[size_];
            siftDown(0);
        }
        return top;
    }

private:
    HeapEntry* data_ = nullptr;
    int capacity_ = 0;
    int size_ = 0;

    void grow() {
        int newCapacity = (capacity_ == 0) ? 16 : capacity_ * 2;
        HeapEntry* newData = new HeapEntry[newCapacity];
        for(int i = 0; i < size_; ++i){
            newData[i] = data_[i];
        }
        delete[] data_;
        data_ = newData;
        capacity_ = newCapacity;
    }

    void siftUp(int idx) {
        while(idx > 0) {
            int parent = (idx - 1) / 2;
            if(data_[idx].distance < data_[parent].distance) {
                HeapEntry tmp = data_[idx];
                data_[idx] = data_[parent];
                data_[parent] = tmp;
                idx = parent;
            }
            else{
                break;
            }
        }
    }

    void siftDown(int idx) {
        while (true) {
            int left = 2 * idx + 1;
            int right = 2 * idx + 2;
            int smallest = idx;

            if(left < size_ && data_[left].distance < data_[smallest].distance) {
                smallest = left;
            }
            if(right < size_ && data_[right].distance < data_[smallest].distance) {
                smallest = right;
            }

            if(smallest != idx) {
                HeapEntry tmp = data_[idx];
                data_[idx] = data_[smallest];
                data_[smallest] = tmp;
                idx = smallest;
            }
            else break;
        }
    }
};

}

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

const DynamicList<DijkstraResult>* Graph::getShortestPaths(int sourceNumber) {
    Node* source = nodes_.find(sourceNumber);
    if(source == nullptr) {
        return nullptr;
    }
    if(source->dijkstraCacheVersion != graphVersion_) {
        computeDijkstra(source);
    }
    return &source->dijkstraResults;
}

void Graph::computeDijkstra(Node* source) {
    if(source == nullptr){
        return;
    }
    source->dijkstraResults.clear();
    DynamicList<Node*> discoveredNodes;
    MinHeap heap;
    source->dijkstraDiscovered = true;
    source->dijkstraDist = 0;
    discoveredNodes.pushFront(source);
    heap.push(source, 0);
    while(!heap.isEmpty()) {
        HeapEntry current = heap.pop();
        Node* u = current.node;
        long long dist = current.distance;

        if(u->visited) continue;

        u->visited = true;
        source->dijkstraResults.pushBack(DijkstraResult{u->number, dist});

        for (DynamicList<Edge>::Item* item = u->edges.head(); item != nullptr; item = item->next) {
            const Edge& edge = item->value;
            if (edge.closed || edge.target->visited) continue;
            long long newDist = dist + static_cast<long long>(edge.cost);
            Node* v = edge.target;
            if (!v->dijkstraDiscovered || newDist < v->dijkstraDist) {
                if(!v->dijkstraDiscovered) {
                    v->dijkstraDiscovered = true;
                    discoveredNodes.pushFront(v);
                }
                v->dijkstraDist = newDist;
                heap.push(v, newDist);
            }
        }
    }

    for(DynamicList<Node*>::Item* item = discoveredNodes.head(); item != nullptr; item = item->next) {
        Node* node = item->value;
        node->visited = false;
        node->dijkstraDiscovered = false;
        node->dijkstraDist = 0;
    }
    discoveredNodes.clear();
    source->dijkstraCacheVersion = graphVersion_;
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