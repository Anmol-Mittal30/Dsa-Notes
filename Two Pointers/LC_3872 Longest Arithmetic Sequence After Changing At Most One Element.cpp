/*
- Find existing arithmetic subarrays and check whether they can be extended by changing one adjacent element.
- Consider changing each middle element to merge two arithmetic subarrays.
- Calculate the required common difference using (nums[i+1] - nums[i-1])/2.
- Skip odd gaps because the replacement must be an integer.
- Skip elements already following the required common difference to avoid redundant traversal.
- Maintain the maximum possible arithmetic subarray length.
*/

class Solution
{
public:
    // TC -> O(n), SC -> O(1)
    int longestArithmetic(vector<int> &nums)
    {
        int n = nums.size();
        int ans = 3, len = 2;

        // Case 1: Extend an existing AP by one element
        for (int i = 2; i < n; i++)
        {
            if (nums[i] - nums[i - 1] == nums[i - 1] - nums[i - 2])
                len++;
            else
                len = 2;

            ans = max(ans, min(n, len + 1));
        }

        // Case 2: Merge two APs by changing one element
        for (int i = 1; i + 1 < n; i++)
        {
            int gap = nums[i + 1] - nums[i - 1];

            if (gap % 2 != 0)
                continue;
            int d = gap / 2;

            if (nums[i] - nums[i - 1] == d)
                continue;

            int left = 1, j = i - 1;
            while (j >= 1 && nums[j] - nums[j - 1] == d)
                j--, left++;

            int right = 1;
            j = i + 1;

            while (j + 1 < n && nums[j + 1] - nums[j] == d)
                j++, right++;

            ans = max(ans, left + right + 1);
        }
        return ans;
    }
};
