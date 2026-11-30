class Cashier
{
public:
    int c, k, d;
    vector<int> mp;

    Cashier(int n, int discount, vector<int> &products, vector<int> &prices)
    {
        c = 0;
        k = n;
        d = discount;
        mp.resize(201);
        for (int i = 0; i < products.size(); i++)
            mp[products[i]] = prices[i];
    }

    double getBill(vector<int> product, vector<int> amount)
    {
        double x = 0;
        c = (c + 1) % k;
        for (int i = 0; i < product.size(); i++)
        {
            x += (mp[product[i]] * amount[i]);
        }

        if (c == 0)
            x = (x * 0.01 * (100 - d));
        return x;
    }
};

/**
 * Your Cashier object will be instantiated and called as such:
 * Cashier* obj = new Cashier(n, discount, products, prices);
 * double param_1 = obj->getBill(product,amount);
 */