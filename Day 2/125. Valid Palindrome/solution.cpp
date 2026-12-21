class Solution {
public:
    bool isPalindrome(string s) {
        int left = 0, right = (int)s.size() - 1;  // one pointer at each end
        while (left < right) {
            // skip anything that is not a letter or digit
            while (left < right && !isalnum((unsigned char)s[left])) left++;
            while (left < right && !isalnum((unsigned char)s[right])) right--;
            // compare ignoring upper/lower case
            if (tolower((unsigned char)s[left]) != tolower((unsigned char)s[right]))
                return false;  // mismatch: not a palindrome
            left++;
            right--;
        }
        return true;  // every pair matched
    }
};
