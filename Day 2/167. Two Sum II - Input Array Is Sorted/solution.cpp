class Solution {
public:
    vector<int> twoSum(vector<int>& numbers, int target) {
        int left = 0, right = (int)numbers.size() - 1;  // smallest and largest
        while (left < right) {
            int sum = numbers[left] + numbers[right];
            if (sum == target) return {left + 1, right + 1};  // 1-indexed answer
            if (sum < target) left++;   // need a bigger sum: move left up
            else right--;               // need a smaller sum: move right down
        }
        return {};  // never reached: exactly one answer is guaranteed
    }
};
