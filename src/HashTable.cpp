#include "HashTable.hpp"

#include <iostream>

HashTable::HashTable() : capacity_(kInitialCapacity), size_(0) {
    buckets_ = new BucketEntry*[capacity_];
    for (int i = 0; i < capacity_; ++i) {
        buckets_[i] = nullptr;
    }
}

void HashTable::clearBuckets(BucketEntry** buckets, int cap, bool deleteNodes) {
    if (!buckets) {
        return;
    }
    for (int i = 0; i < cap; ++i) {
        BucketEntry* cur = buckets[i];
        while (cur != nullptr) {
            BucketEntry* next = cur->next;
            if (deleteNodes && cur->node != nullptr) {
                delete cur->node;
            }
            delete cur;
            cur = next;
        }
    }
    delete[] buckets;
}

HashTable::~HashTable() {
    clearBuckets(buckets_, capacity_, true);
    buckets_ = nullptr;
    capacity_ = 0;
    size_ = 0;
}

int HashTable::hashForCapacity(int number, int cap) const {
    // Unsigned mix to avoid negative modulo and improve distribution.
    unsigned int x = static_cast<unsigned int>(number);
    x ^= x >> 16;
    x *= 0x7feb352dU;
    x ^= x >> 15;
    x *= 0x846ca68bU;
    x ^= x >> 16;
    return static_cast<int>(x % static_cast<unsigned int>(cap));
}

int HashTable::hash(int number) const {
    return hashForCapacity(number, capacity_);
}

void HashTable::rehash(int newCapacity) {
    BucketEntry** newBuckets = new BucketEntry*[newCapacity];
    for (int i = 0; i < newCapacity; ++i) {
        newBuckets[i] = nullptr;
    }

    for (int i = 0; i < capacity_; ++i) {
        BucketEntry* cur = buckets_[i];
        while (cur != nullptr) {
            BucketEntry* next = cur->next;
            int idx = hashForCapacity(cur->node->number, newCapacity);
            cur->next = newBuckets[idx];
            newBuckets[idx] = cur;
            cur = next;
        }
    }

    delete[] buckets_;
    buckets_ = newBuckets;
    capacity_ = newCapacity;
}

void HashTable::insert(Node* node) {
    if (node == nullptr) {
        return;
    }

    // Rehash when load factor exceeds ~0.75.
    if ((size_ + 1) * 4 > capacity_ * 3) {
        rehash(capacity_ * 2);
    }

    int idx = hash(node->number);
    for (BucketEntry* cur = buckets_[idx]; cur != nullptr; cur = cur->next) {
        if (cur->node->number == node->number) {
            // Replace owned node if duplicate number is inserted.
            if (cur->node != node) {
                delete cur->node;
                cur->node = node;
            }
            return;
        }
    }

    BucketEntry* entry = new BucketEntry{node, buckets_[idx]};
    buckets_[idx] = entry;
    ++size_;
}

Node* HashTable::find(int number) const {
    if (buckets_ == nullptr || capacity_ <= 0) {
        return nullptr;
    }
    int idx = hash(number);
    for (BucketEntry* cur = buckets_[idx]; cur != nullptr; cur = cur->next) {
        if (cur->node->number == number) {
            return cur->node;
        }
    }
    return nullptr;
}