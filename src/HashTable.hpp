#ifndef HASH_TABLE_HPP
#define HASH_TABLE_HPP

#include "Node.hpp"

class HashTable {
public:
    HashTable();
    ~HashTable();

    HashTable(const HashTable&) = delete;
    HashTable& operator=(const HashTable&) = delete;

    void insert(Node* node);
    Node* find(int number) const;

private:
    struct BucketEntry {
        Node* node;
        BucketEntry* next;
    };

    static constexpr int kInitialCapacity = 1024;

    BucketEntry** buckets_ = nullptr;
    int capacity_ = 0;
    int size_ = 0;

    int hash(int number) const;
    int hashForCapacity(int number, int cap) const;
    void rehash(int newCapacity);
    void clearBuckets(BucketEntry** buckets, int cap, bool deleteNodes);
};

#endif