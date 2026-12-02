//  TC -> O(nlogn + M* alpha(n)) , SC-> 


class Solution
{
public:
    vector<int> prnt;
    vector<int> rank;
    int n;
    int find(int x)
    {
        if (x == prnt[x])
            return x;
        return prnt[x] = find(prnt[x]);
    }
    void Union(int x, int y)
    {
        x = find(x);
        y = find(y);
        if (x == y)
            return;
        if (rank[x] < rank[y])
            prnt[x] = y;
        else if (rank[y] < rank[x])
            prnt[y] = x;
        else
            prnt[y] = x, rank[x]++;
    }
    string smallestStringWithSwaps(string s, vector<vector<int>> &pairs)
    {
        n = s.size();
        prnt.resize(n);
        rank.resize(n, 1);
        for (int i = 0; i < n; i++)
            prnt[i] = i;

        for (auto &i : pairs)
            Union(i[0], i[1]);

        unordered_map<int, vector<int>> mp; // prnt -> children of that prnt of each grp
        for (int i = 0; i < n; i++)
        {
            int papa = find(i);
            mp[papa].push_back(i);
        }

        for (auto &[root, child] : mp)
        {
            string chars;
            for (auto &idx : child)
                chars += s[idx];
            sort(begin(chars), end(chars));

            for (int i = 0; i < child.size(); i++)
            {
                int idx = child[i];
                s[idx] = chars[i];
            }
        }
        return s;
    }
};