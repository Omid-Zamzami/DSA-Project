#ifndef DYNAMIC_LIST_HPP
#define DYNAMIC_LIST_HPP

// Project-owned singly linked list. STL containers are not allowed.
template <typename T>
class DynamicList {
public:
    struct Item {
        T value;
        Item* next;
    };

    DynamicList() = default;
    ~DynamicList();

    DynamicList(const DynamicList&) = delete;
    DynamicList& operator=(const DynamicList&) = delete;

    void pushBack(const T& value);
    void pushFront(const T& value);
    void popFront();
    int size() const;
    bool isEmpty() const;
    Item* head() const;
    void clear();

    template <typename Pred>
    bool removeFirstIf(Pred pred);

private:
    Item* head_ = nullptr;
    Item* tail_ = nullptr;
    int size_ = 0;
};

template <typename T>
DynamicList<T>::~DynamicList() {
    clear();
}

template <typename T>
void DynamicList<T>::pushBack(const T& value) {
    Item* newItem = new Item{value, nullptr};
    if(head_ == nullptr) {
        head_ = newItem;
        tail_ = newItem;
    }
    else {
        tail_->next = newItem;
        tail_ = newItem;
    }
    ++size_;
}

template <typename T>
void DynamicList<T>::pushFront(const T& value) {
    Item* newItem = new Item{value, head_};
    head_ = newItem;
    if (tail_ == nullptr) {
        tail_ = newItem;
    }
    ++size_;
}

template <typename T>
void DynamicList<T>::popFront() {
    if (head_ == nullptr) {
        return;
    }
    Item* oldHead = head_;
    head_ = head_->next;
    if(head_ == nullptr) {
        tail_ = nullptr;
    }
    delete oldHead;
    --size_;
}

template <typename T>
int DynamicList<T>::size() const {
    return size_;
}

template <typename T>
bool DynamicList<T>::isEmpty() const {
    return size_ == 0;
}

template <typename T>
typename DynamicList<T>::Item* DynamicList<T>::head() const {
    return head_;
}

template <typename T>
void DynamicList<T>::clear() {
    Item* curr = head_;
    while(curr != nullptr) {
        Item* next = curr->next;
        delete curr;
        curr = next;
    }
    head_ = nullptr;
    tail_ = nullptr;
    size_ = 0;
}

template <typename T>
template <typename Pred>
bool DynamicList<T>::removeFirstIf(Pred pred) {
    Item* prev = nullptr;
    Item* curr = head_;

    while(curr != nullptr){
        if(pred(curr->value)) {
            if(prev == nullptr) {
                head_ = curr->next;
            }
            else {
                prev->next = curr->next;
            }
            if(curr == tail_) {
                tail_ = prev;
            }
            delete curr;
            --size_;
            return true;
        }
        prev = curr;
        curr = curr->next;
    }
    return false;
}

#endif