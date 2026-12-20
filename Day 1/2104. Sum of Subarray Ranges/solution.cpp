class Solution {
public:
    long long subArrayRanges(vector<int>& nums) {
        int n = nums.size();
        vector<int> maxSt, minSt;               // stacks of indexes
        maxSt.reserve(n);
        minSt.reserve(n);
        long long total = 0;
        for (int i = 0; i <= n; i++) {          // i == n flushes both stacks
            // Max stack: pop everything smaller than nums[i]
            while (!maxSt.empty() && (i == n || nums[maxSt.back()] < nums[i])) {
                int j = maxSt.back();
                maxSt.pop_back();
                int left = maxSt.empty() ? -1 : maxSt.back();
                total += (long long)nums[j] * (j - left) * (i - j);   // j is max here
            }
            // Min stack: pop everything bigger than nums[i]
            while (!minSt.empty() && (i == n || nums[minSt.back()] > nums[i])) {
                int j = minSt.back();
                minSt.pop_back();
                int left = minSt.empty() ? -1 : minSt.back();
                total -= (long long)nums[j] * (j - left) * (i - j);   // j is min here
            }
            maxSt.push_back(i);
            minSt.push_back(i);
        }
        return total;
    }
};
