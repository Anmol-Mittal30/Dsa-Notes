/*
# 2301. Match Substring After Replacement

**Difficulty:** Hard  
**Topics:** String, Hash Map, Hash Set, Enumeration  
**Problem Link:** [LeetCode 2301](https://leetcode.com/problems/match-substring-after-replacement/)

## Approach – Hashing and String Matching

- Store all allowed character replacements in an unordered map of unordered sets.
- Traverse every possible substring of `s` having the same length as `sub`.
- Compare characters at corresponding positions.
- A character is considered valid if both characters are equal or the required replacement exists in the mapping.
- If all characters match for any substring, return `true`.
- Otherwise, return `false`.

## Complexity Analysis

- **Time Complexity:** O(K + M × N)
- **Space Complexity:** O(K + 1)

Where:
- M = Length of string `s`.
- N = Length of string `sub`.
- K = Number of character replacement mappings.

Hashing allows efficient average O(1) lookup of valid character replacements.
*/

class Solution
{
public:
    //  TC -> O(m*n) , SC-> O(K) , k = no. of characters
    bool matchReplacement(string s, string sub, vector<vector<char>> &mappings)
    {
        int m = s.size();
        int n = sub.size();
        unordered_map<char, unordered_set<char>> mp; // char-> {}

        for (auto &i : mappings)
        {
            int a = i[0];
            int b = i[1];
            mp[a].insert(b);
        }

        for (int i = 0; i <= m - n; i++)
        {
            bool found = true;
            for (int j = 0; j < n; j++)
            {
                char c1 = s[i + j];
                char c2 = sub[j];
                if (c1 != c2 && !mp[c2].count(c1))
                {
                    found = false;
                    break;
                }
            }
            if (found)
                return true;
        }
        return false;
    }
};