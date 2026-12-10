class Solution {
public:
    //   TC -> O(n) , SC-> O(n)
    vector<int> arrayChange(vector<int>& nums, vector<vector<int>>& operations) {
        unordered_map<int , int>mp;
        for(int i = 0 ; i < nums.size(); i++)mp[nums[i]] = i;
        
        for(auto &i : operations){
           int num = i[0];
           int idx = mp[num];
           nums[idx] = i[1];
           mp[i[1]] = idx;
        }
        return nums;
    }
};