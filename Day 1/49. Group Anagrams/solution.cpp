class Solution {
public:
    vector<vector<string>> groupAnagrams(vector<string>& strs) {
        unordered_map<string, vector<string>> groups;
        groups.reserve(strs.size() * 2);
        for (string& word : strs) {
            string key(26, 0);                  // 26 letter counts as the key
            for (char c : word) key[c - 'a']++;
            groups[key].push_back(move(word));  // move, no copy
        }
        vector<vector<string>> result;
        result.reserve(groups.size());
        for (auto& [key, words] : groups) {
            result.push_back(move(words));
        }
        return result;
    }
};
