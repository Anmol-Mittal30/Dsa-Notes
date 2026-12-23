// LeetCode 2262 - Total Appeal of A String
// Difficulty: Hard
// Approach: Contribution Technique + Last Occurrence
// Time Complexity: O(n)
// Space Complexity: O(26) = O(1)

// Approach
/*
# 2262. Total Appeal of A String

**Difficulty:** Hard

**Problem Link:** https://leetcode.com/problems/total-appeal-of-a-string/

## Approach - Contribution Technique

The appeal of a string is the number of distinct characters
present in it.

Instead of generating all possible substrings, we calculate
the individual contribution of each character to the total
appeal.

### Intuition

For every character at index `i`, calculate the number of
substrings in which it is the first occurrence of that
character.

- `last[ch]` stores the previous occurrence of the character.
- `i - last[ch]` represents the number of valid starting positions.
- `n - i` represents the number of valid ending positions.

Therefore, the contribution of each character is:

Contribution = (i - last[ch]) * (n - i)

### Algorithm

1. Initialize a last occurrence array of size 26 with -1.
2. Traverse the string from left to right.
3. Calculate the contribution of the current character.
4. Add its contribution to the final answer.
5. Update the last occurrence of the current character.
6. Return the total appeal.

### Dry Run

Input: s = "abbca"

| Index | Character | Previous Index | Contribution | Total |
|-------|-----------|----------------|--------------|-------|
| 0     | a         | -1             | 1 × 5 = 5    | 5     |
| 1     | b         | -1             | 2 × 4 = 8    | 13    |
| 2     | b         | 1              | 1 × 3 = 3    | 16    |
| 3     | c         | -1             | 4 × 2 = 8    | 24    |
| 4     | a         | 0              | 4 × 1 = 4    | 28    |

Output: 28

## Complexity Analysis

- Time Complexity: O(n)
  - We traverse the string exactly once.
  - Each character requires constant-time operations.

- Space Complexity: O(26) = O(1)
  - A fixed-size array stores the last occurrence
    of each lowercase English character.

## Concepts Used

- String
- Contribution Technique
- Last Occurrence Tracking
- Combinatorics
- Counting

*/
class Solution
{
public:
    typedef long long ll;

    long long appealSum(string s)
    {
        int n = s.size();
        vector<int> last(26, -1);
        ll ans = 0;

        for (int i = 0; i < n; i++)
        {
            int ch = s[i] - 'a';

            // Calculate contribution of current character
            ans += 1LL * (i - last[ch]) * (n - i);

            // Update last occurrence
            last[ch] = i;
        }

        return ans;
    }
};