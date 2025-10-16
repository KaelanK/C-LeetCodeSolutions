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
//a note, this method is 0(N cubed), the most optimal is 0(N squared) skip the j loop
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
        //from first index, check for palindromes
        for(int j=i+1; j<s.length(); ++j) {
            //only check for palindromes if an identical character to the indexes character is found
            if (s[i] == s[j]) {
                //move inward from left and right, checking for identicalness, if check fails break and continue iteration, if not check to see if it's the
                //biggest palindrome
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
                // if palindrome and the size of the current palindrome is bigger than our record, update our record
                if (isPalindrome && j-i+1 > max_length) {
                    max_length = j-i+1;
                    palindrome = s.substr(i, j-i+1);
                }
                //reset palindrome to true for next palindrome check
                isPalindrome = true;
            } 
        }
        //a bit of optimization, if our biggest palindrome is the same size or bigger than the space we have left to check, exit function
        if (max_length >= (s.length() - i)) {
            return palindrome;
        }

    }
    // if max_length is 0 it means we didn't find a palindrome so return the index of the first character, cause it's the biggest and first palindrome we found! 
    if (max_length == 0) {
        palindrome = s[0];
        return palindrome;
    }
    else {
        //we did find a palindrome, the code the way it's set up shouldn't really get to this point but it's good to have a fallback case
        return palindrome;
    }
    //ultimate fallback case, everything failed
    return ""; //function failed
}

int main() {
    //leetcode cases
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