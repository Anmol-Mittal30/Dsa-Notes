class Solution
{
public:
    //  TC -> O(min(m,n))
    bool isPrefixString(string s, vector<string> &words)
    {
        int n = s.size();
        int i = 0;
        for (auto k : words)
        {
            for (auto ch : k)
            {
                if (i < n && s[i] == ch)
                    i++;
                else
                    return false;
            }
            if (i == n)
                return true;
        }
        return false;
    }
};