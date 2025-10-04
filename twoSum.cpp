#include <iostream>
#include <vector>
using namespace std;
//DISCLAIMER: AI was used for help with syntax and when stumped, logic. No code was copied from the AI.

void printVector(vector<int> v) {
    for (int i = 0; i < v.size(); i++) {
        cout << v[i] << " ";
    }
    cout << endl;
}

vector<int> twoSum(vector<int>& nums, int target) {
    // nums array of integers
    // target integer
    //return two INDICES of numbers such that they
        // add to target
    int num1 = 0;
    int num2 = 0;
    bool solved = false;
    for (int i = 0; i < nums.size(); i++) {
        if (nums[i] != 0 && nums[i] < target && solved == false) {
            num1 = i;
            for (int j = 1; j < nums.size(); j++) {
                if (nums[i] + nums[j] == target) {
                    num2 = j;
                    solved = true;
                    break;
                }
            }
        }
    }
    vector<int> numsS;
    numsS.push_back(num1);
    numsS.push_back(num2);
    return numsS;
}

int main() {
    vector<int> nums1 {2, 7, 11, 15};
    vector<int> nums2 {3, 2, 4};
    vector<int> nums3 {3, 3};
    int target1 = 9;
    int target2 = 6;
    int target3 = 6;

    nums1 = twoSum(nums1, target1);
    nums2 = twoSum(nums2, target2);
    nums3 = twoSum(nums3, target3);


    cout << endl; //my compiler does not do a new line so output gets merged with a bunch of compiler output stuff
    printVector(nums1);
    printVector(nums2);
    printVector(nums3);

    return 0;
}