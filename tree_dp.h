#ifndef TREE_DP_H
#define TREE_DP_H

/*
 * ============================================================
 *  Advanced Tree Algorithms with Dynamic Programming
 *  File: tree_dp.h
 *  Description: Header file — data structures & declarations
 * ============================================================
 */

#include <bits/stdc++.h>
using namespace std;

// ── Constants ───────────────────────────────────────────────
const int MAXN  = 100005;   // Maximum number of nodes
const int LOG   = 17;       // log2(MAXN) ceiling, for LCA binary lifting
const int NEG_INF = INT_MIN / 2;

// ── Global Tree Representation ──────────────────────────────
extern vector<pair<int,int>> adj[MAXN]; // adj[u] = {v, weight}
extern int n;                           // number of nodes (1-indexed)

// ── DP Arrays ───────────────────────────────────────────────
extern long long dp_subtree_size[MAXN]; // dp_subtree_size[v] = size of subtree rooted at v
extern long long dp_subtree_sum [MAXN]; // dp_subtree_sum[v]  = sum of node values in subtree
extern long long dp_max_path    [MAXN]; // dp_max_path[v]     = max root-to-leaf path sum through v
extern long long node_val       [MAXN]; // node values

// ── LCA (Binary Lifting) Arrays ─────────────────────────────
extern int  depth [MAXN];
extern int  up    [MAXN][LOG]; // up[v][k] = 2^k-th ancestor of v
extern bool visited[MAXN];

// ── Max Path Sum (global answer) ────────────────────────────
extern long long global_max_path;

// ── Function Declarations ───────────────────────────────────

// Build / input
void buildTree(int nodes);

// DFS-based DP passes
void dfs_subtree (int v, int parent);    // fills subtree size + sum
void dfs_lca_build(int v, int parent, int d); // builds LCA table
void dfs_max_path (int v, int parent);   // fills dp_max_path, updates global

// Query functions
int  lca          (int u, int v);
long long querySubtreeSum (int v);
long long queryMaxPathSum ();            // returns global_max_path

// Utility / display
void printResults (int root = 1);

#endif // TREE_DP_H
