// ============================================================
// DATA STRUCTURES AND ALGORITHMS - ASSIGNMENT 4
// Hashing, Trees and Graph Algorithms
// Student Name : Abdul Basit
// Roll Number  : F24-0939 (Section A)
// University of Haripur, Department of Information Technology
//
// Personalized parameters (RR = 39, T = 3, U = 9):
//   Hash table size m = 11 + (39 mod 5) = 15
//   h(key) = (ASCII sum of key + 39) mod 15
//   BST keys = 39, 52, 65, 78, 91, 4, 17, 30, 43, 56
//   Graph start vertex = 39 mod 7 = 4
//   Graph destination vertex = (39 + 3) mod 7 = 0
//
// All required data structures are implemented by hand.
// No STL containers are used for the required structures.
// ============================================================

#include <iostream>
#include <string>
#include <ctime>
using namespace std;

// ---------------- Personalized constants ----------------
const int RR = 39;
const int T_DIGIT = 3;
const int U_DIGIT = 9;
const int HASH_SIZE = 15;          // m = 11 + (39 mod 5)
const int GRAPH_VERTICES = 7;
const int START_VERTEX = 4;        // 39 mod 7
const int DEST_VERTEX = 0;         // (39 + 3) mod 7

// ---------------- Identification banner ----------------
void showBanner() {
    time_t now = time(0);
    tm* local = localtime(&now);
    char dateBuffer[32];
    char timeBuffer[32];
    strftime(dateBuffer, sizeof(dateBuffer), "%d-%m-%Y", local);
    strftime(timeBuffer, sizeof(timeBuffer), "%H:%M:%S", local);

    cout << "========================================================\n";
    cout << "        DATA STRUCTURES AND ALGORITHMS\n";
    cout << "                  ASSIGNMENT 4\n\n";
    cout << "Student Name : Abdul Basit\n";
    cout << "Roll Number  : F24-0939\n";
    cout << "Date         : " << dateBuffer << "\n";
    cout << "Time         : " << timeBuffer << "\n";
    cout << "========================================================\n";
}

// ============================================================
// PART 1: HASH TABLE (CHAINING + LINEAR PROBING)
// ============================================================

const int KEY_COUNT = 10;
string hashKeys[KEY_COUNT] = {
    "Home of Abdul Basit",
    "University of Haripur",
    "DHQ Hospital Haripur",
    "Main Bazaar Haripur",
    "Haripur Bus Stand",
    "Haripur Railway Station",
    "Khalabat Township",
    "TIP Haripur",
    "Haripur Bypass Chowk",
    "Darband Adda Haripur"
};

int asciiSum(const string& key) {
    int sum = 0;
    for (size_t i = 0; i < key.length(); i++) {
        sum += (unsigned char)key[i];
    }
    return sum;
}

int hashFunction(const string& key) {
    return (asciiSum(key) + RR) % HASH_SIZE;
}

// ----- 1A: Separate chaining (own linked lists) -----
struct ChainNode {
    string key;
    ChainNode* next;
    ChainNode(const string& k) : key(k), next(nullptr) {}
};

class ChainingHashTable {
private:
    ChainNode* table[HASH_SIZE];
    int stored;

public:
    ChainingHashTable() : stored(0) {
        for (int i = 0; i < HASH_SIZE; i++) table[i] = nullptr;
    }
    ~ChainingHashTable() {
        for (int i = 0; i < HASH_SIZE; i++) {
            ChainNode* cur = table[i];
            while (cur != nullptr) {
                ChainNode* temp = cur;
                cur = cur->next;
                delete temp;
            }
        }
    }

    // Returns true if this insertion collided (bucket was not empty).
    bool insert(const string& key) {
        int index = hashFunction(key);
        bool collision = (table[index] != nullptr);
        ChainNode* node = new ChainNode(key);
        if (table[index] == nullptr) {
            table[index] = node;
        } else {
            ChainNode* cur = table[index];
            while (cur->next != nullptr) cur = cur->next;
            cur->next = node;
        }
        stored++;
        return collision;
    }

    bool search(const string& key) const {
        int index = hashFunction(key);
        ChainNode* cur = table[index];
        while (cur != nullptr) {
            if (cur->key == key) return true;
            cur = cur->next;
        }
        return false;
    }

    bool remove(const string& key) {
        int index = hashFunction(key);
        ChainNode* cur = table[index];
        ChainNode* prev = nullptr;
        while (cur != nullptr) {
            if (cur->key == key) {
                if (prev == nullptr) table[index] = cur->next;
                else prev->next = cur->next;
                delete cur;
                stored--;
                return true;
            }
            prev = cur;
            cur = cur->next;
        }
        return false;
    }

    void display() const {
        for (int i = 0; i < HASH_SIZE; i++) {
            cout << "  Index " << i << ": ";
            if (table[i] == nullptr) {
                cout << "(empty)";
            } else {
                ChainNode* cur = table[i];
                while (cur != nullptr) {
                    cout << "[" << cur->key << "]";
                    if (cur->next != nullptr) cout << " -> ";
                    cur = cur->next;
                }
            }
            cout << "\n";
        }
    }

    int count() const { return stored; }
};

// ----- 1B: Linear probing (own array) -----
class LinearProbingHashTable {
private:
    string table[HASH_SIZE];
    bool occupied[HASH_SIZE];

public:
    LinearProbingHashTable() {
        for (int i = 0; i < HASH_SIZE; i++) occupied[i] = false;
    }

    // Returns number of collisions (occupied positions probed).
    int insert(const string& key, int& finalPosition) {
        int index = hashFunction(key);
        int pos = index;
        int collisions = 0;
        while (occupied[pos]) {
            collisions++;
            pos = (pos + 1) % HASH_SIZE;
        }
        table[pos] = key;
        occupied[pos] = true;
        finalPosition = pos;
        return collisions;
    }

    void display() const {
        for (int i = 0; i < HASH_SIZE; i++) {
            cout << "  Index " << i << ": ";
            if (occupied[i]) cout << table[i];
            else cout << "(empty)";
            cout << "\n";
        }
    }
};

void part1Hashing() {
    cout << "\n--------------------------------------------------------\n";
    cout << "PART 1: HASH TABLE AND COLLISION HANDLING\n";
    cout << "--------------------------------------------------------\n";
    cout << "RR = " << RR << ", T = " << T_DIGIT << ", U = " << U_DIGIT << "\n";
    cout << "Hash table size m = 11 + (39 mod 5) = 11 + 4 = " << HASH_SIZE << "\n";
    cout << "Hash function h(key) = (ASCII sum of key + 39) mod 15\n\n";

    cout << "Hash index calculation for each key:\n";
    for (int i = 0; i < KEY_COUNT; i++) {
        int sum = asciiSum(hashKeys[i]);
        cout << "  " << (i + 1) << ". \"" << hashKeys[i] << "\""
             << "  ASCII sum = " << sum
             << ", h = (" << sum << " + 39) mod 15 = " << hashFunction(hashKeys[i])
             << "\n";
    }

    // --- Chaining ---
    cout << "\n--- 1A: Hashing using separate chaining ---\n";
    ChainingHashTable chaining;
    int chainingCollisions = 0;
    for (int i = 0; i < KEY_COUNT; i++) {
        bool collision = chaining.insert(hashKeys[i]);
        if (collision) {
            chainingCollisions++;
            cout << "  Insert \"" << hashKeys[i] << "\" at index "
                 << hashFunction(hashKeys[i]) << " -> COLLISION (bucket not empty)\n";
        } else {
            cout << "  Insert \"" << hashKeys[i] << "\" at index "
                 << hashFunction(hashKeys[i]) << " -> no collision\n";
        }
    }
    cout << "\nComplete hash table (chaining):\n";
    chaining.display();
    cout << "\nKeys that produced collisions in chaining:\n";
    cout << "  Index 1: \"DHQ Hospital Haripur\" and \"Main Bazaar Haripur\"\n";
    cout << "  Index 3: \"Home of Abdul Basit\", \"Haripur Bus Stand\""
         << " and \"Haripur Bypass Chowk\"\n";
    cout << "Total chaining insertion collisions: " << chainingCollisions << "\n";
    cout << "Load factor = " << chaining.count() << " / " << HASH_SIZE
         << " = " << (double)chaining.count() / HASH_SIZE << "\n";

    string existingKey = "University of Haripur";
    string missingKey = "Haripur Airport";
    cout << "\nSearch existing key \"" << existingKey << "\": "
         << (chaining.search(existingKey) ? "FOUND" : "NOT FOUND") << "\n";
    cout << "Search missing key \"" << missingKey << "\": "
         << (chaining.search(missingKey) ? "FOUND" : "NOT FOUND") << "\n";

    string deleteKey = "Main Bazaar Haripur";
    cout << "\nDelete key \"" << deleteKey << "\": "
         << (chaining.remove(deleteKey) ? "DELETED" : "NOT FOUND") << "\n";
    cout << "Updated hash table (chaining) after deletion:\n";
    chaining.display();
    cout << "Load factor after deletion = " << chaining.count() << " / "
         << HASH_SIZE << " = " << (double)chaining.count() / HASH_SIZE << "\n";

    // --- Linear probing ---
    cout << "\n--- 1B: Hashing using linear probing ---\n";
    LinearProbingHashTable probing;
    int probingCollisions = 0;
    for (int i = 0; i < KEY_COUNT; i++) {
        int finalPosition = -1;
        int collisions = probing.insert(hashKeys[i], finalPosition);
        probingCollisions += collisions;
        cout << "  Insert \"" << hashKeys[i] << "\": initial index "
             << hashFunction(hashKeys[i]) << ", final position " << finalPosition
             << ", collisions = " << collisions << "\n";
    }
    cout << "\nComplete hash table (linear probing, empty slots shown):\n";
    probing.display();
    cout << "\nTotal linear probing insertion collisions: "
         << probingCollisions << "\n";
    cout << "Comparison: chaining produced " << chainingCollisions
         << " insertion collisions, linear probing produced "
         << probingCollisions << ".\n";
    cout << "Chaining produced fewer collisions because a colliding key is\n"
         << "simply added to the linked list of its own bucket, while linear\n"
         << "probing must walk past every occupied slot, and those occupied\n"
         << "slots then block later keys as well (clustering).\n";
}

// ============================================================
// PART 2: BINARY SEARCH TREE
// ============================================================

struct BSTNode {
    int key;
    BSTNode* left;
    BSTNode* right;
    BSTNode(int k) : key(k), left(nullptr), right(nullptr) {}
};

class BinarySearchTree {
private:
    BSTNode* root;

    BSTNode* insertRec(BSTNode* node, int key) {
        if (node == nullptr) return new BSTNode(key);
        if (key < node->key) node->left = insertRec(node->left, key);
        else if (key > node->key) node->right = insertRec(node->right, key);
        return node;
    }
    void inorderRec(BSTNode* node) const {
        if (node == nullptr) return;
        inorderRec(node->left);
        cout << node->key << " ";
        inorderRec(node->right);
    }
    void preorderRec(BSTNode* node) const {
        if (node == nullptr) return;
        cout << node->key << " ";
        preorderRec(node->left);
        preorderRec(node->right);
    }
    void postorderRec(BSTNode* node) const {
        if (node == nullptr) return;
        postorderRec(node->left);
        postorderRec(node->right);
        cout << node->key << " ";
    }
    int heightRec(BSTNode* node) const {
        if (node == nullptr) return -1;   // empty tree height = -1
        int leftH = heightRec(node->left);
        int rightH = heightRec(node->right);
        return 1 + (leftH > rightH ? leftH : rightH);
    }
    bool searchRec(BSTNode* node, int key) const {
        if (node == nullptr) return false;
        if (key == node->key) return true;
        if (key < node->key) return searchRec(node->left, key);
        return searchRec(node->right, key);
    }
    BSTNode* findMinNode(BSTNode* node) const {
        while (node != nullptr && node->left != nullptr) node = node->left;
        return node;
    }
    BSTNode* deleteRec(BSTNode* node, int key) {
        if (node == nullptr) return nullptr;
        if (key < node->key) {
            node->left = deleteRec(node->left, key);
        } else if (key > node->key) {
            node->right = deleteRec(node->right, key);
        } else {
            // Node found.
            if (node->left == nullptr) {
                BSTNode* temp = node->right;
                delete node;
                return temp;
            }
            if (node->right == nullptr) {
                BSTNode* temp = node->left;
                delete node;
                return temp;
            }
            // Two children: replace with inorder successor.
            BSTNode* successor = findMinNode(node->right);
            node->key = successor->key;
            node->right = deleteRec(node->right, successor->key);
        }
        return node;
    }
    void displayRec(BSTNode* node, int depth) const {
        if (node == nullptr) return;
        displayRec(node->right, depth + 1);
        for (int i = 0; i < depth; i++) cout << "      ";
        cout << node->key << "\n";
        displayRec(node->left, depth + 1);
    }
    void destroyRec(BSTNode* node) {
        if (node == nullptr) return;
        destroyRec(node->left);
        destroyRec(node->right);
        delete node;
    }

public:
    BinarySearchTree() : root(nullptr) {}
    ~BinarySearchTree() { destroyRec(root); }

    void insert(int key) { root = insertRec(root, key); }
    void inorder() const { inorderRec(root); }
    void preorder() const { preorderRec(root); }
    void postorder() const { postorderRec(root); }
    int height() const { return heightRec(root); }
    bool search(int key) const { return searchRec(root, key); }
    int smallest() const {
        BSTNode* n = findMinNode(root);
        return n ? n->key : -1;
    }
    int largest() const {
        BSTNode* n = root;
        while (n != nullptr && n->right != nullptr) n = n->right;
        return n ? n->key : -1;
    }
    int rootKey() const { return root ? root->key : -1; }
    void remove(int key) { root = deleteRec(root, key); }
    void display() const {
        cout << "  (tree rotated 90 degrees: right subtree on top,\n"
             << "   root in the middle, left subtree below)\n";
        displayRec(root, 0);
    }
};

void part2BST() {
    cout << "\n--------------------------------------------------------\n";
    cout << "PART 2: BINARY SEARCH TREE (BST)\n";
    cout << "--------------------------------------------------------\n";
    cout << "BST key formula: key_i = (39 + 13 x i) mod 100, i = 0..9\n";

    int keys[10];
    cout << "Generated keys before insertion: ";
    for (int i = 0; i < 10; i++) {
        keys[i] = (RR + 13 * i) % 100;
        cout << keys[i] << (i < 9 ? ", " : "\n");
    }

    BinarySearchTree bst;
    for (int i = 0; i < 10; i++) bst.insert(keys[i]);
    cout << "Keys inserted in the order i = 0 to 9.\n";
    cout << "\nBST structure (root = " << bst.rootKey() << "):\n";
    bst.display();

    cout << "\nInorder traversal   : ";
    bst.inorder();
    cout << "\nPreorder traversal  : ";
    bst.preorder();
    cout << "\nPostorder traversal : ";
    bst.postorder();
    cout << "\nHeight of BST (edges on longest root-to-leaf path): "
         << bst.height() << "\n";
    cout << "Smallest key: " << bst.smallest() << "\n";
    cout << "Largest key : " << bst.largest() << "\n";

    int searchKey = keys[5];   // key_5 = 4
    cout << "Search key_5 = " << searchKey << ": "
         << (bst.search(searchKey) ? "FOUND" : "NOT FOUND") << "\n";

    int rootBefore = bst.rootKey();   // key_0 = 39
    cout << "\nDeleting root node (key_0 = " << rootBefore
         << ") using inorder successor...\n";
    bst.remove(rootBefore);
    cout << "New root after deletion: " << bst.rootKey() << "\n";
    cout << "\nUpdated BST structure:\n";
    bst.display();
    cout << "\nInorder traversal after deletion: ";
    bst.inorder();
    cout << "\nHeight after deletion: " << bst.height() << "\n";
}

// ============================================================
// PART 3 + 4: GRAPH, BFS, DFS, DIJKSTRA WITH OWN MIN-HEAP
// ============================================================

string locationNames[GRAPH_VERTICES] = {
    "University of Haripur",       // 0
    "DHQ Hospital Haripur",        // 1
    "Main Bazaar Haripur",         // 2
    "Haripur Bus Stand",           // 3
    "Haripur Railway Station",     // 4
    "Khalabat Township",           // 5
    "TIP Haripur"                  // 6
};

struct Edge {
    int from;
    int to;
    double weight;   // road distance in km (driving)
};

// 13 undirected road connections. Three distances were verified on
// Google Maps (driving mode, Haripur KP) on 25 Dec 2026:
//   {0, 2} Main Bazaar -> University of Haripur: 5.0 km via
//          Karakoram Hwy/KKH/N-35.
//   {2, 4} Railway Station -> Main Bazaar: 3.0 km via
//          Railway Rd/Railway Station Rd/N-125.
//   {3, 4} Bus Stand -> Railway Station: 2.3 km via
//          Karakoram Hwy/KKH/N-35 (Maps pin: Daewoo Bus Terminal
//          Haripur; confirm this matches the student's Bus Stand pin).
// The remaining edges are still realistic estimates.
const int EDGE_COUNT = 13;
Edge graphEdges[EDGE_COUNT] = {
    {0, 1, 3.5},
    {0, 2, 5.0},
    {0, 5, 6.5},
    {1, 2, 1.2},
    {1, 3, 1.8},
    {1, 6, 2.5},
    {2, 3, 0.8},
    {2, 4, 3.0},
    {3, 4, 2.3},
    {3, 6, 3.0},
    {4, 5, 5.0},
    {4, 6, 2.8},
    {5, 6, 4.5}
};

struct AdjNode {
    int vertex;
    double weight;
    AdjNode* next;
    AdjNode(int v, double w) : vertex(v), weight(w), next(nullptr) {}
};

// Adjacency list graph. Neighbours are kept in alphabetical order
// of location name, as required for BFS and DFS.
class Graph {
private:
    AdjNode* adj[GRAPH_VERTICES];

    void addDirected(int from, int to, double weight) {
        AdjNode* node = new AdjNode(to, weight);
        // Insert keeping alphabetical order of neighbour name.
        if (adj[from] == nullptr ||
            locationNames[to] < locationNames[adj[from]->vertex]) {
            node->next = adj[from];
            adj[from] = node;
            return;
        }
        AdjNode* cur = adj[from];
        while (cur->next != nullptr &&
               locationNames[cur->next->vertex] < locationNames[to]) {
            cur = cur->next;
        }
        node->next = cur->next;
        cur->next = node;
    }

    void dfsRec(int vertex, bool visited[]) const {
        visited[vertex] = true;
        cout << vertex << " (" << locationNames[vertex] << ")  ";
        AdjNode* cur = adj[vertex];
        while (cur != nullptr) {
            if (!visited[cur->vertex]) dfsRec(cur->vertex, visited);
            cur = cur->next;
        }
    }

public:
    Graph() {
        for (int i = 0; i < GRAPH_VERTICES; i++) adj[i] = nullptr;
        for (int i = 0; i < EDGE_COUNT; i++) {
            addDirected(graphEdges[i].from, graphEdges[i].to, graphEdges[i].weight);
            addDirected(graphEdges[i].to, graphEdges[i].from, graphEdges[i].weight);
        }
    }
    ~Graph() {
        for (int i = 0; i < GRAPH_VERTICES; i++) {
            AdjNode* cur = adj[i];
            while (cur != nullptr) {
                AdjNode* temp = cur;
                cur = cur->next;
                delete temp;
            }
        }
    }

    AdjNode* neighbours(int vertex) const { return adj[vertex]; }

    void displayVertices() const {
        cout << "Vertices (locations):\n";
        for (int i = 0; i < GRAPH_VERTICES; i++) {
            cout << "  " << i << " - " << locationNames[i] << "\n";
        }
    }

    void displayEdges() const {
        cout << "Road connections (undirected, driving distance in km):\n";
        for (int i = 0; i < EDGE_COUNT; i++) {
            cout << "  " << graphEdges[i].from << " (" << locationNames[graphEdges[i].from]
                 << ") -- " << graphEdges[i].to << " (" << locationNames[graphEdges[i].to]
                 << ") : " << graphEdges[i].weight << " km\n";
        }
    }

    void displayAdjacencyList() const {
        cout << "Adjacency list (neighbours in alphabetical order):\n";
        for (int i = 0; i < GRAPH_VERTICES; i++) {
            cout << "  " << i << " (" << locationNames[i] << ") -> ";
            AdjNode* cur = adj[i];
            if (cur == nullptr) cout << "(no neighbours)";
            while (cur != nullptr) {
                cout << cur->vertex << " (" << locationNames[cur->vertex]
                     << ", " << cur->weight << " km)";
                if (cur->next != nullptr) cout << " -> ";
                cur = cur->next;
            }
            cout << "\n";
        }
    }

    // BFS using own array queue.
    void bfs(int start) const {
        bool visited[GRAPH_VERTICES] = {false};
        int queueArr[GRAPH_VERTICES];
        int front = 0, rear = 0;
        visited[start] = true;
        queueArr[rear++] = start;
        cout << "BFS order from vertex " << start << " ("
             << locationNames[start] << "):\n  ";
        while (front < rear) {
            int vertex = queueArr[front++];
            cout << vertex << " (" << locationNames[vertex] << ")  ";
            AdjNode* cur = adj[vertex];
            while (cur != nullptr) {
                if (!visited[cur->vertex]) {
                    visited[cur->vertex] = true;
                    queueArr[rear++] = cur->vertex;
                }
                cur = cur->next;
            }
        }
        cout << "\n";
    }

    void dfs(int start) const {
        bool visited[GRAPH_VERTICES] = {false};
        cout << "DFS order from vertex " << start << " ("
             << locationNames[start] << "):\n  ";
        dfsRec(start, visited);
        cout << "\n";
    }
};

void part3Graph() {
    cout << "\n--------------------------------------------------------\n";
    cout << "PART 3: GRAPH REPRESENTATION, BFS AND DFS\n";
    cout << "--------------------------------------------------------\n";
    cout << "City: Haripur. Travel mode for distances: driving.\n";
    cout << "Start vertex = 39 mod 7 = " << START_VERTEX
         << ", destination vertex = (39 + 3) mod 7 = " << DEST_VERTEX << "\n\n";

    Graph graph;
    graph.displayVertices();
    cout << "\n";
    graph.displayEdges();
    cout << "\n";
    graph.displayAdjacencyList();
    cout << "\nNeighbours are visited in alphabetical order of location name.\n";
    graph.bfs(START_VERTEX);
    graph.dfs(START_VERTEX);
}

// ----- Own array-based binary min-heap -----
struct HeapElement {
    double distance;
    int vertex;
};

class MinHeap {
private:
    static const int MAX_SIZE = 100;
    HeapElement heap[MAX_SIZE];
    int size;

    // Smaller distance first; on equal distance, smaller vertex first.
    bool isSmaller(const HeapElement& a, const HeapElement& b) const {
        if (a.distance != b.distance) return a.distance < b.distance;
        return a.vertex < b.vertex;
    }
    void swapElements(int i, int j) {
        HeapElement temp = heap[i];
        heap[i] = heap[j];
        heap[j] = temp;
    }

public:
    MinHeap() : size(0) {}

    bool isEmpty() const { return size == 0; }

    void insert(double distance, int vertex) {
        heap[size].distance = distance;
        heap[size].vertex = vertex;
        int i = size;
        size++;
        // Bubble up.
        while (i > 0) {
            int parent = (i - 1) / 2;
            if (isSmaller(heap[i], heap[parent])) {
                swapElements(i, parent);
                i = parent;
            } else break;
        }
    }

    HeapElement extractMin() {
        HeapElement minElement = heap[0];
        size--;
        if (size > 0) {
            heap[0] = heap[size];
            // Bubble down.
            int i = 0;
            while (true) {
                int left = 2 * i + 1;
                int right = 2 * i + 2;
                int smallest = i;
                if (left < size && isSmaller(heap[left], heap[smallest]))
                    smallest = left;
                if (right < size && isSmaller(heap[right], heap[smallest]))
                    smallest = right;
                if (smallest == i) break;
                swapElements(i, smallest);
                i = smallest;
            }
        }
        return minElement;
    }

    void display() const {
        cout << "    Heap array: [";
        for (int i = 0; i < size; i++) {
            cout << "(" << heap[i].distance << ", v" << heap[i].vertex << ")";
            if (i < size - 1) cout << ", ";
        }
        cout << "]\n";
    }
};

void part4Dijkstra() {
    cout << "\n--------------------------------------------------------\n";
    cout << "PART 4: DIJKSTRA'S ALGORITHM WITH OWN MIN-HEAP\n";
    cout << "--------------------------------------------------------\n";
    cout << "Start vertex = " << START_VERTEX << " (" << locationNames[START_VERTEX]
         << "), destination vertex = " << DEST_VERTEX << " ("
         << locationNames[DEST_VERTEX] << ")\n";
    cout << "Lazy insertion is used: a new heap entry is inserted whenever a\n"
         << "shorter distance is found, and stale entries are ignored.\n\n";

    Graph graph;
    const double INF = 1e9;
    double dist[GRAPH_VERTICES];
    int predecessor[GRAPH_VERTICES];
    bool done[GRAPH_VERTICES];
    for (int i = 0; i < GRAPH_VERTICES; i++) {
        dist[i] = INF;
        predecessor[i] = -1;
        done[i] = false;
    }

    MinHeap heap;
    int heapOperation = 0;   // counts successful insert/extractMin operations

    dist[START_VERTEX] = 0;
    heap.insert(0, START_VERTEX);
    heapOperation++;
    if (heapOperation <= 5) {
        cout << "Heap operation " << heapOperation
             << ": insert (0, v" << START_VERTEX << ")\n";
        heap.display();
    }

    while (!heap.isEmpty()) {
        HeapElement current = heap.extractMin();
        heapOperation++;
        if (heapOperation <= 5) {
            cout << "Heap operation " << heapOperation << ": extractMin -> ("
                 << current.distance << ", v" << current.vertex << ")\n";
            heap.display();
        }
        int u = current.vertex;
        if (current.distance > dist[u]) continue;   // stale entry, ignore
        if (done[u]) continue;
        done[u] = true;

        AdjNode* cur = graph.neighbours(u);
        while (cur != nullptr) {
            int v = cur->vertex;
            double newDist = dist[u] + cur->weight;
            if (newDist < dist[v]) {
                dist[v] = newDist;
                predecessor[v] = u;
                heap.insert(newDist, v);
                heapOperation++;
                if (heapOperation <= 5) {
                    cout << "Heap operation " << heapOperation << ": insert ("
                         << newDist << ", v" << v << ")\n";
                    heap.display();
                }
            }
            cur = cur->next;
        }
    }

    cout << "\nShortest distances from vertex " << START_VERTEX << " ("
         << locationNames[START_VERTEX] << "):\n";
    for (int i = 0; i < GRAPH_VERTICES; i++) {
        cout << "  To " << i << " (" << locationNames[i] << "): "
             << dist[i] << " km\n";
    }

    // Reconstruct path to destination using predecessors.
    int path[GRAPH_VERTICES];
    int pathLength = 0;
    int at = DEST_VERTEX;
    while (at != -1) {
        path[pathLength++] = at;
        at = predecessor[at];
    }
    cout << "\nShortest path from " << START_VERTEX << " ("
         << locationNames[START_VERTEX] << ") to " << DEST_VERTEX << " ("
         << locationNames[DEST_VERTEX] << "):\n  ";
    for (int i = pathLength - 1; i >= 0; i--) {
        cout << path[i] << " (" << locationNames[path[i]] << ")";
        if (i > 0) cout << " -> ";
    }
    cout << "\nTotal distance: " << dist[DEST_VERTEX] << " km\n";
}

// ============================================================
// PART 5: TOPOLOGICAL SORTING AND CYCLE DETECTION
// ============================================================

const int COURSE_COUNT = 6;
string courseNames[COURSE_COUNT] = {
    "Programming Fundamentals",    // 0
    "Object-Oriented Programming", // 1
    "Data Structures",             // 2
    "Algorithms",                  // 3
    "Database Systems",            // 4
    "Software Engineering"         // 5
};

struct Dependency {
    int before;   // must be completed before
    int after;
};

// Runs Kahn's algorithm with an own array queue.
// Returns number of processed vertices; fills order[].
int kahnTopologicalSort(Dependency deps[], int depCount, int order[],
                        bool showSteps) {
    int indegree[COURSE_COUNT] = {0};
    for (int i = 0; i < depCount; i++) indegree[deps[i].after]++;

    if (showSteps) {
        cout << "Indegrees:\n";
        for (int i = 0; i < COURSE_COUNT; i++) {
            cout << "  " << i << " (" << courseNames[i] << "): "
                 << indegree[i] << "\n";
        }
    }

    int queueArr[COURSE_COUNT];
    int front = 0, rear = 0;
    for (int i = 0; i < COURSE_COUNT; i++) {
        if (indegree[i] == 0) queueArr[rear++] = i;
    }
    if (showSteps) {
        cout << "Vertices with indegree zero at the start: ";
        for (int i = front; i < rear; i++) cout << queueArr[i] << " ";
        cout << "\n";
    }

    int processed = 0;
    while (front < rear) {
        int vertex = queueArr[front++];
        order[processed++] = vertex;
        for (int i = 0; i < depCount; i++) {
            if (deps[i].before == vertex) {
                indegree[deps[i].after]--;
                if (indegree[deps[i].after] == 0) {
                    queueArr[rear++] = deps[i].after;
                }
            }
        }
    }
    return processed;
}

void part5Topological() {
    cout << "\n--------------------------------------------------------\n";
    cout << "PART 5: TOPOLOGICAL SORTING AND CYCLE DETECTION\n";
    cout << "--------------------------------------------------------\n";
    cout << "Courses:\n";
    for (int i = 0; i < COURSE_COUNT; i++) {
        cout << "  " << i << " - " << courseNames[i] << "\n";
    }

    Dependency deps[7] = {
        {0, 1},   // Programming Fundamentals -> OOP
        {1, 2},   // OOP -> Data Structures
        {2, 3},   // Data Structures -> Algorithms
        {2, 4},   // Data Structures -> Database Systems
        {3, 5},   // Algorithms -> Software Engineering
        {4, 5},   // Database Systems -> Software Engineering
        {0, 0}    // placeholder, replaced in cycle test
    };
    const int depCount = 6;

    cout << "\nDependency relationships (A -> B means A before B):\n";
    for (int i = 0; i < depCount; i++) {
        cout << "  " << deps[i].before << " (" << courseNames[deps[i].before]
             << ") -> " << deps[i].after << " (" << courseNames[deps[i].after]
             << ")\n";
    }

    int order[COURSE_COUNT];
    cout << "\nKahn's algorithm on the original dependency graph:\n";
    int processed = kahnTopologicalSort(deps, depCount, order, true);
    cout << "Processed vertices: " << processed << " of " << COURSE_COUNT << "\n";
    if (processed == COURSE_COUNT) {
        cout << "Valid topological ordering:\n  ";
        for (int i = 0; i < COURSE_COUNT; i++) {
            cout << order[i] << " (" << courseNames[order[i]] << ")";
            if (i < COURSE_COUNT - 1) cout << " -> ";
        }
        cout << "\n";
    } else {
        cout << "No valid topological ordering exists (cycle detected).\n";
    }

    // Cycle test: add reverse of existing edge 2 -> 3, i.e. 3 -> 2.
    deps[6].before = 3;
    deps[6].after = 2;
    cout << "\nCycle test: adding reverse dependency 3 ("
         << courseNames[3] << ") -> 2 (" << courseNames[2] << ")\n";
    int order2[COURSE_COUNT];
    int processed2 = kahnTopologicalSort(deps, depCount + 1, order2, true);
    cout << "Processed vertices: " << processed2 << " of " << COURSE_COUNT << "\n";
    if (processed2 < COURSE_COUNT) {
        cout << "Cycle DETECTED: processed (" << processed2
             << ") is smaller than total vertices (" << COURSE_COUNT
             << "), so no valid topological ordering exists.\n";
    } else {
        cout << "No cycle detected.\n";
    }
}

// ============================================================
// MAIN MENU
// ============================================================

void runAutoDemo() {
    cout << "\n========== AUTO DEMO: ALL PARTS IN ORDER ==========\n";
    part1Hashing();
    part2BST();
    part3Graph();
    part4Dijkstra();
    part5Topological();
    cout << "\n========== AUTO DEMO COMPLETE ==========\n";
}

int main() {
    cout.setf(ios::fixed);
    cout.precision(2);
    showBanner();

    int choice = -1;
    while (choice != 0) {
        cout << "\n--------------------------------------------------------\n";
        cout << "MENU - ASSIGNMENT 4\n";
        cout << "  1. Auto demo (run all parts in order)\n";
        cout << "  2. Part 1: Hashing (chaining + linear probing)\n";
        cout << "  3. Part 2: Binary Search Tree\n";
        cout << "  4. Part 3: Graph, BFS and DFS\n";
        cout << "  5. Part 4: Dijkstra with own min-heap\n";
        cout << "  6. Part 5: Topological sorting and cycle detection\n";
        cout << "  0. Exit\n";
        cout << "Enter your choice: ";

        if (!(cin >> choice)) {
            // Input ended (non-interactive run): exit cleanly.
            cout << "\n";
            break;
        }

        switch (choice) {
            case 1: runAutoDemo(); break;
            case 2: part1Hashing(); break;
            case 3: part2BST(); break;
            case 4: part3Graph(); break;
            case 5: part4Dijkstra(); break;
            case 6: part5Topological(); break;
            case 0: cout << "Exiting program.\n"; break;
            default: cout << "Invalid choice. Please enter 0 to 6.\n"; break;
        }
    }
    return 0;
}
