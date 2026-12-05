//  TC -> O(n) , SC-> O(1)

class Solution
{
public:
    string resultingString(string s)
    {
        string ans;
        for (auto i : s)
        {
            if (!ans.empty())
            {
                int d = abs(ans.back() - i);
                if (d == 1 || d == 25)
                {
                    ans.pop_back();
                    continue;
                }
            }
            ans.push_back(i);
        }
        return ans;
    }
};