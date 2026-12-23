class Solution {
public:
    int maxArea(vector<int>& height) {
        int l = 0, r = (int)height.size() - 1; // widest container first
        int best = 0;
        while (l < r) {
            int h = min(height[l], height[r]); // water level = shorter wall
            best = max(best, h * (r - l));     // area = level * width
            while (l < r && height[l] <= h) l++; // skip walls that can't beat h
            while (l < r && height[r] <= h) r--;
        }
        return best;
    }
};
