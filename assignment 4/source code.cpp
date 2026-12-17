#include <iostream>
#include <string>
#include <ctime>
using namespace std;

const string STUDENT_NAME = "Muhammad Allah Yar";
const string ROLL_NUMBER = "F24-0612";
const int RR = 12;
const int T = RR / 10;
const int U = RR % 10;
const int M = 11 + (RR % 5);
const int START = RR % 7;
const int DEST = (RR + 3) % 7;
const int V = 7;
const double INF = 1000000000.0;

string places[10] = {
    "Home of Muhammad Allah Yar",
    "University of Haripur",
    "DHQ Hospital Haripur",
    "Main Bazar Haripur",
    "General Bus Stand Haripur",
    "Haripur Railway Station",
    "Jinnah Park Haripur",
    "Govt Post Graduate College Haripur",
    "Pak Austria Fachhochschule",
    "Khanpur Dam"
};

string locations[V] = {
    "University of Haripur",
    "DHQ Hospital Haripur",
    "Main Bazar Haripur",
    "General Bus Stand Haripur",
    "Haripur Railway Station",
    "Pak Austria Fachhochschule",
    "Govt Post Graduate College Haripur"
};

int edgeU[12] = {0, 0, 0, 1, 1, 2, 2, 3, 3, 5, 4, 1};
int edgeV[12] = {1, 2, 3, 2, 4, 4, 6, 6, 5, 6, 6, 3};
double edgeW[12] = {4.5, 4.0, 3.2, 1.2, 2.0, 1.5, 2.2, 2.8, 9.5, 8.0, 2.5, 3.0};
const int E = 12;

void showBanner() {
    time_t now = time(0);
    tm* lt = localtime(&now);
    char dateBuf[30];
    char timeBuf[30];
    strftime(dateBuf, 30, "%d-%m-%Y", lt);
    strftime(timeBuf, 30, "%I:%M:%S %p", lt);
    cout << "========================================================" << endl;
    cout << "DATA STRUCTURES AND ALGORITHMS" << endl;
    cout << "ASSIGNMENT 4" << endl;
    cout << "Student Name : " << STUDENT_NAME << endl;
    cout << "Roll Number  : " << ROLL_NUMBER << endl;
    cout << "Date         : " << dateBuf << endl;
    cout << "Time         : " << timeBuf << endl;
    cout << "========================================================" << endl;
}

int bstKey(int i) {
    return (RR + 13 * i) % 100;
}

void showParameters() {
    cout << endl << "---------------- PERSONALIZED PARAMETERS ----------------" << endl;
    cout << "RR = " << RR << ", T = " << T << ", U = " << U << endl;
    cout << "Hash table size m = 11 + (RR mod 5) = 11 + " << RR % 5 << " = " << M << endl;
    cout << "Hash function h(key) = (ASCII Sum(key) + " << RR << ") mod " << M << endl;
    cout << "BST keys: key_i = (" << RR << " + 13 x i) mod 100" << endl;
    for (int i = 0; i < 10; i++) cout << "  key_" << i << " = (" << RR << " + " << 13 * i << ") mod 100 = " << bstKey(i) << endl;
    cout << "Start vertex = RR mod 7 = " << START << " (" << locations[START] << ")" << endl;
    cout << "Destination vertex = (RR + 3) mod 7 = " << DEST << " (" << locations[DEST] << ")" << endl;
}

int asciiSum(string s) {
    int sum = 0;
    for (int i = 0; i < (int)s.length(); i++) sum += (int)s[i];
    return sum;
}

int hashIndex(string key) {
    return (asciiSum(key) + RR) % M;
}

struct ChainNode {
    string key;
    ChainNode* next;
};

class ChainHashTable {
    ChainNode* table[20];
    int stored;
public:
    ChainHashTable() {
        for (int i = 0; i < M; i++) table[i] = NULL;
        stored = 0;
    }
    bool insert(string key) {
        int idx = hashIndex(key);
        ChainNode* n = new ChainNode;
        n->key = key;
        n->next = NULL;
        bool collision = false;
        if (table[idx] == NULL) {
            table[idx] = n;
        } else {
            collision = true;
            ChainNode* p = table[idx];
            while (p->next != NULL) p = p->next;
            p->next = n;
        }
        stored++;
        return collision;
    }
    bool search(string key, int& idx, int& pos) {
        idx = hashIndex(key);
        pos = 0;
        ChainNode* p = table[idx];
        while (p != NULL) {
            pos++;
            if (p->key == key) return true;
            p = p->next;
        }
        return false;
    }
    bool remove(string key) {
        int idx = hashIndex(key);
        ChainNode* p = table[idx];
        ChainNode* prev = NULL;
        while (p != NULL) {
            if (p->key == key) {
                if (prev == NULL) table[idx] = p->next;
                else prev->next = p->next;
                delete p;
                stored--;
                return true;
            }
            prev = p;
            p = p->next;
        }
        return false;
    }
    void display() {
        for (int i = 0; i < M; i++) {
            cout << "  [" << i << "] ";
            if (i < 10) cout << " ";
            ChainNode* p = table[i];
            if (p == NULL) cout << "NULL";
            while (p != NULL) {
                cout << "\"" << p->key << "\" -> ";
                if (p->next == NULL) cout << "NULL";
                p = p->next;
            }
            cout << endl;
        }
    }
    int count() {
        return stored;
    }
};

class ProbingHashTable {
    string table[20];
    bool used[20];
    int collisions;
public:
    ProbingHashTable() {
        for (int i = 0; i < M; i++) {
            table[i] = "";
            used[i] = false;
        }
        collisions = 0;
    }
    int insert(string key, int& probes) {
        int idx = hashIndex(key);
        probes = 0;
        int tries = 0;
        while (used[idx] && tries < M) {
            cout << "      Collision at index " << idx << " (occupied by \"" << table[idx] << "\") -> probe next" << endl;
            collisions++;
            probes++;
            idx = (idx + 1) % M;
            tries++;
        }
        if (tries == M) return -1;
        table[idx] = key;
        used[idx] = true;
        return idx;
    }
    int search(string key, int& comps) {
        int idx = hashIndex(key);
        comps = 0;
        int tries = 0;
        while (used[idx] && tries < M) {
            comps++;
            if (table[idx] == key) return idx;
            idx = (idx + 1) % M;
            tries++;
        }
        return -1;
    }
    void display() {
        for (int i = 0; i < M; i++) {
            cout << "  [" << i << "] ";
            if (i < 10) cout << " ";
            if (used[i]) cout << table[i] << "  (home index " << hashIndex(table[i]) << ")";
            else cout << "EMPTY";
            cout << endl;
        }
    }
    int totalCollisions() {
        return collisions;
    }
};

void hashingPart() {
    cout << endl << "============== PART 1: HASH TABLE AND COLLISION HANDLING ==============" << endl;
    cout << "Table size m = " << M << ",  h(key) = (ASCII Sum + " << RR << ") mod " << M << endl << endl;
    cout << "Hash index calculation:" << endl;
    for (int i = 0; i < 10; i++) {
        int s = asciiSum(places[i]);
        cout << "  " << i + 1 << ". \"" << places[i] << "\"  ASCII Sum = " << s << "  h = (" << s << " + " << RR
             << ") mod " << M << " = " << hashIndex(places[i]) << endl;
    }

    cout << endl << "---------- B. SEPARATE CHAINING ----------" << endl;
    ChainHashTable ch;
    int chainCollisions = 0;
    for (int i = 0; i < 10; i++) {
        bool c = ch.insert(places[i]);
        cout << "  Insert \"" << places[i] << "\" at index " << hashIndex(places[i]);
        if (c) {
            cout << "  <-- COLLISION (added to chain)";
            chainCollisions++;
        }
        cout << endl;
    }
    cout << endl << "Complete Hash Table (Chaining):" << endl;
    ch.display();
    cout << "Total collisions with chaining = " << chainCollisions << endl;
    cout << "Load Factor = " << ch.count() << " / " << M << " = " << (double)ch.count() / M << endl;

    int idx, pos;
    string existing = places[1];
    string missing = "Sports Complex Haripur";
    cout << endl << "Search existing key \"" << existing << "\": ";
    if (ch.search(existing, idx, pos)) cout << "FOUND at index " << idx << ", position " << pos << " in chain" << endl;
    else cout << "NOT FOUND" << endl;
    cout << "Search missing key \"" << missing << "\" (h = " << hashIndex(missing) << "): ";
    if (ch.search(missing, idx, pos)) cout << "FOUND" << endl;
    else cout << "NOT FOUND" << endl;

    string del = places[3];
    cout << endl << "Delete key \"" << del << "\": " << (ch.remove(del) ? "DELETED" : "NOT FOUND") << endl;
    cout << "Updated Hash Table (Chaining):" << endl;
    ch.display();
    cout << "Load Factor after deletion = " << ch.count() << " / " << M << " = " << (double)ch.count() / M << endl;

    cout << endl << "---------- C. LINEAR PROBING ----------" << endl;
    ProbingHashTable lp;
    for (int i = 0; i < 10; i++) {
        int probes;
        cout << "  Insert \"" << places[i] << "\" (home index " << hashIndex(places[i]) << ")" << endl;
        int finalIdx = lp.insert(places[i], probes);
        cout << "      -> Final position = " << finalIdx;
        if (probes > 0) cout << "  (" << probes << " collision(s))";
        cout << endl;
    }
    cout << endl << "Complete Hash Table (Linear Probing):" << endl;
    lp.display();
    cout << "Total collisions with linear probing = " << lp.totalCollisions() << endl;
    cout << "Load Factor = 10 / " << M << " = " << 10.0 / M << endl;
    int comps;
    int f = lp.search(existing, comps);
    cout << "Search \"" << existing << "\": " << (f != -1 ? "FOUND at index " : "NOT FOUND");
    if (f != -1) cout << f;
    cout << " (" << comps << " probe comparisons)" << endl;
    f = lp.search(missing, comps);
    cout << "Search \"" << missing << "\": " << (f != -1 ? "FOUND" : "NOT FOUND") << " (" << comps << " probe comparisons)" << endl;

    cout << endl << "COMPARISON: Chaining collisions = " << chainCollisions << ", Linear probing collisions = "
         << lp.totalCollisions() << endl;
}

void customHash() {
    string key;
    cout << "Enter a place name: ";
    cin.ignore(10000, '\n');
    getline(cin, key);
    cout << "ASCII Sum = " << asciiSum(key) << ", h(key) = " << hashIndex(key) << endl;
    ChainHashTable ch;
    for (int i = 0; i < 10; i++) ch.insert(places[i]);
    int idx, pos;
    if (ch.search(key, idx, pos)) cout << "FOUND in chaining table at index " << idx << endl;
    else cout << "NOT FOUND in the table" << endl;
}

struct TreeNode {
    int key;
    TreeNode* left;
    TreeNode* right;
};

TreeNode* newNode(int k) {
    TreeNode* n = new TreeNode;
    n->key = k;
    n->left = NULL;
    n->right = NULL;
    return n;
}

TreeNode* bstInsert(TreeNode* root, int k) {
    if (root == NULL) return newNode(k);
    if (k < root->key) root->left = bstInsert(root->left, k);
    else if (k > root->key) root->right = bstInsert(root->right, k);
    return root;
}

bool bstSearch(TreeNode* root, int k, int& steps) {
    steps = 0;
    TreeNode* p = root;
    cout << "  Path: ";
    while (p != NULL) {
        steps++;
        cout << p->key;
        if (p->key == k) {
            cout << endl;
            return true;
        }
        cout << " -> ";
        if (k < p->key) p = p->left;
        else p = p->right;
    }
    cout << "NULL" << endl;
    return false;
}

TreeNode* findMin(TreeNode* root) {
    while (root != NULL && root->left != NULL) root = root->left;
    return root;
}

TreeNode* findMax(TreeNode* root) {
    while (root != NULL && root->right != NULL) root = root->right;
    return root;
}

TreeNode* bstDelete(TreeNode* root, int k) {
    if (root == NULL) return NULL;
    if (k < root->key) root->left = bstDelete(root->left, k);
    else if (k > root->key) root->right = bstDelete(root->right, k);
    else {
        if (root->left == NULL) {
            TreeNode* r = root->right;
            delete root;
            return r;
        }
        if (root->right == NULL) {
            TreeNode* l = root->left;
            delete root;
            return l;
        }
        TreeNode* succ = findMin(root->right);
        cout << "  Node " << k << " has two children. Inorder successor = " << succ->key << endl;
        root->key = succ->key;
        root->right = bstDelete(root->right, succ->key);
    }
    return root;
}

void inorder(TreeNode* r) {
    if (r == NULL) return;
    inorder(r->left);
    cout << r->key << " ";
    inorder(r->right);
}

void preorder(TreeNode* r) {
    if (r == NULL) return;
    cout << r->key << " ";
    preorder(r->left);
    preorder(r->right);
}

void postorder(TreeNode* r) {
    if (r == NULL) return;
    postorder(r->left);
    postorder(r->right);
    cout << r->key << " ";
}

int height(TreeNode* r) {
    if (r == NULL) return -1;
    int lh = height(r->left);
    int rh = height(r->right);
    return 1 + (lh > rh ? lh : rh);
}

void printTree(TreeNode* r, string prefix, bool isLeft, bool isRoot) {
    if (r == NULL) return;
    cout << "  " << prefix;
    if (isRoot) cout << "ROOT: ";
    else cout << (isLeft ? "|-- L: " : "`-- R: ");
    cout << r->key << endl;
    string childPrefix = prefix;
    if (!isRoot) childPrefix += (isLeft ? "|      " : "       ");
    if (r->left != NULL && r->right != NULL) {
        printTree(r->left, childPrefix, true, false);
        printTree(r->right, childPrefix, false, false);
    } else if (r->left != NULL) {
        printTree(r->left, childPrefix, true, false);
    } else if (r->right != NULL) {
        printTree(r->right, childPrefix, false, false);
    }
}

void bstPart() {
    cout << endl << "==================== PART 2: BINARY SEARCH TREE ====================" << endl;
    int keys[10];
    cout << "Generated keys (key_i = (" << RR << " + 13 x i) mod 100):" << endl << "  ";
    for (int i = 0; i < 10; i++) {
        keys[i] = bstKey(i);
        cout << "key_" << i << "=" << keys[i] << "  ";
    }
    cout << endl << endl;
    TreeNode* root = NULL;
    for (int i = 0; i < 10; i++) {
        root = bstInsert(root, keys[i]);
        cout << "  Inserted " << keys[i] << endl;
    }
    cout << endl << "BST Structure:" << endl;
    printTree(root, "", false, true);
    cout << endl << "Inorder   : ";
    inorder(root);
    cout << endl << "Preorder  : ";
    preorder(root);
    cout << endl << "Postorder : ";
    postorder(root);
    cout << endl << endl << "Height of BST (edges) = " << height(root) << endl;
    cout << "Smallest key = " << findMin(root)->key << endl;
    cout << "Largest key  = " << findMax(root)->key << endl;
    int steps;
    cout << endl << "Search key_5 = " << keys[5] << endl;
    if (bstSearch(root, keys[5], steps)) cout << "  FOUND " << keys[5] << " after visiting " << steps << " node(s)" << endl;
    else cout << "  NOT FOUND" << endl;
    cout << endl << "Delete root node key_0 = " << keys[0] << endl;
    root = bstDelete(root, keys[0]);
    cout << endl << "Updated BST Structure:" << endl;
    printTree(root, "", false, true);
    cout << "Inorder after deletion : ";
    inorder(root);
    cout << endl << "New root = " << root->key << ", New height = " << height(root) << endl;
}

struct AdjNode {
    int v;
    double w;
    AdjNode* next;
};

AdjNode* adj[V];

void addDirected(int a, int b, double w) {
    AdjNode* n = new AdjNode;
    n->v = b;
    n->w = w;
    n->next = NULL;
    if (adj[a] == NULL || locations[b] < locations[adj[a]->v]) {
        n->next = adj[a];
        adj[a] = n;
        return;
    }
    AdjNode* p = adj[a];
    while (p->next != NULL && locations[p->next->v] < locations[b]) p = p->next;
    n->next = p->next;
    p->next = n;
}

void buildGraph() {
    for (int i = 0; i < V; i++) adj[i] = NULL;
    for (int i = 0; i < E; i++) {
        addDirected(edgeU[i], edgeV[i], edgeW[i]);
        addDirected(edgeV[i], edgeU[i], edgeW[i]);
    }
}

void bfs(int s) {
    bool visited[V];
    for (int i = 0; i < V; i++) visited[i] = false;
    int q[V];
    int front = 0;
    int rear = 0;
    q[rear++] = s;
    visited[s] = true;
    int step = 1;
    while (front < rear) {
        int u = q[front++];
        cout << "  " << step++ << ". " << u << " - " << locations[u] << endl;
        AdjNode* p = adj[u];
        while (p != NULL) {
            if (!visited[p->v]) {
                visited[p->v] = true;
                q[rear++] = p->v;
            }
            p = p->next;
        }
    }
}

int dfsStep;

void dfsVisit(int u, bool visited[]) {
    visited[u] = true;
    cout << "  " << dfsStep++ << ". " << u << " - " << locations[u] << endl;
    AdjNode* p = adj[u];
    while (p != NULL) {
        if (!visited[p->v]) dfsVisit(p->v, visited);
        p = p->next;
    }
}

void dfs(int s) {
    bool visited[V];
    for (int i = 0; i < V; i++) visited[i] = false;
    dfsStep = 1;
    dfsVisit(s, visited);
}

void graphPart() {
    cout << endl << "============== PART 3: GRAPH REPRESENTATION, BFS AND DFS ==============" << endl;
    cout << "Vertices:" << endl;
    for (int i = 0; i < V; i++) cout << "  " << i << " : " << locations[i] << endl;
    cout << endl << "Road connections (undirected, km):" << endl;
    for (int i = 0; i < E; i++)
        cout << "  " << i + 1 << ". " << locations[edgeU[i]] << " <-> " << locations[edgeV[i]] << " = " << edgeW[i] << " km" << endl;
    cout << endl << "Adjacency List (neighbours in alphabetical order):" << endl;
    for (int i = 0; i < V; i++) {
        cout << "  " << i << " [" << locations[i] << "] -> ";
        AdjNode* p = adj[i];
        while (p != NULL) {
            cout << "(" << p->v << ", " << p->w << " km)";
            if (p->next != NULL) cout << " -> ";
            p = p->next;
        }
        cout << endl;
    }
    cout << endl << "BFS starting from vertex " << START << " (" << locations[START] << "):" << endl;
    bfs(START);
    cout << endl << "DFS starting from vertex " << START << " (" << locations[START] << "):" << endl;
    dfs(START);
}

struct HeapItem {
    double dist;
    int v;
};

class MinHeap {
    HeapItem arr[100];
    int size;
    bool smaller(HeapItem a, HeapItem b) {
        if (a.dist < b.dist) return true;
        if (a.dist == b.dist && a.v < b.v) return true;
        return false;
    }
    void swapItems(int i, int j) {
        HeapItem t = arr[i];
        arr[i] = arr[j];
        arr[j] = t;
    }
public:
    MinHeap() {
        size = 0;
    }
    bool isEmpty() {
        return size == 0;
    }
    void insert(double d, int v) {
        arr[size].dist = d;
        arr[size].v = v;
        int i = size;
        size++;
        while (i > 0 && smaller(arr[i], arr[(i - 1) / 2])) {
            swapItems(i, (i - 1) / 2);
            i = (i - 1) / 2;
        }
    }
    HeapItem extractMin() {
        HeapItem top = arr[0];
        size--;
        arr[0] = arr[size];
        int i = 0;
        while (true) {
            int l = 2 * i + 1;
            int r = 2 * i + 2;
            int s = i;
            if (l < size && smaller(arr[l], arr[s])) s = l;
            if (r < size && smaller(arr[r], arr[s])) s = r;
            if (s == i) break;
            swapItems(i, s);
            i = s;
        }
        return top;
    }
    void display() {
        cout << "      Heap array: ";
        if (size == 0) cout << "(empty)";
        for (int i = 0; i < size; i++) cout << "[" << i << "](" << arr[i].dist << ", v" << arr[i].v << ") ";
        cout << endl;
    }
};

void printPath(int pred[], int v) {
    if (pred[v] == -1) {
        cout << v << " (" << locations[v] << ")";
        return;
    }
    printPath(pred, pred[v]);
    cout << " -> " << v << " (" << locations[v] << ")";
}

void dijkstraPart() {
    cout << endl << "========== PART 4: DIJKSTRA'S ALGORITHM WITH OWN MIN-HEAP ==========" << endl;
    double dist[V];
    int pred[V];
    bool done[V];
    for (int i = 0; i < V; i++) {
        dist[i] = INF;
        pred[i] = -1;
        done[i] = false;
    }
    MinHeap h;
    int ops = 0;
    dist[START] = 0;
    h.insert(0, START);
    ops++;
    cout << "  Operation " << ops << ": insert(0, v" << START << ")" << endl;
    h.display();
    while (!h.isEmpty()) {
        HeapItem cur = h.extractMin();
        ops++;
        if (ops <= 5) {
            cout << "  Operation " << ops << ": extractMin() -> (" << cur.dist << ", v" << cur.v << ")" << endl;
            h.display();
        }
        if (cur.dist > dist[cur.v] || done[cur.v]) {
            if (ops <= 5) cout << "      Stale entry ignored" << endl;
            continue;
        }
        done[cur.v] = true;
        AdjNode* p = adj[cur.v];
        while (p != NULL) {
            double nd = dist[cur.v] + p->w;
            if (nd < dist[p->v]) {
                dist[p->v] = nd;
                pred[p->v] = cur.v;
                h.insert(nd, p->v);
                ops++;
                if (ops <= 5) {
                    cout << "  Operation " << ops << ": insert(" << nd << ", v" << p->v << ")  [dist[" << p->v
                         << "] updated via " << cur.v << "]" << endl;
                    h.display();
                }
            }
            p = p->next;
        }
    }
    cout << endl << "Shortest distances from " << START << " (" << locations[START] << "):" << endl;
    for (int i = 0; i < V; i++) {
        cout << "  To " << i << " (" << locations[i] << ") = ";
        if (dist[i] >= INF) cout << "INF";
        else cout << dist[i] << " km";
        cout << "   | predecessor = " << pred[i] << endl;
    }
    cout << endl << "Shortest path from " << START << " to destination " << DEST << ":" << endl << "  ";
    printPath(pred, DEST);
    cout << endl << "  Total distance = " << dist[DEST] << " km" << endl;
}

const int C = 6;
string courses[C] = {
    "Programming Fundamentals",
    "Object-Oriented Programming",
    "Data Structures",
    "Algorithms",
    "Database Systems",
    "Software Engineering"
};

bool kahn(int g[C][C]) {
    int indeg[C];
    for (int i = 0; i < C; i++) indeg[i] = 0;
    for (int i = 0; i < C; i++)
        for (int j = 0; j < C; j++)
            if (g[i][j]) indeg[j]++;
    cout << "  Indegrees: ";
    for (int i = 0; i < C; i++) cout << i << "=" << indeg[i] << "  ";
    cout << endl;
    int q[C];
    int front = 0;
    int rear = 0;
    cout << "  Initial zero-indegree vertices: ";
    for (int i = 0; i < C; i++) {
        if (indeg[i] == 0) {
            q[rear++] = i;
            cout << i << " ";
        }
    }
    if (rear == 0) cout << "NONE";
    cout << endl;
    int order[C];
    int processed = 0;
    while (front < rear) {
        int u = q[front++];
        order[processed++] = u;
        cout << "  Process " << u << " (" << courses[u] << ")";
        for (int j = 0; j < C; j++) {
            if (g[u][j]) {
                indeg[j]--;
                cout << " | indeg[" << j << "]=" << indeg[j];
                if (indeg[j] == 0) q[rear++] = j;
            }
        }
        cout << endl;
    }
    cout << "  Processed vertices = " << processed << " out of " << C << endl;
    if (processed < C) {
        cout << "  CYCLE DETECTED! No valid topological ordering exists." << endl;
        return false;
    }
    cout << "  Valid Topological Order:" << endl << "  ";
    for (int i = 0; i < C; i++) {
        cout << courses[order[i]];
        if (i < C - 1) cout << " -> ";
    }
    cout << endl;
    return true;
}

void topoPart() {
    cout << endl << "========== PART 5: TOPOLOGICAL SORTING AND CYCLE DETECTION ==========" << endl;
    int g[C][C];
    for (int i = 0; i < C; i++)
        for (int j = 0; j < C; j++) g[i][j] = 0;
    int from[7] = {0, 1, 1, 2, 2, 3, 4};
    int to[7] = {1, 2, 4, 3, 4, 5, 5};
    cout << "Courses:" << endl;
    for (int i = 0; i < C; i++) cout << "  " << i << " : " << courses[i] << endl;
    cout << "Dependencies (A -> B means A before B):" << endl;
    for (int i = 0; i < 7; i++) {
        g[from[i]][to[i]] = 1;
        cout << "  " << courses[from[i]] << " -> " << courses[to[i]] << endl;
    }
    cout << endl << "Kahn's Algorithm on original graph:" << endl;
    kahn(g);
    cout << endl << "Adding reverse edge: " << courses[3] << " -> " << courses[2] << " (reverse of "
         << courses[2] << " -> " << courses[3] << ")" << endl;
    g[3][2] = 1;
    cout << "Kahn's Algorithm on modified graph:" << endl;
    kahn(g);
}

int main() {
    showBanner();
    buildGraph();
    int choice = -1;
    while (choice != 0) {
        cout << endl << "========= HARIPUR INFORMATION AND NAVIGATION SYSTEM - MAIN MENU =========" << endl;
        cout << "1. Show Personalized Parameters" << endl;
        cout << "2. Part 1 - Hashing (Chaining and Linear Probing)" << endl;
        cout << "3. Part 2 - Binary Search Tree" << endl;
        cout << "4. Part 3 - Graph, BFS and DFS" << endl;
        cout << "5. Part 4 - Dijkstra with Min-Heap" << endl;
        cout << "6. Part 5 - Topological Sort and Cycle Detection" << endl;
        cout << "7. Hash and Search Any Place Name (custom input)" << endl;
        cout << "8. Show Banner Again" << endl;
        cout << "0. Exit" << endl;
        cout << "Enter your choice: ";
        if (!(cin >> choice)) break;
        if (choice == 1) showParameters();
        else if (choice == 2) hashingPart();
        else if (choice == 3) bstPart();
        else if (choice == 4) graphPart();
        else if (choice == 5) dijkstraPart();
        else if (choice == 6) topoPart();
        else if (choice == 7) customHash();
        else if (choice == 8) showBanner();
        else if (choice == 0) cout << "Exiting program. Allah Hafiz!" << endl;
        else cout << "Invalid choice. Try again." << endl;
    }
    return 0;
}
