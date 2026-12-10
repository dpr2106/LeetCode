class Solution {
public:
    vector<int> arrayChange(vector<int>& nums, vector<vector<int>>& operations) {
        unordered_map<int, int> pos;
        pos.reserve(nums.size());
        
        for (int i = 0; i < (int)nums.size(); ++i) {
            pos[nums[i]] = i;
        }
        
        for (const auto& op : operations) {
            int oldVal = op[0], newVal = op[1];
            int idx = pos[oldVal];
            pos.erase(oldVal);
            
            nums[idx] = newVal;
            pos[newVal] = idx;
        }
        
        return nums;
    }
};