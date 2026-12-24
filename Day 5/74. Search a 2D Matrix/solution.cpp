class Solution {
public:
    bool searchMatrix(vector<vector<int>>& matrix, int target) {
        const int m = matrix.size(), n = matrix[0].size();
        int lo = 0, hi = m * n - 1;              // pretend the matrix is one sorted list of m*n numbers
        while (lo <= hi) {
            int mid = lo + (hi - lo) / 2;
            int v = matrix[mid / n][mid % n];    // list position -> (row, column)
            if (v == target) return true;
            if (v < target) lo = mid + 1;        // target is to the right
            else hi = mid - 1;                   // target is to the left
        }
        return false;
    }
};
