class Solution {
public:
    int removeDuplicates(vector<int>& nums) {
        int write = 1;                                   // nums[0] is always kept
        for (int i = 1; i < (int)nums.size(); i++) {
            if (nums[i] != nums[write - 1])              // new value: not equal to the last kept one
                nums[write++] = nums[i];                 // keep it, then move the writer
        }
        return write;                                    // number of unique values
    }
};
