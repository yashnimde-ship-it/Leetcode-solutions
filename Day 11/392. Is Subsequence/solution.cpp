class Solution {
public:
    bool isSubsequence(const string& s, const string& t) {
        size_t n = s.size(), i = 0;             // i = how many letters of s we have matched
        if (n == 0) return true;                // the empty string is in every string
        for (char c : t)                        // read t once, left to right
            if (c == s[i] && ++i == n)          // matched the next letter of s; was it the last?
                return true;                    // stop early: all of s found in order
        return false;                           // t ran out before s was fully matched
    }
};
