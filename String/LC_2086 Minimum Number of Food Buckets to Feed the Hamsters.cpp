/*
Problem: 2086. Minimum Number of Food Buckets to Feed the Hamsters
Platform: LeetCode
Difficulty: Medium
Approach: Greedy

- Traverse the string from left to right.
- Prefer placing a bucket on the right of a hamster.
- Skip the next two positions as one bucket can feed two hamsters.
- If the right position is unavailable, place a bucket on the left.
- If neither position is available, return -1.

Time Complexity: O(n)
Space Complexity: O(1)

Problem Link: https://leetcode.com/problems/minimum-number-of-food-buckets-to-feed-the-hamsters/
*/
class Solution
{
public:
    //  TC -> O(n) , SC-> O(1)
    int minimumBuckets(string s)
    {
        int n = s.size();
        int cntFood = 0;
        int i = 0;
        while (i < n)
        {
            if (s[i] == 'H')
            {
                if (i + 1 < n && s[i + 1] == '.')
                    cntFood++, i += 3;
                else if (i - 1 >= 0 && s[i - 1] == '.')
                    cntFood++, i += 1;
                else
                    return -1;
            }
            else
                i += 1;
        }
        return cntFood;
    }
};