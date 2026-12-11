/*
# 3983. Subsequence After One Replacement

##Approach : Greedy + Prefix and Suffix Matching

             -
             Traverse both strings from left to right using two pointers to store the earliest available index in `t` after matching each prefix of `s`.- Traverse both strings from right to left to store the latest available index in `t` before matching each suffix of `s`.- Iterate over every index `i` in `s` and consider it as a potential replacement position.- Calculate `leftFree` and `rightFree` using the previously computed prefix and suffix arrays.- If `leftFree <=
    rightFree`,
    there is at least one available character in `t` that can replace `s[i]` while maintaining the subsequence order.- Return `true` if any valid replacement position exists; otherwise, return `false`.

## Complexity Analysis

- **Time Complexity:** O(n + m), as both strings are traversed a constant number of times.
- **Space Complexity:** O(n), for storing the prefix and suffix matching arrays.

Where `n` is the length of `s` and `m` is the length of `t`.

## Topics

`String` `Two Pointers` `Greedy` `Prefix and Suffix Matching`

## Problem Link

[LeetCode 3983 - Subsequence After One Replacement](https://leetcode.com/problems/subsequence-after-one-replacement/)
 */

class Solution
{
public:
    //  TC -> O(n + m) , SC -> O(n)
    bool canMakeSubsequence(string s, string t)
    {
        int n = s.size();
        int m = t.size();
        vector<int> leftFreeIdx(n, 1e5 + 1);
        int j = 0;
        for (int i = 0; i < n; i++)
        {
            while (j < m && s[i] != t[j])
                j++;
            if (j == m)
                break;
            leftFreeIdx[i] = j + 1;
            j++;
        }

        vector<int> rightFreeIdx(n, -1);
        j = m - 1;
        for (int i = n - 1; i >= 0; i--)
        {
            while (j >= 0 && s[i] != t[j])
                j--;
            if (j == -1)
                break;
            rightFreeIdx[i] = j - 1;
            j--;
        }

        for (int i = 0; i < n; i++)
        {
            int leftFree = (i - 1 >= 0) ? leftFreeIdx[i - 1] : 0;
            int rightFree = (i <= n - 2) ? rightFreeIdx[i + 1] : m - 1;

            if (leftFree <= rightFree)
                return true;
        }
        return false;
    }
};