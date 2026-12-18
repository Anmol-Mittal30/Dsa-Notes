/*
# 3500. Minimum Cost to Divide Array Into Subarrays

**Difficulty:** Hard
**Topics:** Dynamic Programming, Prefix Sum, Memoization, Tabulation

[LeetCode Problem Link](https://leetcode.com/problems/minimum-cost-to-divide-array-into-subarrays/)

## Approach 1: Top-Down DP (Recursion + Memoization)

- Calculate prefix sums of both `nums` and `cost` to perform range sum queries in O(1) time.
- Define `solve(l)` as the minimum cost required to partition the remaining array starting from index `l`.
- Explore every possible ending index `r` for the current subarray.
- Distribute the contribution of `k` across the remaining cost sum to eliminate the need to track the subarray number separately.
- Recursively calculate the minimum cost for the remaining elements.
- Store computed results using memoization to avoid repeated calculations.

### Complexity Analysis

- **Time Complexity:** O(n²) — There are n unique DP states, and each state explores at most n possible partitions.
- **Space Complexity:** O(n) — Required for prefix sum arrays, memoization and recursion stack.

## Approach 2: Bottom-Up DP (Tabulation)

- Precompute prefix sums of `nums` and `cost`.
- Define `dp[l]` as the minimum cost required to partition the array from index `l` to `n-1`.
- Initialize `dp[n] = 0`, representing an empty remaining array.
- Traverse the array from right to left.
- For every starting index `l`, explore all possible ending indices `r`.
- Calculate the current subarray cost using:

  `currCost = prefixNums[r] * subarrayCostSum + k * remainingCostSum`

- Update the minimum cost using:

  `dp[l] = min(dp[l], currCost + dp[r+1])`

- Return `dp[0]` as the final answer.

### Complexity Analysis

- **Time Complexity:** O(n²) — Every possible subarray boundary is explored once through nested loops.
- **Space Complexity:** O(n) — Required for two prefix sum arrays and the DP array.

## Key Optimization

Instead of maintaining the subarray number as an additional DP state, redistribute the contribution of `k` across suffix cost sums.

For three subarrays with cost sums C1, C2 and C3:

`k*C1 + 2*k*C2 + 3*k*C3`

can be rewritten as:

`k*(C1+C2+C3) + k*(C2+C3) + k*C3`

This mathematical transformation reduces the DP state from two dimensions to one dimension.

## Approach Comparison

| Approach | Time Complexity | Space Complexity |
|---|---|---|
| Top-Down DP | O(n²) | O(n) |
| Bottom-Up DP | O(n²) | O(n) |

Both approaches have the same asymptotic complexity. However, the bottom-up approach avoids recursion overhead and eliminates the risk of recursion-related stack overflow.
*/



//  Top Down Code
class Solution
{
public:
    //  TC -> O(n^2) , SC-> O(n)
    int n;
    typedef long long ll;
    vector<ll> prefixNums;
    vector<ll> prefixCost;
    ll memo[1001];
    ll solve(int l, int k)
    {
        if (l == n)
            return 0;
        if (memo[l] != -1)
            return memo[l];
        ll best = LLONG_MAX;
        ll costBeforeStart_L = (l > 0) ? prefixCost[l - 1] : 0;
        ll remainingCostSum = prefixCost[n - 1] - costBeforeStart_L; // sum of [l...n-1]

        for (int r = l; r < n; r++)
        {
            ll subarrayCostSum = prefixCost[r] - costBeforeStart_L; // [l....r] tk ka sum
            // whole sum = X + Y
            ll currSubarrayCost = (prefixNums[r] * subarrayCostSum) + (k * remainingCostSum);
            best = min(best, currSubarrayCost + solve(r + 1, k));
        }
        return memo[l] = best;
    }
    long long minimumCost(vector<int> &nums, vector<int> &cost, int k)
    {
        n = nums.size();
        prefixNums.assign(n, 0);
        prefixCost.assign(n, 0);
        prefixNums[0] = nums[0];
        prefixCost[0] = cost[0];
        for (int i = 1; i < n; i++)
        {
            prefixNums[i] = prefixNums[i - 1] + nums[i];
            prefixCost[i] = prefixCost[i - 1] + cost[i];
        }

        memset(memo, -1, sizeof(memo));
        ll ans = solve(0, k);
        return ans;
    }
};

-- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- --Bottom Up Code-- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- --

                                                class Solution
{
public:
    //  TC -> O(n^2) , SC-> O(n)
    int n;
    typedef long long ll;
    vector<ll> prefixNums;
    vector<ll> prefixCost;

    //  Bottom Up Approach
    long long minimumCost(vector<int> &nums, vector<int> &cost, int k)
    {
        n = nums.size();
        prefixNums.assign(n, 0);
        prefixCost.assign(n, 0);
        prefixNums[0] = nums[0];
        prefixCost[0] = cost[0];
        for (int i = 1; i < n; i++)
        {
            prefixNums[i] = prefixNums[i - 1] + nums[i];
            prefixCost[i] = prefixCost[i - 1] + cost[i];
        }

        vector<ll> dp(n + 1, -1);
        dp[n] = 0;
        for (int l = n - 1; l >= 0; l--)
        {
            ll best = LLONG_MAX;
            ll costBeforeStart_L = (l > 0) ? prefixCost[l - 1] : 0;
            ll remainingCostSum = prefixCost[n - 1] - costBeforeStart_L; // sum of [l...n-1]

            for (int r = l; r < n; r++)
            {
                ll subarrayCostSum = prefixCost[r] - costBeforeStart_L; // [l....r] tk ka sum
                // whole sum = X + Y
                ll currSubarrayCost = (prefixNums[r] * subarrayCostSum) + (k * remainingCostSum);
                best = min(best, currSubarrayCost + dp[r + 1]);
            }
            dp[l] = best;
        }
        return dp[0];
    }
};