class Solution {
public:
    int findCenter(vector<vector<int>>& edges) {
        int a = edges[0][0];                   // the center is in every edge, so it is in the first two
        return (a == edges[1][0] || a == edges[1][1]) ? a : edges[0][1];
    }
};
