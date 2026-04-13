/*
 * ============================================================
 *              LRU CACHE SYSTEM
 * ============================================================
 *
 * What is LRU Cache?
 * ------------------
 * LRU = Least Recently Used
 * A cache stores a LIMITED number of items.
 * When it's FULL and a new item comes in,
 * it REMOVES the item that was used LEAST RECENTLY.
 *
 * Real World Examples:
 *  - Browser caching recently visited pages
 *  - CPU storing recently used memory blocks
 *  - YouTube buffering recently watched videos
 *
 * Concepts Covered:
 *  - Doubly Linked List (for order tracking)
 *  - Hash Map / unordered_map (for O(1) lookup)
 *  - STL: list, unordered_map
 *  - OOP: clean class design
 *  - Cache Eviction Policy
 *
 * Why TWO data structures?
 * -------------------------
 *  unordered_map alone -> O(1) lookup but NO order tracking
 *  list alone          -> Order tracking but O(n) lookup
 *  BOTH TOGETHER       -> O(1) lookup + O(1) order tracking 
 *
 * Visual of how it works (capacity = 3):
 *
 *  After put(1,10): [1] ← Most Recent
 *  After put(2,20): [2] → [1]
 *  After put(3,30): [3] → [2] → [1] ← Least Recent
 *  After get(1):   [1] → [3] → [2]  (1 moved to front)
 *  After put(4,40): [4] → [1] → [3]  (2 evicted, was LRU)
 *
 * Operations:
 *  get(key)       -> Returns value if exists, else -1. O(1)
 *  put(key, val)  -> Inserts/updates. Evicts LRU if full. O(1)
 *
 * ============================================================
 */

#include <iostream>
#include <unordered_map>
#include <list>
#include <string>
#include <sstream>
#include <vector>

using namespace std;

// ============================================================
// CLASS: LRUCache
// ============================================================
class LRUCache {
private:
    int capacity;   // Maximum number of items the cache can hold

    /*
     * DOUBLY LINKED LIST (std::list)
     * ------------------------------
     * Stores pairs of (key, value)
     * FRONT = Most Recently Used (MRU)
     * BACK  = Least Recently Used (LRU) — evicted when full
     *
     * Why doubly linked list?
     * Moving a node to front = O(1) using iterators
     * Removing last node     = O(1)
     */
    list<pair<int,int>> dll;   // Each node: {key, value}

    /*
     * HASH MAP (std::unordered_map)
     * -----------------------------
     * Maps key -> iterator pointing to that node in the list
     * This gives us O(1) access to any node's position in list
     *
     * Without this map, finding a key in the list = O(n)
     * With this map, finding a key = O(1) 
     */
    unordered_map<int, list<pair<int,int>>::iterator> mp;
    //            ^key   ^iterator to the node in dll

public:
    // Constructor: set cache capacity
    LRUCache(int cap) : capacity(cap) {
        cout << "Cache created with capacity: " << cap << "\n";
    }

    // ----------------------------------------------------------
    // GET operation — O(1)
    // Returns the value if key exists, else returns -1
    // Also moves the accessed item to FRONT (most recently used)
    // ----------------------------------------------------------
    int get(int key) {
        // Step 1: Check if key exists in our map
        if (mp.find(key) == mp.end()) {
            // Key not found in cache (cache miss)
            return -1;
        }

        // Step 2: Key found (cache hit!)
        // Move this item to the FRONT of the list
        // (because it was just used — now most recently used)
        auto it = mp[key];              // Get iterator to the node
        int value = it->second;         // Save the value

        dll.erase(it);                  // Remove from current position
        dll.push_front({key, value});   // Add to front (MRU position)
        mp[key] = dll.begin();          // Update map to point to new position

        return value;
    }

    // ----------------------------------------------------------
    // PUT operation — O(1)
    // Inserts or updates a key-value pair
    // Evicts the LRU item if cache is full
    // ----------------------------------------------------------
    void put(int key, int value) {
        // Case 1: Key already exists — update it
        if (mp.find(key) != mp.end()) {
            auto it = mp[key];
            dll.erase(it);              // Remove old position
            dll.push_front({key, value}); // Add updated to front
            mp[key] = dll.begin();
            cout << "  Updated key=" << key << " value=" << value << "\n";
            return;
        }

        // Case 2: Cache is FULL — evict LRU item
        if ((int)dll.size() == capacity) {
            // LRU item is at the BACK of the list
            auto last = dll.back();     // Get the LRU item
            int evictKey = last.first;

            cout << "  Cache full! Evicting LRU key=" << evictKey << "\n";

            mp.erase(evictKey);         // Remove from map
            dll.pop_back();             // Remove from list
        }

        // Case 3: Insert new key-value at the FRONT (most recently used)
        dll.push_front({key, value});
        mp[key] = dll.begin();          // Map key to its position
        cout << "  Inserted key=" << key << " value=" << value << "\n";
    }

    // ----------------------------------------------------------
    // Display the current state of cache
    // Front = Most Recently Used, Back = Least Recently Used
    // ----------------------------------------------------------
    void display() {
        if (dll.empty()) {
            cout << "Cache is empty.\n";
            return;
        }

        cout << "Cache state (MRU → LRU):\n";
        cout << "  [";
        int i = 0;
        for (auto& p : dll) {
            if (i > 0) cout << " → ";
            cout << "(" << p.first << ":" << p.second << ")";
            i++;
        }
        cout << "]\n";
        cout << "  Size: " << dll.size() << "/" << capacity << "\n";
    }

    // ----------------------------------------------------------
    // Show all keys currently in cache
    // ----------------------------------------------------------
    void showKeys() {
        cout << "Keys in cache: { ";
        for (auto& p : dll) {
            cout << p.first << " ";
        }
        cout << "}\n";
    }

    // ----------------------------------------------------------
    // Check if a key exists without updating order
    // ----------------------------------------------------------
    bool contains(int key) {
        return mp.find(key) != mp.end();
    }

    // ----------------------------------------------------------
    // Get current size
    // ----------------------------------------------------------
    int size() {
        return dll.size();
    }

    // ----------------------------------------------------------
    // Clear the cache
    // ----------------------------------------------------------
    void clear() {
        dll.clear();
        mp.clear();
        cout << "Cache cleared.\n";
    }
};

// ============================================================
// UTILITY: Tokenize a string by spaces
// ============================================================
vector<string> tokenize(const string& line) {
    vector<string> tokens;
    istringstream iss(line);
    string token;
    while (iss >> token) tokens.push_back(token);
    return tokens;
}

// ============================================================
// Help menu
// ============================================================
void showHelp() {
    cout << "\n========== LRU Cache Commands ==========\n";
    cout << "  put <key> <value>  Insert or update a key-value pair\n";
    cout << "  get <key>          Retrieve value by key\n";
    cout << "  display            Show current cache state\n";
    cout << "  keys               Show all keys in cache\n";
    cout << "  contains <key>     Check if key is in cache\n";
    cout << "  size               Show current cache size\n";
    cout << "  clear              Clear the entire cache\n";
    cout << "  demo               Run a full demonstration\n";
    cout << "  help               Show this menu\n";
    cout << "  exit               Quit\n";
    cout << "=========================================\n\n";
}

// ============================================================
// Demo: Runs a step-by-step walkthrough of LRU behavior
// ============================================================
void runDemo(LRUCache& cache) {
    cout << "\n======== DEMO: LRU Cache in Action ========\n";
    cout << "(Cache capacity = 3)\n\n";

    cout << "Step 1: put(1, 10)\n";
    cache.put(1, 10); cache.display();

    cout << "\nStep 2: put(2, 20)\n";
    cache.put(2, 20); cache.display();

    cout << "\nStep 3: put(3, 30)\n";
    cache.put(3, 30); cache.display();

    cout << "\nStep 4: get(1) → accessing key 1, moves it to front\n";
    cout << "  Result: " << cache.get(1) << "\n";
    cache.display();

    cout << "\nStep 5: put(4, 40) → cache full, key 2 is LRU, will be evicted\n";
    cache.put(4, 40); cache.display();

    cout << "\nStep 6: get(2) → was evicted, should return -1\n";
    int result = cache.get(2);
    cout << "  Result: " << result << (result == -1 ? " (not found — evicted!)" : "") << "\n";
    cache.display();

    cout << "\nStep 7: put(5, 50) → key 3 is now LRU, will be evicted\n";
    cache.put(5, 50); cache.display();

    cout << "\n======== DEMO COMPLETE ========\n\n";

    cache.clear();
}

// ============================================================
// MAIN: Interactive shell
// ============================================================
int main() {
    cout << "========================================\n";
    cout << "       LRU Cache System in C++          \n";
    cout << "  Doubly Linked List + Hash Map         \n";
    cout << "  O(1) Get & Put Operations             \n";
    cout << "========================================\n\n";

    // Ask user for cache capacity
    int cap;
    cout << "Enter cache capacity: ";
    while (!(cin >> cap) || cap <= 0) {
        cout << "Please enter a positive number: ";
        cin.clear();
        cin.ignore(1000, '\n');
    }
    cin.ignore(); // consume leftover newline

    LRUCache cache(cap);
    showHelp();

    string line;
    while (true) {
        cout << "lru-cache$ ";
        getline(cin, line);
        if (line.empty()) continue;

        vector<string> tokens = tokenize(line);
        string cmd = tokens[0];

        if (cmd == "exit") {
            cout << "Goodbye!\n";
            break;
        }
        else if (cmd == "help") {
            showHelp();
        }
        else if (cmd == "display") {
            cache.display();
        }
        else if (cmd == "keys") {
            cache.showKeys();
        }
        else if (cmd == "size") {
            cout << "Current size: " << cache.size() << "/" << cap << "\n";
        }
        else if (cmd == "clear") {
            cache.clear();
        }
        else if (cmd == "demo") {
            runDemo(cache);
        }
        else if (cmd == "get") {
            if (tokens.size() < 2) { cout << "Usage: get <key>\n"; continue; }
            int key = stoi(tokens[1]);
            int result = cache.get(key);
            if (result == -1)
                cout << "  Key " << key << " → NOT FOUND (cache miss)\n";
            else
                cout << "  Key " << key << " → Value: " << result << " (cache hit!)\n";
        }
        else if (cmd == "put") {
            if (tokens.size() < 3) { cout << "Usage: put <key> <value>\n"; continue; }
            int key   = stoi(tokens[1]);
            int value = stoi(tokens[2]);
            cache.put(key, value);
        }
        else if (cmd == "contains") {
            if (tokens.size() < 2) { cout << "Usage: contains <key>\n"; continue; }
            int key = stoi(tokens[1]);
            cout << "  Key " << key << (cache.contains(key) ? " EXISTS in cache\n" : " does NOT exist in cache\n");
        }
        else {
            cout << "Unknown command: '" << cmd << "'. Type 'help' for commands.\n";
        }
    }

    return 0;
}
