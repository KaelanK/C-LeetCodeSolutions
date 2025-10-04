#include <iostream>
#include <string>
#include <unordered_set>
using namespace std;

int lengthOfLongestSubstring(string s) {
    //base case
    if (s.length() == 0) {
        return 0;
    }
    //left pointer, the set to contain unique chars, a variable to keep track of longest
    int left = 0;
    unordered_set<char> substring;
    int maxLength = 1;
    // i = "right" pointer
    // keep in mind special case "fcakva"
    // iterate through the string, moving i(right) to the right, if duplicate is found, move left pointer and remove values from set
    // until duplicate is gone
    for (int i = 0; i < s.length(); i++) {
        // if right pointer finds a duplicate in the string compared to what's in the set, remove duplicate from the left side
        if (substring.count(s[i])) {
            // before removing left, compare substring's size to our known maxLength to see if we have a new winner
            maxLength = (substring.size() > maxLength) ? maxLength = substring.size() : maxLength;
            // until left pointer is equal to the duplicate, we must remove values from the set and move left pointer up
            while (s[left] != s[i]) {
                substring.erase(s[left]);
                left++;
            }
            //redundant piece of code that never gets procked, s[left] will always = s[i] given the while loop beforehand
            //this was part of the original solution, however it was discovered that erasing the unique value at left
            //also erased the unique value at right, pure luck that right in the test cases ran across the unique value again
            if (s[left] != s[i]) {
                substring.erase(s[left]);
                left++;
            }
            //the true answer, not erasing left's unique value but simply procking left up one more time to remove the duplicate from
            //the "window" / theoretical substring but not from the substrings unique values.
            else {
                left++;
            }
        }
        // if right is a unique value to substring, add to substring
        else {
            substring.insert(s[i]);
        }
    }
    //compare the final substring window to known maxLength to be certain of maxLength
    maxLength = (substring.size() > maxLength) ? maxLength = substring.size() : maxLength;
    return maxLength;
}

int main() {
    string c = "abcabcbb";
    string a = "bbbbb";
    string b = "pwwkew";
    string d = "aab";
    lengthOfLongestSubstring(c);
    lengthOfLongestSubstring(a);
    lengthOfLongestSubstring(b);
    lengthOfLongestSubstring(d);
    cout << "Input: " << c << ", Output: " << lengthOfLongestSubstring(c) << endl; // Expected: 3
    cout << "Input: " << a << ", Output: " << lengthOfLongestSubstring(a) << endl; // Expected: 1
    cout << "Input: " << b << ", Output: " << lengthOfLongestSubstring(b) << endl; // Expected: 3
    cout << "Input: " << d << ", Output: " << lengthOfLongestSubstring(d) << endl; // Expected: 2
    return 0;
}