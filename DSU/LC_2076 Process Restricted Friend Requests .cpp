//  TC -> O(n + q*r * alpha(n)) , SC-> O(n)

class DSU{
    vector<int>parent;
    vector<int>rank;
public:
     DSU(int n){
        parent.resize(n);
        rank.resize(n , 1);
        for(int i = 0 ; i < n ; i++)parent[i] = i;
     }

     int find(int x){
        if(x == parent[x]) return x;
        return parent[x] = find(parent[x]);
     }
     void Union(int u , int v){
        int x = find(u);
        int y = find(v);
        if(x == y) return ;
        if(rank[x] < rank[y]) parent[x] = y;
   else if(rank[y] < rank[x]) parent[y] = x;
        else parent[x] = y , rank[y]++;
     }
};

class Solution {
public:
    vector<bool> friendRequests(int n, vector<vector<int>>& restrictions, vector<vector<int>>& requests) {
        DSU dsu(n);
        vector<bool>ans ;
        for(auto& req: requests){
            int u = req[0];
            int v = req[1];

            bool canBeFriend = true;
            int rootU = dsu.find(u);
            int rootV = dsu.find(v);

            if(rootU != rootV){
                for(auto& j : restrictions){
                    int rootX = dsu.find(j[0]);
                    int rootY = dsu.find(j[1]);
                    if((rootX == rootU && rootY == rootV) || (rootX == rootV && rootY == rootU)){
                        canBeFriend = false;
                        break;
                    }
                }
            }

            if(canBeFriend) dsu.Union(u , v);
            ans.push_back(canBeFriend);
        }
        return ans ;

    }
};