#include "LRUCache.h"
#include <iostream>
using namespace std;

LRUCache::LRUCache(int capacity) : capacity(capacity) {
    head = new Node(0, 0);
    tail = new Node(0, 0);
    head->next = tail;
    tail->prev = head;
}

LRUCache::~LRUCache() {
    Node* current = head;
    while (current) {
        Node* next = current->next;
        delete current;
        current = next;
    }
}

void LRUCache::addNode(Node* node) {
    node->next = head->next;
    node->prev = head;
    head->next->prev = node;
    head->next = node;
}

void LRUCache::removeNode(Node* node) {
    node->prev->next = node->next;
    node->next->prev = node->prev;
}

void LRUCache::moveToFront(Node* node) {
    removeNode(node);
    addNode(node);
}

void LRUCache::evictLRU() {
    Node* node = tail->prev;
    if (node == head) return;
    removeNode(node);
    cache.erase(node->key);
    delete node;
}

int LRUCache::get(int key) {
    auto it = cache.find(key);
    if (it == cache.end()) return -1;

    Node* node = it->second;
    moveToFront(node);
    return node->value;
}

void LRUCache::put(int key, int value) {
    auto it = cache.find(key);

    if (it != cache.end()) {
        it->second->value = value;
        moveToFront(it->second);
        return;
    }

    Node* node = new Node(key, value);
    cache[key] = node;
    addNode(node);

    if (static_cast<int>(cache.size()) > capacity)
        evictLRU();
}

void LRUCache::display() const {
    cout << "MRU -> LRU: ";
    Node* current = head->next;

    if (current == tail) {
        cout << "empty\n";
        return;
    }

    while (current != tail) {
        cout << current->key << ":" << current->value;
        if (current->next != tail) cout << " <-> ";
        current = current->next;
    }
    cout << "\n";
}