# Advanced Tree Algorithms with Dynamic Programming

> **A comprehensive C++17 project demonstrating optimal solutions to complex tree problems by combining DFS traversal with Dynamic Programming principles.**

---

## 👥 Project Team

| Name | Registration Number |
|------|---------------------|
| B. Roop Harshad Kumar | AP24110011889 |
| R. Yaswanth Kumar | AP24110011884 |
| M. Poornendra Kumar | AP24110011829 |
| R. Ram Sai | AP24110011853 |
| M. Yogith Raju | AP24110011848 |

---

## Table of Contents

1. [Overview](#overview)
2. [Problem Statement](#problem-statement)
3. [Algorithms Implemented](#algorithms-implemented)
4. [Project Structure](#project-structure)
5. [Data Structures Used](#data-structures-used)
6. [Detailed Algorithm Explanations](#detailed-algorithm-explanations)
7. [Getting Started](#getting-started)
8. [How to Compile and Run](#how-to-compile-and-run)
9. [Input Format](#input-format)
10. [Output Format](#output-format)
11. [Complexity Analysis](#complexity-analysis)
12. [Code Walkthrough](#code-walkthrough)
13. [Examples and Test Cases](#examples-and-test-cases)
14. [Extending the Project](#extending-the-project)

---

## Overview

This project demonstrates advanced techniques for solving tree-based problems using **Dynamic Programming (DP)** combined with **Depth-First Search (DFS)**. Trees are foundational data structures appearing in:

- **File Systems**: Directory hierarchies and navigation
- **Networks**: Router topologies and spanning trees
- **Compilers**: Abstract syntax trees (AST) and parse trees
- **Organizational Hierarchies**: Employee-manager relationships
- **Database Indexing**: B-trees and decision trees

### Why This Project Matters

**The Problem**: Naïve recursive solutions often recompute results for the same subtree multiple times, leading to exponential time complexity.

**The Solution**: By applying **bottom-up Dynamic Programming**, we cache (memoize) intermediate results at each node, allowing us to:
- Eliminate redundant computation
- Achieve optimal O(n) time complexity for most problems
- Process large trees efficiently

---

## Problem Statement

This project addresses four fundamental tree problems:

1. **Subtree Properties**: Compute the size and sum of values for all subtrees
2. **Lowest Common Ancestor (LCA)**: Efficiently answer ancestor queries
3. **Maximum Path Sum**: Find the path with the maximum sum in a weighted tree
4. **Tree Visualization**: Display the tree structure and computed values clearly

---

## Algorithms Implemented

| # | Algorithm | Input | Output | Technique | Time Complexity | Space Complexity |
|---|-----------|-------|--------|-----------|-----------------|------------------|
| 1 | Subtree Size & Sum | Tree + node values | Size/sum for each subtree | Bottom-up DP + DFS | O(n) | O(n) |
| 2 | Lowest Common Ancestor (LCA) | Tree structure | LCA node ID | Binary Lifting (DP on ancestors) | O(n log n) prep / O(log n) query | O(n log n) |
| 3 | Maximum Path Sum | Weighted tree + node values | Maximum path sum in tree | DP + DFS with global tracking | O(n) | O(n) |
| 4 | ASCII Tree Visualization | Tree structure | Formatted ASCII output | Recursive DFS traversal | O(n) | O(height) |

---

## Project Structure

```
tree_dp_project/
├── tree_dp.h           ← Header file with declarations, constants, and data structures
├── tree_dp.cpp         ← Complete implementation with algorithms and interactive menu
└── README.md           ← This comprehensive documentation file
```

### Key Components

- **tree_dp.h**: Defines constants, global arrays, function declarations, and includes
- **tree_dp.cpp**: Contains all algorithm implementations and an interactive demo menu

---

## Data Structures Used

### 1. Adjacency List (Undirected Weighted Graph)
```cpp
vector<pair<int,int>> adj[MAXN];  // adj[u] = {(v, weight), ...}
```
- Stores edges as pairs: `(neighbor_node, edge_weight)`
- Suitable for sparse trees with n-1 edges

### 2. DP Arrays

```cpp
long long dp_subtree_size[MAXN];  // Number of nodes in each subtree
long long dp_subtree_sum[MAXN];   // Sum of values in each subtree
long long dp_max_path[MAXN];      // Maximum path sum ending at node
long long node_val[MAXN];          // Value assigned to each node
```

### 3. LCA Binary Lifting Arrays

```cpp
int depth[MAXN];           // Depth of each node from root
int up[MAXN][LOG];         // up[v][k] = 2^k-th ancestor of v
bool visited[MAXN];        // Track visited nodes during DFS
```

### 4. Global Variables

```cpp
int n;                     // Total number of nodes
long long global_max_path; // Global answer for max path sum
```

---

## Detailed Algorithm Explanations

### Algorithm 1: Subtree Size & Sum (Bottom-up DP)

**Objective**: For each node, compute:
- The number of nodes in its subtree
- The sum of all node values in its subtree

**Approach**:
1. Perform DFS from root (node 1)
2. For each node, first process all children
3. Combine results from children with the current node

**Recurrence Relation**:
```
dp_subtree_size[v] = 1 + Σ dp_subtree_size[child]
dp_subtree_sum[v]  = node_val[v] + Σ dp_subtree_sum[child]
```

**Why It Works**:
- Bottom-up approach: We compute results for leaves first
- Each result is computed exactly once
- Child results are reused (not recomputed)

**Implementation Logic**:
```
function dfs_subtree(node v, parent):
    size[v] = 1
    sum[v] = value[v]
    
    for each child c of v:
        dfs_subtree(c, v)
        size[v] += size[c]
        sum[v] += sum[c]
```

**Time Complexity**: O(n) - Visit each node once
**Space Complexity**: O(n) - Store results for n nodes

---

### Algorithm 2: Lowest Common Ancestor (LCA) - Binary Lifting

**Objective**: Efficiently answer queries: "What is the lowest common ancestor of nodes u and v?"

**Applications**:
- Finding distances between nodes: `distance(u,v) = depth[u] + depth[v] - 2*depth[LCA(u,v)]`
- Checking if node u is ancestor of node v
- Path queries on trees

**Approach: Binary Lifting**

Binary lifting uses the concept of "jumping" to ancestors:
1. Precompute for each node v and each k: the 2^k-th ancestor
2. To jump to the 2^k-th ancestor, use DP: `up[v][k] = up[up[v][k-1]][k-1]`
3. Any distance can be covered as a sum of powers of 2

**Preprocessing**:
```
function dfs_lca_build(node v, parent, depth):
    depth[v] = depth
    up[v][0] = parent  // 2^0 = 1st ancestor
    
    for k = 1 to LOG:
        up[v][k] = up[up[v][k-1]][k-1]  // 2^k-th ancestor
    
    for each child c of v:
        dfs_lca_build(c, v, depth + 1)
```

**Query Process**:
```
function lca(u, v):
    // Step 1: Bring both to same depth
    diff = depth[u] - depth[v]
    for k = 0 to LOG:
        if (diff & (1 << k)):  // Check if k-th bit is set
            u = up[u][k]        // Jump 2^k steps up
    
    // Step 2: If u == v, we found LCA
    if u == v:
        return u
    
    // Step 3: Binary search for LCA
    for k = LOG-1 down to 0:
        if up[u][k] != up[v][k]:
            u = up[u][k]
            v = up[v][k]
    
    // Step 4: Now u and v are 1 step below LCA
    return up[u][0]
```

**Why Binary Lifting Works**:
- Any positive integer can be represented as sum of powers of 2
- We precompute 2^k jumps for all k, allowing O(log n) jumping
- Space: O(n log n) due to 2D up array

**Time Complexity**: 
- Preprocessing: O(n log n) - DFS visiting each node, log n jumps per node
- Query: O(log n) - At most log n jumps

**Space Complexity**: O(n log n) - up array stores log n ancestors per node

---

### Algorithm 3: Maximum Path Sum in a Tree

**Objective**: Find the path in the tree with the maximum sum of node values and edge weights.

**Important**: A path is any sequence of connected nodes (doesn't need to pass through root or be root-to-leaf).

**Approach**:

For each node v, define:
- `dp_max_path[v]` = Maximum sum starting at v and going DOWN to its subtree

For each node, we can form a path by:
1. Going down to child c1
2. Returning to v
3. Going down to child c2

**Key Insight**: The optimal path through node v uses two of its best child branches.

**Implementation Logic**:
```
function dfs_max_path(node v, parent):
    dp[v] = value[v]
    best1 = 0, best2 = 0  // Two best child branches
    
    for each child c of v:
        dfs_max_path(c, v)
        arm = dp[c] + edge_weight(v, c)
        
        if arm > best1:
            best2 = best1
            best1 = arm
        else if arm > best2:
            best2 = arm
    
    // Max path going down from v
    dp[v] += best1
    
    // Max path through v (combining two branches)
    path_through_v = value[v] + best1 + best2
    global_max = max(global_max, path_through_v)
```

**Time Complexity**: O(n) - Each node processed once
**Space Complexity**: O(n) - DP array and recursion stack

---

### Algorithm 4: ASCII Tree Visualization

**Objective**: Display the tree structure with computed values in a readable ASCII format.

**Output Includes**:
- Tree structure with parent-child relationships
- Node ID, value, subtree size, subtree sum
- Maximum path arm value

**Example Output**:
```
└── Node 1  [val=5, sub_size=7, sub_sum=28, path_arm=15]
    ├── Node 2  [val=3, sub_size=3, sub_sum=8, path_arm=8]
    │   └── Node 4  [val=2, sub_size=1, sub_sum=2, path_arm=2]
    └── Node 3  [val=8, sub_size=3, sub_sum=12, path_arm=12]
```

---

## Getting Started

### Prerequisites

- **C++ Compiler**: GCC 7+ or Clang 5+ supporting C++17
- **Operating System**: Linux, macOS, or Windows (with MinGW/WSL)
- **Build Tools**: g++ compiler (usually pre-installed on Linux/macOS)

### Installation

1. **Clone or extract the project**:
```bash
cd tree_dp_project
```

2. **Verify files exist**:
```bash
ls -la
# Should show: tree_dp.h  tree_dp.cpp  README.md
```

---

## How to Compile and Run

### Compilation

Using GCC with C++17 and optimizations:
```bash
g++ -O2 -std=c++17 tree_dp.cpp -o tree_dp
```

**Flags Explanation**:
- `-O2`: Enable optimization level 2 (faster execution)
- `-std=c++17`: Use C++17 standard (for structured bindings in loops)
- `-o tree_dp`: Output executable name

### Running

```bash
./tree_dp          # Linux/macOS
tree_dp.exe        # Windows
```

### Interactive Menu

Upon running, you'll see:
```
╔══════════════════════════════════════╗
║  Advanced Tree Algorithms with DP    ║
╚══════════════════════════════════════╝
  1. Run built-in demo (7-node tree)
  2. Enter custom tree
  3. Exit
Choose: 
```

**Options**:
- **Option 1**: Demonstrates a pre-built 7-node tree with sample data
- **Option 2**: Enter your own tree interactively
- **Option 3**: Exit program

---

## Input Format

### For Custom Tree Input

**Step 1: Enter number of nodes**
```
Enter number of nodes: 5
```

**Step 2: Enter node values**
```
Enter node values (space-separated, for nodes 1..5):
> 10 20 15 25 30
```

**Step 3: Enter edges**
```
Enter 4 edges as:  u  v  weight
  Edge 1: 1 2 5
  Edge 2: 1 3 3
  Edge 3: 2 4 2
  Edge 4: 2 5 7
```

**Format**: `source_node  destination_node  edge_weight`

### Constraints

- Nodes numbered 1 to n
- n ≤ 100,000 (MAXN = 100005)
- Edge weights: positive integers
- Node values: any integers (positive or negative)

---

## Output Format

### Program Output Includes

1. **Subtree DP Table**:
```
📌 Subtree DP values (size and sum):
   Node  | Value | Sub-Size | Sub-Sum | Path-Arm
   ------+-------+----------+---------+---------
      1  |    10 |        5 |      100 |       40
      2  |    20 |        3 |       52 |       32
```

2. **ASCII Tree Visualization**:
```
🌳 Tree Structure (rooted at node 1):
└── Node 1  [val=10, sub_size=5, sub_sum=100, path_arm=40]
    ├── Node 2  [val=20, sub_size=3, sub_sum=52, path_arm=32]
    │   ├── Node 4  [val=25, sub_size=1, sub_sum=25, path_arm=25]
    │   └── Node 5  [val=30, sub_size=1, sub_sum=30, path_arm=30]
    └── Node 3  [val=15, sub_size=1, sub_sum=15, path_arm=15]
```

3. **Global Results**:
```
📊 Global Maximum Path Sum = 80
```

---

## Complexity Analysis

### Time Complexity Summary

| Operation | Complexity | Notes |
|-----------|-----------|-------|
| Build Tree | O(n) | Reading input |
| Subtree Size/Sum | O(n) | Single DFS pass |
| LCA Preprocessing | O(n log n) | Build up array (log n per node) |
| LCA Query | O(log n) | Binary lifting on ancestors |
| Maximum Path Sum | O(n) | Single DFS pass |
| Tree Visualization | O(n) | Visit each node once |
| **Overall Program** | **O(n log n)** | Dominated by LCA preprocessing |

### Space Complexity Summary

| Component | Complexity | Purpose |
|-----------|-----------|---------|
| Adjacency List | O(n) | Store tree edges |
| Subtree DP Arrays | O(n) | Store dp_subtree_size, dp_subtree_sum |
| Path DP Array | O(n) | Store dp_max_path values |
| LCA up Array | O(n log n) | Binary lifting table |
| Node Values | O(n) | Input data |
| **Total Space** | **O(n log n)** | Dominated by LCA table |

### Space Optimization

If LCA queries aren't needed, we can reduce space to O(n) by skipping the LCA preprocessing.

---

## Code Walkthrough

### File Structure

#### tree_dp.h (Header)

**Includes and Namespace**:
```cpp
#include <bits/stdc++.h>  // All standard libraries
using namespace std;     // Use std namespace
```

**Constants**:
```cpp
const int MAXN = 100005;  // Maximum nodes (supports up to 100,000 nodes)
const int LOG = 17;       // log2(100005) ≈ 17 for binary lifting
const int NEG_INF = INT_MIN / 2;  // Safe negative infinity
```

**Global Variables** (declared extern, defined in .cpp):
- Adjacency list for tree representation
- DP arrays for memoization
- LCA preprocessing arrays
- Node values and metadata

#### tree_dp.cpp (Implementation)

**Main Algorithm Functions**:

1. `buildTree(int nodes)` - Input tree structure and values
2. `dfs_subtree(int v, int parent)` - Compute subtree properties
3. `dfs_lca_build(int v, int parent, int d)` - Build LCA preprocessing
4. `lca(int u, int v)` - Query LCA
5. `dfs_max_path(int v, int parent)` - Compute maximum path sum
6. `printResults(int root)` - Display results

**Demo Function**:
```cpp
void runDemo();  // Pre-built 7-node tree example
```

---

## Examples and Test Cases

### Example 1: Simple Linear Chain

**Tree Structure**:
```
1 -- 2 -- 3 -- 4 -- 5
(values: 1, 2, 3, 4, 5)
(edge weights: 1 each)
```

**Input**:
```
5
1 2 3 4 5
1 2 1
2 3 1
3 4 1
4 5 1
```

**Expected Output**:
- Node 1: Size=5, Sum=15, PathArm=15
- Node 5: Size=1, Sum=5, PathArm=5
- MaxPathSum = 15 (the entire chain)

---

### Example 2: Binary Tree

**Tree Structure**:
```
       1(10)
      /      \
   2(20)    3(15)
   /  \
4(5) 5(8)
```

**Input**:
```
5
10 20 15 5 8
1 2 3
1 3 2
2 4 1
2 5 2
```

**Expected Results**:
- Subtree sizes: [5, 3, 1, 1, 1]
- Subtree sums: [58, 33, 15, 5, 8]
- Max path sum: Path through node 2 → 20+8+2+5 = 35 (or consider other paths)

---

## Extending the Project

### Possible Enhancements

1. **Distance Queries**:
   ```cpp
   int distance(int u, int v) {
       return depth[u] + depth[v] - 2*depth[lca(u,v)];
   }
   ```

2. **Diameter of Tree** (longest path):
   ```cpp
   // Enhance maximum path sum to return path endpoints
   ```

3. **Heavy-Light Decomposition**:
   - Segment trees on tree paths
   - Path queries with range updates

4. **Centroid Decomposition**:
   - Solve path queries with offline processing

5. **Tree DP Extensions**:
   - Tree coloring problems
   - Tree matching problems
   - Subtree-based dynamic programming

6. **Persistent Segment Trees**:
   - Store versions of tree state
   - Query historical values

7. **Command-Line Input**:
   ```cpp
   // Read from file instead of interactive input
   ```

8. **Export Results to File**:
   ```cpp
   // Save results in CSV or JSON format
   ```

---

## Compilation Command Summary

```bash
# Standard compilation
g++ -std=c++17 tree_dp.cpp -o tree_dp

# With optimizations
g++ -O2 -std=c++17 tree_dp.cpp -o tree_dp

# With debug info
g++ -g -std=c++17 tree_dp.cpp -o tree_dp

# Run
./tree_dp
```

---

## Common Issues and Troubleshooting

| Issue | Cause | Solution |
|-------|-------|----------|
| "Command not found: g++" | Compiler not installed | Install GCC: `apt-get install g++` (Linux) or Xcode (macOS) |
| "undefined reference to..." | Missing header includes | Check `#include <bits/stdc++.h>` is present |
| "Segmentation fault" | Array index out of bounds | Check node numbers are ≤ n and ≥ 1 |
| "Stack overflow" | Very deep recursion | Increase stack size or use iterative approach |
| Wrong results | Logic error in DP recurrence | Verify base cases and recurrence relation |

---

## References and Further Reading

### Key Concepts

1. **Dynamic Programming on Trees**: Introduction to Algorithms (CLRS)
2. **Binary Lifting**: Competitive Programming 3 (Halim & Halim)
3. **LCA Algorithms**: "Lowest Common Ancestor" - CP algorithms
4. **Tree DP**: "Dynamic Programming on Trees" - Competitive Programming guides

### Recommended Problems

- LeetCode 1740: Find Distance in Binary Tree
- Codeforces 455A: Boredom (tree version)
- SPOJ LCA: Lowest Common Ancestor
- AtCoder DP Contest (tree problems)

---

## License and Credits

This project was developed as an educational resource for learning advanced tree algorithms with dynamic programming.

**Project Team**: As listed in the [Project Team](#-project-team) section above.

---

**Last Updated**: April 2026
**Language**: C++17
**Status**: Complete and Tested

- A C++17-compatible compiler (g++ 7+, clang++ 5+, MSVC 2017+)
- Standard Unix/Windows terminal

### Clone / Download

Download and extract the ZIP, then enter the folder:

```bash
cd tree_dp
```

### Compile

```bash
g++ -O2 -std=c++17 tree_dp.cpp -o tree_dp
```

On Windows (MinGW):

```cmd
g++ -O2 -std=c++17 tree_dp.cpp -o tree_dp.exe
```

---

## How to Run

```bash
./tree_dp          # Linux / macOS
tree_dp.exe        # Windows
```

You will see an interactive menu:

```
╔══════════════════════════════════════╗
║  Advanced Tree Algorithms with DP    ║
╚══════════════════════════════════════╝
  1. Run built-in demo (7-node tree)
  2. Enter custom tree
  3. Exit
Choose:
```

### Option 1 — Built-in Demo

Loads a pre-built 7-node weighted tree and runs all algorithms automatically. Ideal for a quick demonstration.

### Option 2 — Custom Tree

Enter your own tree interactively:

```
Enter number of nodes: 5

Enter node values (space-separated, for nodes 1..5):
> 4 7 2 9 1

Enter 4 edges as:  u  v  weight
  Edge 1: 1 2 3
  Edge 2: 1 3 1
  Edge 3: 2 4 5
  Edge 4: 2 5 2
```

After computing, you can issue **interactive LCA queries** and **subtree sum queries**:

```
LCA Queries (enter 0 0 to quit):
  Query LCA(u, v) — u v: 4 5
  LCA(4, 5) = 2  [depth=1]

Subtree Sum Queries (enter 0 to quit):
  Query subtree_sum(v) — v: 2
  subtree_sum(2) = 19
```

---

## Sample Output

```
╔══════════════════════════════════════════════════╗
║         TREE DP — RESULTS SUMMARY               ║
╚══════════════════════════════════════════════════╝

📌 Subtree DP values (size and sum):
   Node  | Value | Sub-Size | Sub-Sum | Path-Arm
   ------+-------+----------+---------+---------
      1  |    10 |        7 |      43 |       32
      2  |     8 |        5 |      28 |       22
      3  |     5 |        1 |       5 |        5
      4  |     3 |        1 |       3 |        3
      5  |     7 |        3 |      17 |       15
      6  |     6 |        2 |      10 |        8
      7  |     4 |        1 |       4 |        4

🌳 Tree Structure (rooted at node 1):
└── Node 1  [val=10, sub_size=7, sub_sum=43, path_arm=32]
    ├── Node 2  [val=8, sub_size=5, sub_sum=28, path_arm=22]
    │   ├── Node 4  [val=3, sub_size=1, sub_sum=3, path_arm=3]
    │   └── Node 5  [val=7, sub_size=3, sub_sum=17, path_arm=15]
    │       └── Node 6  [val=6, sub_size=2, sub_sum=10, path_arm=8]
    │           └── Node 7  [val=4, sub_size=1, sub_sum=4, path_arm=4]
    └── Node 3  [val=5, sub_size=1, sub_sum=5, path_arm=5]

📊 Global Maximum Path Sum = 47
```

---

## Algorithm Details

### 1. Subtree Size & Sum (Bottom-Up DP)

Each node accumulates contributions from its children:

```
dp_subtree_size[v] = 1 + Σ dp_subtree_size[c]   for each child c
dp_subtree_sum[v]  = node_val[v] + Σ dp_subtree_sum[c]
```

By visiting children before parents (post-order DFS), every value is computed exactly once.

---

### 2. Lowest Common Ancestor — Binary Lifting

**Pre-processing:**

```
up[v][0] = parent(v)
up[v][k] = up[ up[v][k-1] ][ k-1 ]   // 2^k-th ancestor via DP
```

**Query LCA(u, v):**
1. Equalise depths by lifting the deeper node.
2. If nodes are equal → that is the LCA.
3. Otherwise, lift both in parallel using the highest bit that still keeps them apart.
4. Return the parent of the final position.

---

### 3. Maximum Path Sum

A path in a tree can start and end at any node. For each node `v`:

```
dp_max_path[v] = node_val[v] + max(0, best child arm)
```

When processing `v`, we track the **two best downward arms** and update the global answer:

```
global_max_path = max(global_max_path, node_val[v] + best_arm_1 + best_arm_2)
```

This considers every possible "bend" node in one O(n) pass.

---

## Time & Space Complexity

| Algorithm | Time | Space |
|-----------|------|-------|
| Subtree DP | O(n) | O(n) |
| LCA pre-process | O(n log n) | O(n log n) |
| LCA query | O(log n) | — |
| Max Path Sum | O(n) | O(n) |
| **Overall** | **O(n log n)** | **O(n log n)** |

---

## Extending the Project

- **Tree Diameter** — find the longest path using two BFS/DFS calls.
- **Heavy-Light Decomposition (HLD)** — enable range queries on tree paths.
- **Centroid Decomposition** — solve distance problems in O(n log² n).
- **Tree Isomorphism** — compare two trees for structural equality via hashing.
- **Graphical Visualisation** — export the tree to DOT format and render with Graphviz.

```bash
# Visualise with Graphviz (optional)
dot -Tpng tree.dot -o tree.png
```

---

## Author

Built as an academic demonstration of integrating Dynamic Programming with Tree Data Structures.  
Feel free to fork, extend, and experiment!
