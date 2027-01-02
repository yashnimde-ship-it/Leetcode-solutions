class Solution {
public:
    int secondHighest(const string& s) {
        int first = -1, second = -1;                  // largest and second largest digit so far
        for (char c : s) {
            if (c < '0' || c > '9') continue;         // letters don't count
            int d = c - '0';                          // turn '7' into 7
            if (d > first) {                          // new largest: old largest drops to second
                second = first;
                first = d;
            } else if (d < first && d > second) {     // strictly between them: new second
                second = d;
            }
        }
        return second;                                // still -1 if there was no second digit
    }
};
