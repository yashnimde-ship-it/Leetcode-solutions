class Solution {
public:
    vector<int> topKFrequent(vector<int>& nums, int k) {
        unordered_map<int, int> freq;                   // number -> how many times
        for (int x : nums) {
            freq[x]++;
        }
        int n = nums.size();
        vector<vector<int>> buckets(n + 1);             // buckets[c] = numbers seen c times
        for (auto& [num, count] : freq) {
            buckets[count].push_back(num);
        }
        vector<int> result;
        for (int c = n; c >= 1 && (int)result.size() < k; c--) {
            for (int num : buckets[c]) {                // most frequent first
                result.push_back(num);
                if ((int)result.size() == k) {
                    break;
                }
            }
        }
        return result;
    }
};
