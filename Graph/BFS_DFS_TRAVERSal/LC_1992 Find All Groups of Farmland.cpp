/*
# 1992. Find All Groups of Farmland

**Difficulty:** Medium
**Topics:** Array, DFS, Matrix, Flood Fill

## Approach – Depth First Search (DFS)

- Traverse the matrix row by row.
- Whenever an unvisited farmland cell (`1`) is encountered, consider it the top-left corner of a new farmland group.
- Perform DFS in all four directions to explore the connected farmland cells.
- Maintain the maximum row and column indices to determine the bottom-right corner.
- Mark visited cells as `0` to avoid processing them again.
- Store the coordinates `{r1, c1, r2, c2}` in the result vector.
- Return all identified farmland groups.

## Complexity Analysis

- **Time Complexity:** O(m × n), since each cell is visited at most once by DFS, and the matrix is traversed once.
- **Space Complexity:** O(m × n), due to the recursive call stack in the worst case, excluding the output vector.

Here, `m` and `n` represent the number of rows and columns, respectively.

## Key Observations

- Every farmland group is rectangular.
- Row-wise traversal guarantees that the first encountered cell is the top-left corner.
- DFS eliminates the need for an additional visited matrix by modifying the input directly.

## Problem Link

https://leetcode.com/problems/find-all-groups-of-farmland/
*/

class Solution
{
public:
    //  TC = SC -> O(m * n)  by using dfs
    int m, n;
    vector<vector<int>> ans;
    vector<vector<int>> direction = {{-1, 0}, {0, 1}, {1, 0}, {0, -1}};
    void dfs(int i, int j, int &r2, int &c2, vector<vector<int>> &land)
    {
        if (i < 0 || j < 0 || i >= m || j >= n || land[i][j] == 0)
            return;

        r2 = max(r2, i);
        c2 = max(c2, j);
        land[i][j] = 0;

        dfs(i + 1, j, r2, c2, land);
        dfs(i, j + 1, r2, c2, land);
        dfs(i - 1, j, r2, c2, land);
        dfs(i, j - 1, r2, c2, land);
    }
    vector<vector<int>> findFarmland(vector<vector<int>> &land)
    {
        m = land.size();
        n = land[0].size();
        for (int i = 0; i < m; i++)
        {
            for (int j = 0; j < n; j++)
            {
                if (land[i][j] == 1)
                {
                    int r1 = i;
                    int c1 = j;
                    int r2 = -1;
                    int c2 = -1;
                    dfs(i, j, r2, c2, land);
                    ans.push_back({r1, c1, r2, c2});
                }
            }
        }
        return ans;
    }
};