class Solution {
public:
    int flipLights(int n, int presses) {
        if (presses == 0) return 1;                  // nothing pressed: only all-on
        if (n == 1) return 2;                        // one bulb: on or off
        if (n == 2) return presses == 1 ? 3 : 4;
        if (presses == 1) return 4;                  // n >= 3: each button gives its own pattern
        return presses == 2 ? 7 : 8;                 // 2 presses miss one pattern; 3+ reach all 8
    }
};
