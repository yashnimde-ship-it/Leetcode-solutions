class Solution {
public:
    bool containsDuplicate(vector<int>& nums) {
        sort(nums.begin(), nums.end());         // equal numbers end up side by side
        for (size_t i = 1; i < nums.size(); i++) {
            if (nums[i] == nums[i - 1]) {       // same as the one before it
                return true;
            }
        }
        return false;
    }
};
