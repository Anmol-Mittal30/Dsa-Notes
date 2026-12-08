class Solution {
public:
    // TC ->O(n)  , SC-> O(1)
    typedef long long ll;
    int minimumAverageDifference(vector<int>& nums) {
        int n = nums.size();
        ll rs = accumulate(begin(nums) , end(nums) , 0LL);
        ll ls = 0;
        int idx = -1;
        int ans = INT_MAX;
        
        for(int i = 0 ; i < n ; i++){
            ls+=nums[i];
            rs-=nums[i];
            int left = i+1;
            int right= n-1-i;
            ll leftAvg = ls/left;
            ll rightAvg= (i == n-1) ? 0 : rs/right;
            int curr = abs(leftAvg - rightAvg);
            if(ans > curr){
                ans = curr;
                idx = i;
            }
        }   
        return idx ;
    }
};