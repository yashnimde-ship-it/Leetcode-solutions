class Solution {
public:
    bool containsDuplicate(vector<int>& nums) {
        unordered_set<int> seen;
        seen.reserve(nums.size() * 2);          // no rehashing while inserting
        for (int x : nums) {
            if (!seen.insert(x).second) {       // insert fails -> already seen
                return true;
            }
        }
        return false;
    }
};
