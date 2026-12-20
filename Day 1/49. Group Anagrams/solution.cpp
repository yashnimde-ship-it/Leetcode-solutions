class Solution {
public:
    vector<vector<string>> groupAnagrams(vector<string>& strs) {
        unordered_map<string, vector<string>> groups;   // sorted word -> its group
        for (const string& word : strs) {
            string key = word;
            sort(key.begin(), key.end());               // anagrams share this key
            groups[key].push_back(word);
        }
        vector<vector<string>> result;
        for (auto& [key, words] : groups) {
            result.push_back(words);                    // one list per group
        }
        return result;
    }
};
