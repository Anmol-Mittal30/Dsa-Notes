/*
- Identify consecutive maximal non-decreasing subarrays using two pointers.
- Try extending each subarray by replacing one adjacent element.
- Check whether two consecutive subarrays can be merged by modifying either boundary element.
- Maintain the maximum achievable length throughout the traversal.
*/
class Solution
{
public:
    // TC: O(n), SC: O(1)
    int longestSubarray(vector<int> &nums)
    {
        int n = nums.size();
        int i = 0, prevSubLen = 0;
        int ans = 1;

        while (i < n)
        {
            int j = i;

            // Find maximal non-decreasing subarray
            while (j + 1 < n && nums[j] <= nums[j + 1])
                j++;

            int len = j - i + 1;

            // Case 1: Extend subarray by one element
            ans = max(ans, min(n, len + 1));

            // Case 2: Merge adjacent subarrays
            if (i >= 2)
            {
                // Replace last element of previous subarray
                bool changeLeft = nums[i - 2] <= nums[i];

                // Replace first element of current subarray
                bool changeCurr = (i + 1 < n) &&
                                  (nums[i - 1] <= nums[i + 1]);

                if (changeLeft || changeCurr)
                    ans = max(ans, prevSubLen + len);
            }

            prevSubLen = len;
            i = j + 1;
        }
        return ans;
    }
};