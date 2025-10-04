#include <iostream>
#include <vector>
using namespace std;

struct ListNode {
    int val;
    ListNode *next;
    ListNode() : val(0), next(nullptr) {}
    ListNode(int x) : val(x), next(nullptr) {}
    ListNode(int x, ListNode *next) : val(x), next(next) {}
};



// This is the function you will eventually implement.
ListNode* addTwoNumbers(ListNode* l1, ListNode* l2) {
    // Function logic will go here. For now, it can return nullptr.
    //2->4->3     =    342
    //5->6->4     =    465
    // 342 + 465 = 807 = 7->0->8
    //Broken Case:
    //l1 = [9] l2 = [1, 9, 9, 9, 9, 9, 9, 9, 9, 9]
    //CHANGE STRATEGY. Add them within lists like grade school math
    //dummyHead act as the front so we don't have to worry about tail not having a head for the front of the list
    ListNode* dummyHead = new ListNode(0);
    ListNode* tail = dummyHead;
    // this value holds the carry for each addition
    int carry = 0;
    // continue till each list is empty, however if both lists have reached nullptr but carry still exists, 
    // run again to make sure carry is summed out
    while(l1 != nullptr || l2 != nullptr || carry != 0) {
        // if condition in parentheses is true, val1 = l1->val. If false, val1 = 0;
        int val1 = (l1 != nullptr) ? l1->val : 0;
        int val2 = (l2 != nullptr) ? l2->val : 0;
        // the values at the current nodes + any carry values from the last nodes
        int sum = val1 + val2 + carry;
        //continue down the list, point list to next pointer if it isn't null, if it is, keep it null (0 in math problem)
        l1 = (l1 != nullptr) ? l1->next : nullptr;
        l2 = (l2 != nullptr) ? l2->next : nullptr;

        // create a newNode, latch it onto the current tail, make newNode the current tail
        ListNode* newNode = new ListNode(sum % 10);
        // carry becomes exactly that, however many times 10 is reached, push that to the next addition (usually 1 time lol)
        carry = sum / 10;
        tail->next = newNode;
        tail = newNode;
    }
    // base case, list size 1
    if (dummyHead->next == nullptr) {
        ListNode* l3 = new ListNode(0);
        delete dummyHead;
        return l3;
    }
    // otherwise, set the real head and delete dummyHead to release memory
    ListNode* l3 = dummyHead->next;
    delete dummyHead;
    return l3;
}

// Helper function to print a list to verify it's correct
void printList(ListNode* node) {
    while (node != nullptr) {
        cout << node->val;
        if (node->next != nullptr) {
            cout << " -> ";
        }
        node = node->next;
    }
    cout << endl;
}

//Turn any vector into a Linked List! (build for more simplicity in making linked lists)
ListNode* myConstruct(vector<int> nums) {
    if (nums.empty()) {
        return nullptr;
    }

    // Create a dummy head node to make appending easier.
    ListNode* dummyHead = new ListNode(0);
    ListNode* tail = dummyHead;
    for (int num : nums) {
        tail->next = new ListNode(num);
        tail = tail->next;
    }
    
    // The real list starts after the dummy head.
    ListNode* head = dummyHead->next;
    delete dummyHead; // Clean up the dummy node.
    return head;
}

int main() {
    // --- Create the first linked list: 2 -> 4 -> 3 ---

    // 1. Create the last node (value 3). Its `next` is nullptr by default.
    ListNode* l1_node3 = new ListNode(3);
    // 2. Create the middle node (value 4) and link it to the node with 3.
    ListNode* l1_node2 = new ListNode(4, l1_node3);
    // 3. Create the head node (value 2) and link it to the node with 4.
    ListNode* l1 = new ListNode(2, l1_node2); // l1 is the head of the list.

    // --- Create the second linked list: 5 -> 6 -> 4 ---
    ListNode* l2_node3 = new ListNode(4);
    ListNode* l2_node2 = new ListNode(6, l2_node3);
    //ListNode* l2 = new ListNode(5, l2_node2); // l2 is the head of the list.

    cout << endl << "List 1: ";
    printList(l1); // Expected output: 2 -> 4 -> 3

    cout << "List 2: ";
    //printList(l2); // Expected output: 5 -> 6 -> 4

    ListNode* zero1 = new ListNode(9);
    vector<int> yerr = {1, 9, 9, 9, 9, 9, 9, 9, 9, 9};
    ListNode* l2 = myConstruct(yerr);

    ListNode* l3 = addTwoNumbers(zero1, l2);

    printList(l3);

    return 0;
}