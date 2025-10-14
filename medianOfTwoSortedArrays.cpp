#include <iostream>
#include <vector>
#include <limits>
using namespace std;

vector<int> buildTestVector(int start, int size) {
    vector<int> v;
    for (int i = start; i < start + size; ++i) {
        v.push_back(i);
    }
    return v;
}

double findMedianSortedArrays(vector<int>& nums1, vector<int>& nums2) {
    //a and c iterators for finding the correct value of k
    int a = 0, c = 0;
    //size is used to evaluate k, which is the iterator point where median would be if vectors were merged
    int size = nums1.size() + nums2.size();
    // k is the same despite the odd or even, however if even, k+1 will be used in median calculation later on
    // integer division allows me to get the correct median iterator despite even or odd affinity as well
    int k = (size + 1) / 2; //   10 + 1 = 11 / 2  == 5      11 + 1 = 12 / 2 = 6
    // k IS the median value index

    //a variable to store the value of the median, whether it be a case of even or odd number of values
    double median;
    //a bool to help me keep track of the number of values, knowing if the full list size would be even allows for me to differentiate
    // my math for median later on
    bool even = false;
    //this if statement allows me to know if combined vector size is even or odd
    if (size % 2 == 0) {
        even = true;
        //k is median, but the median is offset by 1 due to programming starting at 0
    }
    // an integer to hold the current value of our iterator up to k
    int current_val;

    //LOGIC FOR EMPTY CASES
    //both empty case
    if (nums1.size() == 0 && nums2.size() == 0) {
        return 0;
    }
    //nums1 empty
    if (nums1.size() == 0 && nums2.size() != 0) {
        if (even) {
            return ((nums2[k-1] + nums2[k]) / 2.0);
        }
        else {
            return nums2[k-1];
        }
    }
    //nums2 empty
    if (nums1.size() != 0 && nums2.size() == 0) {
        if (even) {
            return ((nums1[k-1] + nums1[k]) / 2.0);
        }
        else {
            return nums1[k-1];
        }
    }

    //LOGIC FOR NON EMPTY VECTORS

    //for loop will run exactly k times to find the median, much better than my strategy cause j and k values were hard to keep track of
    // and match
    const int SENTINEL = 2000000001;
    //Logic was failing with even and not on odd, so I separated even to do one more iteration so that it could get the second value (k+1) for the median calculation
    if (even) {
        for (int i = 0; i <= k; ++i) {
            //bound check, would incrementing a or c create an out of bound error? this is here for that reason.
            bool a_exhausted = (a >= nums1.size());
            bool c_exhausted = (c >= nums2.size());

            //Determine the next element to be chosen, if exhausted, ignore other value
            int val1 = a_exhausted ? SENTINEL : nums1[a];
            int val2 = c_exhausted ? SENTINEL : nums2[c];

            //comparison
            if (val1 <= val2) {
                current_val = val1;
                a++;
            }
            else {
                current_val = val2;
                c++;
            }

            //median calculation
            if (i == k - 1) { // When we are about to find the first median index (k-1)
                median = current_val;
            }
            if (i == k) { //When we find the second median index (k)
                median = (median + current_val) / 2.0;
                return median;
            }
        }
    }
    else {
        for (int i = 0; i < k; ++i) {
            //bound check, would incrementing a or c create an out of bound error? this is here for that reason.
            bool a_exhausted = (a >= nums1.size());
            bool c_exhausted = (c >= nums2.size());

            //Determine the next element to be chosen, if exhausted, ignore other value
            int val1 = a_exhausted ? SENTINEL : nums1[a];
            int val2 = c_exhausted ? SENTINEL : nums2[c];

            //comparison
            if (val1 <= val2) {
                current_val = val1;
                a++;
            }
            else {
                current_val = val2;
                c++;
            }

            //median calculation
            if (i == k - 1) {
                return current_val;
            }
        }
    }
    return -1; //function failed
}



int main() {

    // empty, full empty (odd), empty full (odd), full empty (even), empty full (even): t1, t2, t3, t4, t5

    vector<int> t1_1 = {};
    vector<int> t1_2 = {};

    vector<int> t2_1 = buildTestVector(1, 5);
    vector<int> t2_2 = {};

    vector<int> t3_1 = {};
    vector<int> t3_2 = buildTestVector(1, 5);

    vector<int> t4_1 = buildTestVector(1, 6);
    vector<int> t4_2 = {};

    vector<int> t5_1 = {};
    vector<int> t5_2 = buildTestVector(1, 6);

    // same size, nums1 smaller, nums2 smaller : t6, t7, t8
    vector<int> t6_1 = buildTestVector(1, 5);
    vector<int> t6_2 = buildTestVector(6, 5);

    vector<int> t7_1 = buildTestVector(1, 5);
    vector<int> t7_2 = buildTestVector(6, 10);

    vector<int> t8_1 = buildTestVector(1, 10);
    vector<int> t8_2 = buildTestVector(11, 5);

    //leetcode tests : t9, t10

    vector<int> t9_1 = {1, 3};
    vector<int> t9_2 = {2};

    vector<int> t10_1 = {1, 2};
    vector<int> t10_2 = {3, 4};

    // one array empty logic tests
    double a = findMedianSortedArrays(t1_1, t1_2);
    double b = findMedianSortedArrays(t2_1, t2_2);
    double c = findMedianSortedArrays(t3_1, t3_2);
    double d = findMedianSortedArrays(t4_1, t4_2);
    double e = findMedianSortedArrays(t5_1, t5_2);

    // both arrays have SOMETHING logic
    double f = findMedianSortedArrays(t6_1, t6_2); //even
    double g = findMedianSortedArrays(t7_1, t7_2); //odd
    double h = findMedianSortedArrays(t8_1, t8_2); //odd
    double i = findMedianSortedArrays(t9_1, t9_2); //odd
    double j = findMedianSortedArrays(t10_1, t10_2); //even

    cout << endl << "t1: " << a << endl;
    cout << "t2: " << b << endl;
    cout << "t3: " << c << endl;
    cout << "t4: " << d << endl;
    cout << "t5: " << e << endl; 
    cout << "t6: " << f << endl;
    cout << "t7: " << g << endl;
    cout << "t8: " << h << endl;
    cout << "t9: " << i << endl; 
    cout << "t10: " << j << endl;

    return 0;
}