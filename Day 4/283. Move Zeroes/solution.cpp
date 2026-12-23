class Solution {
public:
    void moveZeroes(vector<int>& nums) {
        int write = 0;                               // next slot for a non-zero number
        for (int i = 0; i < (int)nums.size(); i++) {
            if (nums[i] != 0) {                      // found a number to keep
                if (i != write) swap(nums[i], nums[write]); // move it forward, zero goes back
                write++;                             // next keeper goes one slot later
            }
        }
    }
};
