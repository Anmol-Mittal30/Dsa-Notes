class Solution
{
public:
    bool canAliceWin(int n)
    {
        int a = 10;
        bool f = false;
        while (n > 0)
        {
            n -= a;
            a -= 1;
            if (n >= 0)
                f = !f;
        }
        return f;
    }
};