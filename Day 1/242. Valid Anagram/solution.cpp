class Solution {
public:
    bool isAnagram(const string& s, const string& t) {
        if (s.size() != t.size()) {         // different lengths can't match
            return false;
        }
        int count[26] = {0};                // one counter per letter a-z
        for (size_t i = 0; i < s.size(); i++) {
            count[s[i] - 'a']++;            // letter from s: add one
            count[t[i] - 'a']--;            // letter from t: take one away
        }
        for (int c : count) {
            if (c != 0) {                   // some letter didn't balance out
                return false;
            }
        }
        return true;
    }
};
