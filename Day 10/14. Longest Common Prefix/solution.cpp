class Solution {
public:
    string longestCommonPrefix(vector<string>& strs) {
        const string& first = strs[0];                 // the prefix can't be longer than any word
        for (int i = 0; i < (int)first.size(); ++i) {  // check column i of every word
            char c = first[i];
            for (int j = 1; j < (int)strs.size(); ++j)
                if (i == (int)strs[j].size() || strs[j][i] != c)
                    return first.substr(0, i);         // word j ran out or differs: stop here
        }
        return first;                                  // the whole first word is shared
    }
};
