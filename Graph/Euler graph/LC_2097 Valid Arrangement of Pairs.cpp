/**
 # 2097. Valid Arrangement of Pairs

**Difficulty:** Hard
**Language:** C++
**Topics:** Graph Theory, Directed Graph, Eulerian Path, DFS, Stack, Hierholzer's Algorithm

## Problem Statement

Given a 2D integer array `pairs`, where `pairs[i] = [start_i, end_i]`, return any valid arrangement of pairs such that the ending element of every pair matches the starting element of the next pair.

A valid arrangement is guaranteed to exist.

## Intuition

Each pair `[u, v]` can be represented as a directed edge from vertex `u` to vertex `v`.

Since every pair must be used exactly once, the problem can be transformed into finding an Eulerian Path in a directed graph.

Hierholzer's Algorithm efficiently constructs an Eulerian Path by traversing every edge exactly once and adding vertices to the result during backtracking.

## Approach: Hierholzer's Algorithm (Iterative DFS)

1. Construct an adjacency list using a hash map.
2. Calculate the indegree and outdegree of every vertex.
3. Identify the starting vertex:
   - If `outdegree[node] - indegree[node] == 1`, select that node.
   - Otherwise, select the starting vertex of the first pair.
4. Perform iterative DFS using a stack.
5. If the current vertex has an unused outgoing edge, remove the edge and push its destination onto the stack.
6. If no outgoing edges remain, pop the vertex and append it to the Eulerian path.
7. Reverse the Eulerian path to obtain the correct traversal order.
8. Construct the final arrangement using consecutive vertices.

## Example

**Input:**

`pairs = [[5,1],[4,5],[11,9],[9,4]]`

**Eulerian Path:**

`11 → 9 → 4 → 5 → 1`

**Output:**

`[[11,9],[9,4],[4,5],[5,1]]`

## Complexity Analysis

- **Time Complexity:** O(V + E), which simplifies to O(N), where N is the number of pairs.
- **Space Complexity:** O(V + E), which simplifies to O(N).

Each edge is processed exactly once during DFS. Hash map operations take O(1) time on average.

## Key Takeaways

- Eulerian Path traverses every edge exactly once.
- Hierholzer's Algorithm efficiently finds Eulerian traversals.
- Unlike traditional DFS, this algorithm tracks visited edges rather than visited vertices.
- Iterative DFS avoids recursive call stack overflow.
- Vertices are added during backtracking, so the resulting path must be reversed.

## Problem Link

https://leetcode.com/problems/valid-arrangement-of-pairs/
**/

class Solution
{
public:
    //  TC -> O(V + E)  which simplifies to O(N), where N is the number of pairs
    //  SC -> O(V + E)
    vector<vector<int>> validArrangement(vector<vector<int>> &pairs)
    {
        // Adj list
        unordered_map<int, vector<int>> adj;
        // build indegree and outdegree
        unordered_map<int, int> indegree, outdegree;

        for (auto &p : pairs)
        {
            int u = p[0];
            int v = p[1];
            adj[u].push_back(v);
            outdegree[u]++;
            indegree[v]++;
        }

        // find start node of using (outdegree[x] - indegree[x] == 1) x is start point
        int startNode = pairs[0][0];
        for (auto &it : adj)
        {
            int node = it.first;
            if (outdegree[node] - indegree[node] == 1)
            {
                startNode = node;
                break;
            }
        }

        // finding euler path
        vector<int> Eulerpath;
        stack<int> st; // to perform dfs
        st.push(startNode);
        while (!st.empty())
        {
            int curr = st.top();
            if (!adj[curr].empty())
            {
                int ngbr = adj[curr].back();
                adj[curr].pop_back();
                st.push(ngbr);
            }
            else
            {
                Eulerpath.push_back(curr);
                st.pop();
            }
        }

        reverse(begin(Eulerpath), end(Eulerpath));
        int k = Eulerpath.size();

        vector<vector<int>> ans;
        for (int i = 0; i < k - 1; i++)
        {
            ans.push_back({Eulerpath[i], Eulerpath[i + 1]});
        }
        return ans;
    }
};