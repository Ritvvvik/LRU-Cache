# C++ LRU Cache

A from-scratch **Least Recently Used (LRU) Cache** implemented in **C++17** using an `unordered_map` and a custom doubly linked list.

The implementation is designed around one requirement: **`get` and `put` should run in O(1) average time**, including updating recency and evicting the least recently used entry.

## What Is an LRU Cache?

An LRU cache stores a limited number of key-value pairs. When the cache reaches its capacity and a new entry must be inserted, the entry that has been unused for the longest time is removed.

The cache maintains two ends of its usage order:

```
HEAD → Most Recently Used → ... → Least Recently Used ← TAIL
```

Every successful `get` and every `put` makes that key the **Most Recently Used (MRU)** entry.

## Core Data Structures

### 1. unordered_map

```cpp
std::unordered_map<int, Node*> cache;
```

The hash map stores:

```
key → pointer to linked-list node
```

This gives average **O(1)** access to the node associated with a key.

### 2. Doubly Linked List

Each node contains:

```cpp
struct Node {
    int key;
    int value;
    Node* prev;
    Node* next;
};
```

The list maintains the recency order.

```
HEAD
  ↓
[MRU] <-> [ ... ] <-> [LRU]
                              ↓
                            TAIL
```

The cache uses dummy `head` and `tail` nodes so insertion and deletion do not need separate edge-case logic.

## Why Both Structures?

Using only a hash map gives fast lookup but does not tell us which key is least recently used.

Using only a linked list allows recency ordering, but finding a key would require traversing the list in O(n).

Combining them gives:

```
unordered_map → find node in O(1) average
doubly linked list → move/remove node in O(1)
```

Together, this allows `get` and `put` to remain O(1) average.

## Operations

### get(key)

1. Search for the key in the hash map.
2. If it does not exist, return `-1`.
3. Get the corresponding node pointer.
4. Remove the node from its current position.
5. Insert it immediately after `head`.
6. Return its value.

Moving the node to the front marks it as the most recently used entry.

### put(key, value)

If the key already exists:

1. Find its node through the hash map.
2. Update the value.
3. Move the node to the front.

If the key does not exist:

1. Allocate a new node.
2. Add it immediately after `head`.
3. Add the key and node pointer to the hash map.
4. If capacity is exceeded, evict the node immediately before `tail`.

### Eviction

The node immediately before `tail` is always the LRU entry.

Eviction therefore requires:

```
tail->prev
    ↓
remove from linked list
    ↓
erase key from unordered_map
    ↓
delete node
```

All of these operations are O(1) average.

## Pointer Operations

The implementation separates linked-list manipulation into small helper functions:

- `addNode()` — inserts a node immediately after `head`
- `removeNode()` — unlinks a node from the list
- `moveToFront()` — removes and re-inserts a node at the MRU position
- `evictLRU()` — removes the node immediately before `tail`

This keeps the main `get` and `put` operations simple.

## Memory Management

The cache allocates nodes dynamically with `new`.

The destructor walks through the complete linked list and deletes every node:

```
head → node → node → ... → tail
```

This prevents the cache from leaking dynamically allocated nodes when the object is destroyed.

## Project Structure

```
LRU-Cache/
├── main.cpp          # Console menu and application entry point
├── LRUCache.h        # Node and LRUCache declarations
├── LRUCache.cpp      # Cache operations and memory management
├── .gitignore
└── README.md
```

## Build and Run

Requires a C++17-compatible compiler.

### Compile

```bash
g++ -std=c++17 main.cpp LRUCache.cpp -o lru-cache
```

### Run

Linux/macOS:

```bash
./lru-cache
```

Windows:

```bash
lru-cache.exe
```

## Example

For a cache with capacity 2:

```
put(1, 10)
put(2, 20)

MRU -> LRU:
2:20 <-> 1:10

get(1)

MRU -> LRU:
1:10 <-> 2:20

put(3, 30)

MRU -> LRU:
3:30 <-> 1:10
```

The insertion of key `3` exceeds capacity, so key `2` is evicted because it was the least recently used entry.

## Complexity

| Operation | Complexity | Reason |
|---|---:|---|
| get | O(1) average | Hash lookup + constant-time list movement |
| put (new key) | O(1) average | Hash insertion + constant-time list insertion |
| put (existing key) | O(1) average | Hash lookup + update + list movement |
| Eviction | O(1) average | LRU node is directly before tail |
| Space | O(capacity) | One node and hash entry per cached item |

## Design Decisions

- **unordered_map:** provides average O(1) key lookup.
- **Doubly linked list:** supports O(1) removal and insertion when the node pointer is known.
- **Dummy head/tail:** simplifies pointer manipulation at both ends of the list.
- **Node stores key and value:** storing the key inside the node allows the hash-map entry to be removed during eviction.
- **Raw pointers:** used intentionally to demonstrate the underlying linked-list and memory-management mechanics rather than hiding them behind a standard container.

## Current Limitations

This implementation is intentionally focused on the core LRU data structure. It currently does not provide:

- Thread-safe concurrent access
- Generic key/value types
- TTL or expiration policies
- Persistent storage
- Cache statistics
- A production networking layer
- Sharded or distributed caching

These can be added as extensions depending on the intended use case.
