/*
# 2104. Sum of Subarray Ranges

**Difficulty:** Medium

**Topics:** Array, Stack, Monotonic Stack, Contribution Technique

## Approach: Monotonic Stack + Contribution Technique

Instead of generating all possible subarrays, calculate the contribution of each element as a maximum and minimum across all subarrays.

The final answer is obtained by subtracting the sum of all subarray minimums from the sum of all subarray maximums.

### Algorithm

1. Find the Next Greater Left (NGL) for every element.
2. Find the Next Greater or Equal Right (NGR) for every element.
3. Find the Next Smaller Left (NSL) for every element.
4. Find the Next Smaller or Equal Right (NSR) for every element.
5. Calculate the contribution of each element as a maximum and minimum.
6. Return the difference between the total maximum and minimum contributions.

### Contribution Formula

For every element at index `i`:

- `left = i - previousBoundary`
- `right = nextBoundary - i`
- `contribution = left * right * nums[i]`

The product of left and right represents the number of subarrays in which the current element is selected as the maximum or minimum.

### Handling Duplicate Elements

Use strict comparison on one side and non-strict comparison on the other side to avoid double counting subarrays containing duplicate elements.

| Boundary | Stack Popping Condition |
|---|---|
| NGL | `<=` |
| NGR | `<` |
| NSL | `>=` |
| NSR | `>` |

### Complexity Analysis

- **Time Complexity:** O(n) — Four monotonic stack traversals and two contribution calculation loops. Each element is pushed and popped at most once per traversal.
- **Space Complexity:** O(n) — Auxiliary space used by boundary vectors and monotonic stacks.

### Key Concepts

- Monotonic Increasing Stack
- Monotonic Decreasing Stack
- Next Greater and Smaller Elements
- Contribution Technique
- Duplicate Handling
- Amortized Time Complexity

*/

class Solution
{
public:
    //  TC -> O(6*n) , SC-> O(n) using monotonic technique + cotnribution
    typedef long long ll;
    int n;
    vector<int> getNgl(vector<int> &nums)
    {
        vector<int> ngl(n);
        stack<int> st;
        for (int i = 0; i < n; i++)
        {
            while (!st.empty() && nums[st.top()] <= nums[i])
                st.pop();
            if (st.empty())
                ngl[i] = -1;
            else
                ngl[i] = st.top();
            st.push(i);
        }
        return ngl;
    }

    vector<int> getNgr(vector<int> &nums)
    {
        vector<int> ngr(n);
        stack<int> st;
        for (int i = n - 1; i >= 0; i--)
        {
            while (!st.empty() && nums[st.top()] < nums[i])
                st.pop();
            if (st.empty())
                ngr[i] = n;
            else
                ngr[i] = st.top();
            st.push(i);
        }
        return ngr;
    }
    vector<int> getNsl(vector<int> &nums)
    {
        vector<int> nsl(n);
        stack<int> st;
        for (int i = 0; i < n; i++)
        {
            while (!st.empty() && nums[st.top()] >= nums[i])
                st.pop();
            if (st.empty())
                nsl[i] = -1;
            else
                nsl[i] = st.top();
            st.push(i);
        }
        return nsl;
    }
    vector<int> getNsr(vector<int> &nums)
    {
        vector<int> nsr(n);
        stack<int> st;
        for (int i = n - 1; i >= 0; i--)
        {
            while (!st.empty() && nums[st.top()] > nums[i])
                st.pop();
            if (st.empty())
                nsr[i] = n;
            else
                nsr[i] = st.top();
            st.push(i);
        }
        return nsr;
    }

    ll sumSubarrayMax(vector<int> &nums)
    {
        vector<int> NGL = getNgl(nums);
        vector<int> NGR = getNgr(nums);
        ll sum = 0; // sum of all subarray with maximums
        for (int i = 0; i < n; i++)
        {
            int left = i - NGL[i];
            int right = NGR[i] - i;

            sum += 1LL * (left * right) * nums[i];
        }
        return sum;
    }

    ll sumSubarrayMin(vector<int> &nums)
    {
        vector<int> NSL = getNsl(nums);
        vector<int> NSR = getNsr(nums);
        ll sum = 0; // sum of all subarray with minimums
        for (int i = 0; i < n; i++)
        {
            int left = i - NSL[i];
            int right = NSR[i] - i;

            sum += 1LL * (left * right) * nums[i];
        }
        return sum;
    }

    long long subArrayRanges(vector<int> &nums)
    {
        n = nums.size();
        ll ans = sumSubarrayMax(nums) - sumSubarrayMin(nums);
        return ans;
    }
};