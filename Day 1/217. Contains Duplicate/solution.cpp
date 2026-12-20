class Solution {
public:
    bool containsDuplicate(vector<int>& nums) {
        unordered_set<int> seen;            // numbers we have already met
        for (int x : nums) {
            if (seen.contains(x)) {         // met this number before
                return true;
            }
            seen.insert(x);                 // remember it for later
        }
        return false;                       // every number was unique
    }
};
