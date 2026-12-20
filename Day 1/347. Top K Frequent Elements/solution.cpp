class Solution {
public:
    vector<int> topKFrequent(vector<int>& nums, int k) {
        unordered_map<int, int> freq;
        freq.reserve(nums.size() * 2);
        for (int x : nums) freq[x]++;
        int n = nums.size();
        vector<vector<int>> buckets(n + 1);
        for (auto& [num, count] : freq) buckets[count].push_back(num);
        vector<int> result;
        result.reserve(k);
        for (int c = n; c >= 1; c--) {
            for (int num : buckets[c]) {
                result.push_back(num);
                if ((int)result.size() == k) return result;
            }
        }
        return result;
    }
};
