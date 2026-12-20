class Solution {
public:
    vector<vector<string>> groupAnagrams(vector<string>& strs) {
        unordered_map<string, int> groupOf;     // letter-count key -> index in result
        groupOf.reserve(strs.size());
        vector<vector<string>> result;
        for (string& word : strs) {
            string key(26, 0);                  // 26 letter counts as the key
            for (char c : word) key[c - 'a']++;
            auto [it, isNew] = groupOf.try_emplace(move(key), (int)result.size());
            if (isNew) result.emplace_back();   // first word with this key: new group
            result[it->second].push_back(move(word));  // move, no copy
        }
        return result;
    }
};
