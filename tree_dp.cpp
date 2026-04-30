/*
 * ============================================================
 *  Advanced Tree Algorithms with Dynamic Programming
 *  File: tree_dp.cpp
 *
 *  Algorithms implemented
 *  ─────────────────────
 *  1. DFS-based subtree size & sum computation  (bottom-up DP)
 *  2. Lowest Common Ancestor  (binary lifting, O(log n) / query)
 *  3. Maximum Path Sum in a weighted tree       (DP + DFS)
 *  4. Tree visualisation (ASCII, console)
 *
 *  Compile: g++ -O2 -std=c++17 tree_dp.cpp -o tree_dp
 *  Run    : ./tree_dp
 * ============================================================
 */

#include "tree_dp.h"

// ── Global definitions ──────────────────────────────────────
vector<pair<int,int>> adj[MAXN];
int  n;

long long dp_subtree_size[MAXN];
long long dp_subtree_sum [MAXN];
long long dp_max_path    [MAXN];
long long node_val       [MAXN];

int  depth  [MAXN];
int  up     [MAXN][LOG];
bool visited[MAXN];

long long global_max_path;

// ============================================================
//  1.  BUILD TREE
// ============================================================
/*
 * Reads n nodes and (n-1) weighted edges from stdin.
 * Graph is stored as an undirected adjacency list.
 */
void buildTree(int nodes) {
    n = nodes;
    for (int i = 1; i <= n; i++) adj[i].clear();

    cout << "\nEnter node values (space-separated, for nodes 1.." << n << "):\n> ";
    for (int i = 1; i <= n; i++) cin >> node_val[i];

    int edges = n - 1;
    cout << "\nEnter " << edges << " edges as:  u  v  weight\n";
    for (int i = 0; i < edges; i++) {
        int u, v, w;
        cout << "  Edge " << i + 1 << ": ";
        cin >> u >> v >> w;
        adj[u].push_back({v, w});
        adj[v].push_back({u, w});
    }
}

// ============================================================
//  2.  DFS — SUBTREE SIZE & SUM  (bottom-up DP)
// ============================================================
/*
 * For each node v:
 *   dp_subtree_size[v] = number of nodes in the subtree
 *   dp_subtree_sum[v]  = sum of node_val[] in the subtree
 *
 * Recurrence:
 *   dp_subtree_size[v] = 1 + Σ dp_subtree_size[c]   (for each child c)
 *   dp_subtree_sum[v]  = node_val[v] + Σ dp_subtree_sum[c]
 *
 * Time : O(n)   Space: O(n)
 */
void dfs_subtree(int v, int parent) {
    dp_subtree_size[v] = 1;
    dp_subtree_sum [v] = node_val[v];

    for (auto [u, w] : adj[v]) {
        if (u == parent) continue;
        dfs_subtree(u, v);
        dp_subtree_size[v] += dp_subtree_size[u];
        dp_subtree_sum [v] += dp_subtree_sum [u];
    }
}

// ============================================================
//  3.  LCA — BINARY LIFTING
// ============================================================
/*
 * Pre-process:
 *   up[v][0] = parent of v
 *   up[v][k] = 2^k-th ancestor of v  (via DP: up[v][k] = up[up[v][k-1]][k-1])
 *
 * Query LCA(u, v):
 *   1. Bring u and v to same depth.
 *   2. Lift both in parallel until they meet.
 *
 * Pre-process: O(n log n)   Query: O(log n)
 */
void dfs_lca_build(int v, int parent, int d) {
    visited[v] = true;
    depth[v]   = d;
    up[v][0]   = (parent == -1) ? v : parent;   // root's ancestor = itself

    for (int k = 1; k < LOG; k++)
        up[v][k] = up[up[v][k-1]][k-1];

    for (auto [u, w] : adj[v]) {
        if (!visited[u])
            dfs_lca_build(u, v, d + 1);
    }
}

int lca(int u, int v) {
    // ensure u is deeper
    if (depth[u] < depth[v]) swap(u, v);
    int diff = depth[u] - depth[v];

    // lift u to depth of v
    for (int k = 0; k < LOG; k++)
        if ((diff >> k) & 1)
            u = up[u][k];

    if (u == v) return u;

    // lift both until one step below LCA
    for (int k = LOG - 1; k >= 0; k--)
        if (up[u][k] != up[v][k]) {
            u = up[u][k];
            v = up[v][k];
        }
    return up[u][0];
}

// ============================================================
//  4.  MAXIMUM PATH SUM IN A TREE  (DP)
// ============================================================
/*
 * A path in a tree is any sequence of nodes connected by edges
 * (need not pass through root).
 *
 * For each node v, define:
 *   dp_max_path[v] = maximum sum of a path starting at v going DOWN.
 *
 * Recurrence:
 *   dp_max_path[v] = node_val[v]
 *                  + max(0, max over children c of (dp_max_path[c] + edge_weight(v,c)))
 *
 * Global answer:
 *   For each v, consider v as the "bend" of the path.
 *   Combine two best child arms to update global_max_path.
 *
 * Time: O(n)   Space: O(n)
 */
void dfs_max_path(int v, int parent) {
    dp_max_path[v] = node_val[v];

    long long best1 = 0, best2 = 0;   // two largest child arms

    for (auto [u, w] : adj[v]) {
        if (u == parent) continue;
        dfs_max_path(u, v);

        long long arm = dp_max_path[u] + (long long)w;
        if (arm > best1) { best2 = best1; best1 = arm; }
        else if (arm > best2) { best2 = arm; }
    }

    dp_max_path[v] += best1;   // best downward arm from v

    // update global answer: path through v using two arms (or just one / just v)
    long long path_thru_v = node_val[v] + best1 + best2;
    global_max_path = max(global_max_path, path_thru_v);
}

// ============================================================
//  5.  QUERY HELPERS
// ============================================================
long long querySubtreeSum(int v) {
    return dp_subtree_sum[v];
}

long long queryMaxPathSum() {
    return global_max_path;
}

// ============================================================
//  6.  ASCII TREE VISUALISATION
// ============================================================
/*
 * Prints a simple indented tree showing:
 *   Node id | value | subtree_size | subtree_sum | max_path_arm
 */
void printTree(int v, int parent, const string& prefix, bool isLast) {
    cout << prefix;
    cout << (isLast ? "└── " : "├── ");
    cout << "Node " << v
         << "  [val=" << node_val[v]
         << ", sub_size=" << dp_subtree_size[v]
         << ", sub_sum="  << dp_subtree_sum[v]
         << ", path_arm=" << dp_max_path[v]
         << "]\n";

    vector<int> children;
    for (auto [u, w] : adj[v])
        if (u != parent) children.push_back(u);

    for (int i = 0; i < (int)children.size(); i++) {
        string newPrefix = prefix + (isLast ? "    " : "│   ");
        printTree(children[i], v, newPrefix, i == (int)children.size() - 1);
    }
}

void printResults(int root) {
    cout << "\n╔══════════════════════════════════════════════════╗\n";
    cout << "║         TREE DP — RESULTS SUMMARY               ║\n";
    cout << "╚══════════════════════════════════════════════════╝\n";

    cout << "\n📌 Subtree DP values (size and sum):\n";
    cout << "   Node  | Value | Sub-Size | Sub-Sum | Path-Arm\n";
    cout << "   ------+-------+----------+---------+---------\n";
    for (int i = 1; i <= n; i++) {
        printf("   %4d  | %5lld | %8lld | %7lld | %8lld\n",
               i, node_val[i],
               dp_subtree_size[i],
               dp_subtree_sum[i],
               dp_max_path[i]);
    }

    cout << "\n🌳 Tree Structure (rooted at node " << root << "):\n";
    printTree(root, -1, "", true);

    cout << "\n📊 Global Maximum Path Sum = " << global_max_path << "\n";
}

// ============================================================
//  DEMO: Interactive Menu
// ============================================================
void showMenu() {
    cout << "\n╔══════════════════════════════════════╗\n";
    cout << "║  Advanced Tree Algorithms with DP    ║\n";
    cout << "╚══════════════════════════════════════╝\n";
    cout << "  1. Run built-in demo (7-node tree)\n";
    cout << "  2. Enter custom tree\n";
    cout << "  3. Exit\n";
    cout << "Choose: ";
}

void runDemo() {
    /*
     *  Demo tree (1-indexed, root = 1):
     *
     *          1 (val=10)
     *         / \
     *   w=2  /   \ w=3
     *       2     3 (val=5)
     *      (val=8)
     *      / \
     * w=1 /   \ w=4
     *    4     5
     *  (val=3) (val=7)
     *           |  w=2
     *           6
     *         (val=6)
     *           | w=1
     *           7
     *         (val=4)
     */
    n = 7;
    long long vals[] = {0, 10, 8, 5, 3, 7, 6, 4};  // 1-indexed
    for (int i = 1; i <= n; i++) node_val[i] = vals[i];

    auto addEdge = [](int u, int v, int w) {
        adj[u].push_back({v, w});
        adj[v].push_back({u, w});
    };
    for (int i = 1; i <= n; i++) adj[i].clear();
    addEdge(1, 2, 2);
    addEdge(1, 3, 3);
    addEdge(2, 4, 1);
    addEdge(2, 5, 4);
    addEdge(5, 6, 2);
    addEdge(6, 7, 1);

    cout << "\n[Demo] 7-node weighted tree loaded.\n";
}

// ============================================================
//  MAIN
// ============================================================
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int choice;
    showMenu();
    cin >> choice;

    if (choice == 3) { cout << "Bye!\n"; return 0; }

    if (choice == 1) {
        runDemo();
    } else {
        cout << "\nEnter number of nodes: ";
        cin >> n;
        buildTree(n);
    }

    int root = 1;

    // ── Pass 1: subtree DP ──────────────────────────────────
    dfs_subtree(root, -1);

    // ── Pass 2: LCA pre-processing ──────────────────────────
    memset(visited, false, sizeof(visited));
    dfs_lca_build(root, -1, 0);

    // ── Pass 3: Maximum path sum ────────────────────────────
    global_max_path = LLONG_MIN;
    dfs_max_path(root, -1);

    // ── Print all results ───────────────────────────────────
    printResults(root);

    // ── Interactive LCA queries ─────────────────────────────
    cout << "\n─────────────────────────────────────────────\n";
    cout << "LCA Queries (enter 0 0 to quit):\n";
    int u, v;
    while (true) {
        cout << "  Query LCA(u, v) — u v: ";
        cin >> u >> v;
        if (!u && !v) break;
        if (u < 1 || u > n || v < 1 || v > n) {
            cout << "  ⚠  Nodes out of range [1.." << n << "]\n";
            continue;
        }
        int ancestor = lca(u, v);
        cout << "  LCA(" << u << ", " << v << ") = " << ancestor
             << "  [depth=" << depth[ancestor] << "]\n";
    }

    // ── Subtree sum queries ─────────────────────────────────
    cout << "\nSubtree Sum Queries (enter 0 to quit):\n";
    int q;
    while (true) {
        cout << "  Query subtree_sum(v) — v: ";
        cin >> q;
        if (!q) break;
        if (q < 1 || q > n) {
            cout << "  ⚠  Node out of range.\n";
            continue;
        }
        cout << "  subtree_sum(" << q << ") = " << querySubtreeSum(q) << "\n";
    }

    cout << "\n✅ Done. Global Max Path Sum = " << global_max_path << "\n\n";
    return 0;
}
