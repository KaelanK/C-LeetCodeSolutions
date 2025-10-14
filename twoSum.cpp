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
    //declare vector to store answer, declare nums to hold indexes of correct values to reach target sum
    vector<int> numsS;
    int num1;
    int num2;
    //run through the array and test each index with every other index, could be optimized but verys solid
    for (int i = 0; i < nums.size(); ++i) {
        //hold current index to compare to every other index
        num1 = nums[i];
        for(int j = 0; j < nums.size(); ++j) {
            //compare to other indexes to see if you get target, make sure index i does not match index j
            if (i != j && nums[i] + nums[j] == target) {
                //save answer and return
                numsS.push_back(i);
                numsS.push_back(j);
                return numsS;
            }
        }
    }
    //if something ever fails, return numsS which will be empty or have one to two junk values
    return numsS; //function failed
}

int main() {
    vector<int> t1 = {};
    vector<int> t2 = {2, 7, 11, 15};
    vector<int> t3 = {3, 2, 4};
    vector<int> t4 = {3, 3};
    vector<int> t5 = {2, 5, 5, 11};
    vector<int> t6 = {0, 4, 3, 0};
    vector<int> t7 = {-3, 4, 3, 90};

    //vector<int> s1 = twoSum(t1, 0);
    vector<int> s1 = twoSum(t2, 9);
    vector<int> s2 = twoSum(t3, 6);
    vector<int> s3 = twoSum(t4, 6);
    vector<int> s4 = twoSum(t5, 10);
    vector<int> s5 = twoSum(t6, 0);
    vector<int> s6 = twoSum(t7, 0);




    cout << endl;
    printVector(s1);
    printVector(s2);
    printVector(s3);
    printVector(s4);
    printVector(s5);
    printVector(s6);
    

    return 0;
}