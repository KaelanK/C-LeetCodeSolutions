#include <iostream>
using namespace std;

bool isPalindrome(const string& s, int left, int right) {
    // The two pointers tart at the boundary of the substring
    while (left < right) {
        if (s[left] != s[right]) {
            return false; //Mismatch found
        }
        left++; //Move inward from the left
        right--; //Move inward from the right
    }
    return true; // No Mismatches found
}

//t-a-c-o-c-a-t
string longestPalindrome(string s) {
    //return the longest palindromic substring, i.e reads frontwords and backwards the same
    //base cases
    if (s.length() == 0 || s.length() == 1) {
        return s;
    }
    //string to store longest palindrome, max_length to keep track of longest, boolean to keep track of if substring is palindrome
    string palindrome;
    int max_length = 0;
    bool isPalindrome = true;
    //iterate through string
    for (int i = 0; i < s.length(); ++i) {
        for(int j=i+1; j<s.length(); ++j) {
            if (s[i] == s[j]) {
                int left = i;
                int right = j;
                while (left < right) {
                    if (s[left] != s[right]) {
                        isPalindrome = false;
                        break;
                    }
                    left++;
                    right--;
                }
                if (isPalindrome && j-i+1 > max_length) {
                    max_length = j-i+1;
                    palindrome = s.substr(i, j-i+1);
                }
                isPalindrome = true;
            } 
        }
        if (max_length >= (s.length() - i)) {
            return palindrome;
        }

    }
    if (max_length == 0) {
        palindrome = s[0];
        return palindrome;
    }
    else {
        return palindrome;
    }
    return ""; //function failed
}

int main() {
    string a = "babad";
    string b = "cbbd";
    cout << "a: " << longestPalindrome(a) << " b: " << longestPalindrome(b) << endl;

    //cases I think would hurt
    string c = "";
    string d = "a";
    string e = "tacocat";
    string f = "cbbabcbabb";
    cout << "c: " << longestPalindrome(c) << " d: " << longestPalindrome(d) << " e: " << longestPalindrome(e) << " f: " << longestPalindrome(f) << endl;
    return 0;
}