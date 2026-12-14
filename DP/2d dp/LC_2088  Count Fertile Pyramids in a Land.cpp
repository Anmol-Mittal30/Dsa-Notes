/*
# 2088. Count Fertile Pyramids in a Land

## Topics
- Dynamic Programming
- Array
- Matrix
- In-place DP

## Approach: Space-Optimized Dynamic Programming

The main idea is to calculate the maximum possible height of an inverse pyramid ending at each fertile cell using previously computed values.

- Traverse the matrix from top to bottom.
- Check whether the current cell and the cell directly above it are fertile.
- Calculate the maximum pyramid height using the minimum height of the upper-left and upper-right cells.
- If a pyramid of height `h` exists, it contributes `h - 1` valid pyramids.
- Reverse the matrix vertically and repeat the same process to count pyramids in the opposite direction.
- Return the sum of both counts.

## DP Transition

`grid[i][j] = 1 + min(grid[i-1][j-1], grid[i-1][j+1])`

This transition is applicable when both the current cell and the cell directly above it are fertile.

## Complexity Analysis

- **Time Complexity:** O(m × n)
- **Auxiliary Space Complexity:** O(1)

The solution optimizes space by modifying the original matrix instead of maintaining a separate DP table.

## Key Learnings

- Applying dynamic programming to geometric patterns in a matrix.
- Counting multiple pyramids using their maximum possible height.
- Reusing the same algorithm for opposite orientations through matrix reversal.
- Reducing auxiliary space complexity using in-place DP.
*/

class Solution
{
public:
    //  TC -> O(m * n + m) , SC-> O(1)
    int countInversePyramid(vector<vector<int>> grid)
    {
        int m = grid.size();
        int n = grid[0].size();
        int total = 0;
        for (int i = 1; i < m; i++)
        {
            for (int j = 1; j < n - 1; j++)
            {
                if (grid[i][j] && grid[i - 1][j])
                { // that one and above one will be fertile
                    grid[i][j] = 1 + min(grid[i - 1][j - 1], grid[i - 1][j + 1]);
                    total += (grid[i][j] - 1); // h-1 pyramid if h height pyramid possible
                }
            }
        }
        return total;
    }
    int countPyramids(vector<vector<int>> &grid)
    {
        int ans = countInversePyramid(grid);
        reverse(begin(grid), end(grid));
        ans += countInversePyramid(grid);

        return ans;
    }
};