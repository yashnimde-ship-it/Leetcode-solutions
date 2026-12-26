class Solution {
public:
    vector<int> toggleLightBulbs(vector<int>& bulbs) {
        bool on[101] = {};                   // on[k] is true if bulb k is lit; all off at start
        for (int b : bulbs) on[b] = !on[b];  // flip bulb b
        vector<int> ans;
        for (int k = 1; k <= 100; k++)       // walk bulbs in order, so the answer comes out sorted
            if (on[k]) ans.push_back(k);
        return ans;
    }
};
