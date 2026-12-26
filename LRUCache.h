#ifndef LRU_CACHE_H
#define LRU_CACHE_H
#include <unordered_map>

struct Node {
    int key;
    int value;
    Node* prev;
    Node* next;
    Node(int k, int v) : key(k), value(v), prev(nullptr), next(nullptr) {}
};

class LRUCache {
private:
    int capacity;
    std::unordered_map<int, Node*> cache;
    Node* head;
    Node* tail;

    void addNode(Node* node);
    void removeNode(Node* node);
    void moveToFront(Node* node);
    void evictLRU();

public:
    explicit LRUCache(int capacity);
    ~LRUCache();
    int get(int key);
    void put(int key, int value);
    void display() const;
};
#endif