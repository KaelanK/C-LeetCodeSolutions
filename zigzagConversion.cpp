#include <iostream>
#include <vector>
using namespace std;

string convert(string s, int numRows) {
    //base cases
    if (numRows == 1 || s.length() == 1 || s.length() == 0) {
        return s;
    }
    //vector of string rows, index of current character
    vector<string> rows(numRows, "");
    int index = 0;

    //iterate up and down through the string
    while (index < s.length()) {
        
        //iterate through string up, always check to make sure index isn't already at the end
        if (index < s.length()) {
            for (int i = 0; i < numRows; ++i) {
                //add to the current row this character, up index within the main string
                rows[i] += s[index];
                index++;
                //index has reached the end and you must leave this for loop
                if (index >= s.length()) {
                    break;
                }
            }
        }
        //iterate through string down, make sure index is not at end
        if (index < s.length()) {
            for (int i = numRows - 2; i > 0; --i) {
                rows[i] += s[index];
                index++;
                if (index >= s.length()) {
                    break;
                }
            }
        }
    }
    //create string to hold solution, add each row to it in the correct order
    string zigzag = "";
    for (int i = 0; i < rows.size(); ++i) {
        zigzag += rows[i];
    }
    return zigzag; //return the solution
}

//1, 2, 3, 2, 1, 2, 3, 2, 1, 2, 3

//1, 2, 3, 4, 3, 2, 1, 2, 3, 4, 3, 2, 1, 2

int main() {
    //leetcode tests
    string a = "PAYPALISHIRING";
    string b = "A";
    cout << endl << "a 3: " << convert(a, 3) << " a 4: " << convert(a, 4) << " b 1: " << convert(b, 1) << endl;
    string c = "PA";
    string d = "PAY";
    cout << "c: " << convert(c, 2) << " d: " << convert(d, 2) << endl;
    return 0;
}