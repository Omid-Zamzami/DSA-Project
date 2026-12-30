#include "Graph.hpp"
#include <iostream>
#include <cmath>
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
template<typename T>
struct RawArray {
    T*data = nullptr;
    explicit RawArray(int n) : data(new T[n]) {}
    ~RawArray() {
        delete[] data;
    }
    RawArray(const RawArray&) = delete;
    RawArray& operator=(const RawArray&) = delete;
};
struct OriginGroup
{
    int number;
    int count;
};

struct DistCount
{
    long long distance;
    int count;
};

struct CandidateScore
{
    int cafe;
    long double score;
};

struct SortedPathArray {
    DijkstraResult** arrays = nullptr;
    int* lengths = nullptr;
    int* cursors = nullptr;
    int count = 0;
    explicit SortedPathArray(int n) : arrays(new DijkstraResult*[n]()), lengths(new int[n]()), cursors(new int[n]()), count(n) {}

    ~SortedPathArray() {
        for (int i=0; i<count;++i) delete[] arrays[i];
        delete[] arrays;
        delete[] lengths;
        delete[] cursors;
    }
    SortedPathArray(const SortedPathArray&) = delete;
    SortedPathArray& operator=(const SortedPathArray&) = delete;
};

template<typename T, typename Less>
void siftDownRange(T* arr, int n, int idx, Less less) {
    while (true) {
        int left = 2*idx + 1;
        int right = 2*idx + 2;
        int largest = idx;
        if ((left < n) && (less(arr[largest], arr[left]))) largest = left;
        if ((right < n) && (less(arr[largest], arr[right]))) largest = right;
        if (largest != idx) {
            T tmp = arr[idx];
            arr[idx] = arr[largest];
            arr[largest] = tmp;
            idx = largest;
        }
        else break;
    }
}

template<typename T, typename Less>
void heapSort(T* arr, int n, Less less) {
    for (int i=n/2 - 1; i >= 0; --i) {
        siftDownRange(arr, n, i, less);
    }
    for (int end= n-1; end>0; --end) {
        T tmp = arr[0];
        arr[0] = arr[end];
        arr[end] = tmp;
        siftDownRange(arr, end, 0, less);
    }
}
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

bool Graph::updateEdge(int a, int b, int cost) {
    if (a == b || cost < 0) {
        return false;
    }

    Node* nodeA = nodes_.find(a);
    Node* nodeB = nodes_.find(b);
    if (nodeA == nullptr || nodeB == nullptr) {
        return false;
    }

    Edge* edgeAB = findEdge(nodeA, nodeB);
    Edge* edgeBA = findEdge(nodeB, nodeA);
    if (edgeAB == nullptr || edgeBA == nullptr) {
        return false;
    }

    if (edgeAB->cost != cost) {
        edgeAB->cost = cost;
        edgeBA->cost = cost;
        invalidateDijkstraCache();
    }
    return true;
}

bool Graph::closeEdge(int a, int b) {
    if (a == b) {
        return false;
    }

    Node* nodeA = nodes_.find(a);
    Node* nodeB = nodes_.find(b);
    if (nodeA == nullptr || nodeB == nullptr) {
        return false;
    }

    Edge* edgeAB = findEdge(nodeA, nodeB);
    Edge* edgeBA = findEdge(nodeB, nodeA);
    if (edgeAB == nullptr || edgeBA == nullptr) {
        return false;
    }

    if (!edgeAB->closed) {
        edgeAB->closed = true;
        edgeBA->closed = true;
        invalidateDijkstraCache();
    }
    return true;
}

bool Graph::openEdge(int a, int b) {
    if (a == b) {
        return false;
    }

    Node* nodeA = nodes_.find(a);
    Node* nodeB = nodes_.find(b);
    if (nodeA == nullptr || nodeB == nullptr) {
        return false;
    }

    Edge* edgeAB = findEdge(nodeA, nodeB);
    Edge* edgeBA = findEdge(nodeB, nodeA);
    if (edgeAB == nullptr || edgeBA == nullptr) {
        return false;
    }

    if (edgeAB->closed) {
        edgeAB->closed = false;
        edgeBA->closed = false;
        invalidateDijkstraCache();
    }
    return true;
}

bool Graph::removeEdge(int a, int b) {
    if (a == b) {
        return false;
    }

    Node* nodeA = nodes_.find(a);
    Node* nodeB = nodes_.find(b);
    if (nodeA == nullptr || nodeB == nullptr) {
        return false;
    }

    if (findEdge(nodeA, nodeB) == nullptr || findEdge(nodeB, nodeA) == nullptr) {
        return false;
    }

    nodeA->edges.removeFirstIf([nodeB](const Edge& edge) {
        return edge.target == nodeB;
    });
    nodeB->edges.removeFirstIf([nodeA](const Edge& edge) {
        return edge.target == nodeA;
    });

    invalidateDijkstraCache();
    return true;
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

void Graph::printFairMeetingNodes(const DynamicList<int>& participants) {
    int n = participants.size();
    if (n == 0) {std::cout << "None\n"; return;}
    RawArray<int> origins(n);
    int idx = 0;
    for (DynamicList<int>::Item* item = participants.head(); item!=nullptr; item = item->next) {
        origins.data[idx++] = item->value;
    }
    heapSort(origins.data, n, [](int a, int b) {return b > a;});
    RawArray<OriginGroup> groups(n);
    int groupCount = 0;
    for (int i=0; i<n; ++i) {
        if (groupCount > 0 && groups.data[groupCount-1].number == origins.data[i]) ++groups.data[groupCount-1].count;
        else groups.data[groupCount++] = OriginGroup{origins.data[i], 1};
    }

    SortedPathArray allPaths(groupCount);
    for (int r=0; r < groupCount; ++r) {
        const DynamicList<DijkstraResult>* list = getShortestPaths(groups.data[r].number);
        if (list == nullptr || list->isEmpty()) {
            std::cout << "None\n";
            return;
        }
        int len = list->size();
        allPaths.arrays[r] = new DijkstraResult[len];
        allPaths.lengths[r] = len;
        int pos = 0;
        for (DynamicList<DijkstraResult>::Item* item = list->head(); item != nullptr; item = item->next) {
            allPaths.arrays[r][pos++] = item->value;
        }

        heapSort(allPaths.arrays[r], len, [](const DijkstraResult& a, const DijkstraResult& b) {return a.destination < b.destination;});
    }

    int baseLen = allPaths.lengths[0];
    RawArray<CandidateScore> candidates(baseLen);
    RawArray<DistCount> distCounts(groupCount);
    int candidateCount = 0;
    for (int i=0; i<baseLen; ++i) {
        int cafe = allPaths.arrays[0][i].destination;
        distCounts.data[0] = DistCount{allPaths.arrays[0][i].distance, groups.data[0].count};
        bool reachableByAll = true, exhausted = false;
        for (int r=1; r< groupCount; ++r) {
            int& cur = allPaths.cursors[r];
            int len = allPaths.lengths[r];
            while (cur < len && allPaths.arrays[r][cur].destination < cafe) cur++;
            if (cur == len) {reachableByAll = false; exhausted = true; break;}
            if (allPaths.arrays[r][cur].destination != cafe) {reachableByAll = false; break;}
            distCounts.data[r] = DistCount{allPaths.arrays[r][cur].distance, groups.data[r].count};
        }
        if (exhausted) break;
        if (!reachableByAll) continue;

        heapSort(distCounts.data, groupCount, [](const DistCount& a, const DistCount& b) {return a.distance < b.distance;});
        long double prefixSum = 0.0L;
        long double pairDiffSum = 0.0L;
        int seen = 0;
        for (int r = 0; r <groupCount; ++r) {
            long double d = static_cast<long double>(distCounts.data[r].distance);
            long double c = static_cast<long double>(distCounts.data[r].count);
            pairDiffSum += c*((d*static_cast<long double>(seen)) - prefixSum);
            prefixSum += c*d;
            seen += distCounts.data[r].count;
        }

        long double fairScore = 0.0L;
        if (n>=2) {
            long double totalPairs = (static_cast<long double>(n) * static_cast<long double>(n-1)) / 2.0L;
            fairScore = pairDiffSum / totalPairs;
        }
        long double avgDist = prefixSum / static_cast<long double>(n);
        long double alpha = static_cast<long double>(alpha_);
        long double score = (alpha_ == 1.0) ? fairScore : (alpha*fairScore + (1.0L - alpha) * avgDist);
        candidates.data[candidateCount++] = CandidateScore{cafe, score};
    }
    if (candidateCount == 0) {std::cout << "None\n"; return;}
    long double minScore = candidates.data[0].score;
    for (int i =1; i < candidateCount; ++i) {if (candidates.data[i].score < minScore) minScore = candidates.data[i].score;}
    bool isFirst = true;
    long double tol = static_cast<long double>(kScoreTolerance);
    for (int i=0; i<candidateCount; ++i) {
        if (candidates.data[i].score - minScore <= tol) {
            if (!isFirst) std::cout << ' ';
            std::cout << candidates.data[i].cafe;
            isFirst = false;
        }
    }
    std::cout << '\n';
}

void Graph::setFairMode() {
    alpha_ = 1.0;
}

bool Graph::setWeightedMode(double alpha) {
    if (!std::isfinite(alpha) || alpha < 0.0 || alpha > 1.0) return false;
    alpha_ = alpha;
    return true;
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
