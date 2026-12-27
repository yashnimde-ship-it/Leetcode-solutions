class Solution {
public:
    int majorityElement(vector<int>& nums) {
        int candidate = 0, count = 0;   // Boyer-Moore voting: current leader and its lead
        for (int x : nums) {
            if (count == 0) candidate = x;  // no leader left, so x takes over
            count += (x == candidate) ? 1 : -1;  // same as leader: +1, different: they cancel
        }
        return candidate;  // the majority always survives the cancelling
    }
};
