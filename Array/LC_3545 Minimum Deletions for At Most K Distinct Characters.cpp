//  TC -> O(26log26) , SC-> O(26) using 

class Solution {
public:
    int minDeletion(string s, int k) {
        vector<int>a(26 , 0);
        int n = s.size();
        for(auto i : s)a[i-'a']++;
        int cnt = 0;
        for(auto i : a){
            if(i > 0) cnt++;
        }
         
         if(cnt <= k) return 0 ;
         int req = cnt - k;
         sort(begin(a) , end(a));
         int ans = 0;
         for(int i = 0 ; i < 26; i++) {
            if(a[i] == 0) continue;
            else ans+=a[i] , req--;

            if(req == 0) break;

         }
         return ans;

         

    }
};