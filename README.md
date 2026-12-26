# C++ LRU Cache

A classic Least Recently Used cache implemented in C++17.

## Core design
The cache combines:
1. unordered_map<int, Node*> for average O(1) lookup.
2. A doubly linked list for usage order.

The list is:

HEAD <-> Most Recently Used ... Least Recently Used <-> TAIL

## Operations
- get(key): find the node in the hash map, move it to the front and return its value.
- put(key,value): update an existing node or create a new node at the front.
- If capacity is exceeded, remove the node immediately before the tail.

## Why a doubly linked list?
A hash map alone cannot maintain usage order. A singly linked list would require searching for a node's previous node. A doubly linked list can remove a known node in O(1).

## Complexity
- get: O(1) average
- put: O(1) average
- Space: O(capacity)

## Build
g++ -std=c++17 main.cpp LRUCache.cpp -o lru-cache

## Interview explanation
I implemented an LRU Cache using an unordered_map and a doubly linked list. The hash map maps each key directly to its linked-list node, giving average O(1) lookup. The list maintains usage order, with the most recently used item at the front and least recently used at the back. On get or update, the node moves to the front. When capacity is exceeded, the node at the back is removed.

## Common questions
1. Why unordered_map? Average O(1) lookup.
2. Why doubly linked list? O(1) removal and ordering.
3. Why not only a hash map? It does not maintain LRU order.
4. Why not singly linked list? Removal needs the previous node.
5. How is get O(1)? Hash lookup plus O(1) list movement.
6. How is put O(1)? Hash lookup plus O(1) insertion/update and eviction.
7. Where is the LRU node? Immediately before tail.
8. Where is the MRU node? Immediately after head.
9. Space complexity? O(capacity).
10. How would you improve it? Thread safety, generic types, metrics, expiration and production-grade ownership.
