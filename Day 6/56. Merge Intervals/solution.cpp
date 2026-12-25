class Solution {
public:
    vector<vector<int>> merge(vector<vector<int>>& intervals) {
        sort(intervals.begin(), intervals.end(),
             [](const vector<int>& a, const vector<int>& b) { return a[0] < b[0]; });  // by start
        int w = 0;                                            // last merged interval
        for (int i = 1; i < (int)intervals.size(); i++) {
            if (intervals[i][0] <= intervals[w][1])           // overlaps: stretch the end
                intervals[w][1] = max(intervals[w][1], intervals[i][1]);
            else
                swap(intervals[++w], intervals[i]);           // gap: start a new merged interval
        }
        intervals.resize(w + 1);                              // drop the leftovers
        return move(intervals);                               // hand back without copying
    }
};
