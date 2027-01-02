class Solution {
public:
    vector<int> plusOne(vector<int>& digits) {
        for (int i = (int)digits.size() - 1; i >= 0; i--) {
            if (digits[i] < 9) {                      // no carry needed
                digits[i]++;
                return move(digits);                  // hand the same vector back, no copy
            }
            digits[i] = 0;                            // 9 + 1 = 10: write 0, carry 1 to the left
        }
        digits[0] = 1;                                // every digit was 9: 99..9 + 1 = 100..0
        digits.push_back(0);
        return move(digits);
    }
};
