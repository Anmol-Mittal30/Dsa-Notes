class Solution
{
public:
    //  TC -> O(logm + logA) , SC-> O(1) ; m = 2e9 range , A = max(a , b , c)
    typedef long long ll;
    ll ab, bc, ca, abc;
    ll countUgly(ll n, ll a, ll b, ll c)
    {
        ll total = n / a + n / b + n / c - n / ab - n / bc - n / ca + n / abc;
        return total;
    }
    int nthUglyNumber(int n, int a, int b, int c)
    {
        ab = lcm((ll)a, (ll)b);
        bc = lcm((ll)b, (ll)c);
        ca = lcm((ll)a, (ll)c);
        abc = lcm((ll)a, (ll)bc);
        ll s = 1;
        ll mx = n * min<ll>({a, b, c});
        ll e = min<ll>(mx, 2e9);
        ll ans = e;
        while (s <= e)
        {
            int mid = s + (e - s) / 2;
            if (countUgly(mid, a, b, c) >= n)
            {
                ans = mid;
                e = mid - 1;
            }
            else
                s = mid + 1;
        }
        return ans;
    }
};