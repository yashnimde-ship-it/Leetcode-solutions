class Solution {
public:
    vector<int> topKFrequent(vector<int>& nums, int k) {
        unordered_map<int, int> freq;                   // number -> how many times
        for (int x : nums) freq[x]++;
        vector<pair<int, int>> items;                   // (count, number)
        items.reserve(freq.size());
        for (auto& [num, count] : freq) items.push_back({count, num});
        nth_element(items.begin(), items.begin() + (k - 1), items.end(),
                    greater<>());                       // top k counts move to the front
        vector<int> result(k);
        for (int i = 0; i < k; i++) result[i] = items[i].second;
        return result;
    }
};
