class Solution {
public:
    bool canConstruct(const string& ransomNote, const string& magazine) {
        if (ransomNote.size() > magazine.size()) return false;   // not enough letters at all
        int count[26] = {};                                      // one box per letter a..z
        for (char c : magazine) count[c - 'a']++;                // stock the letters we have
        for (char c : ransomNote)
            if (--count[c - 'a'] < 0) return false;              // used a letter we don't have
        return true;
    }
};
