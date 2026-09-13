#include <bits/stdc++.h>
using namespace std;

// -------------------------------
// Node Definition
// -------------------------------
struct ListNode {
    int val;
    ListNode* next;

    ListNode(int x) {
        val = x;
        next = NULL;
    }
};

// -------------------------------
// Print Linked List
// -------------------------------
void printList(ListNode* head) {
    while(head != NULL) {
        cout << head->val << " ";
        head = head->next;
    }
    cout << "\n";
}

// -------------------------------
// Insert at Head
// -------------------------------
ListNode* insertAtHead(ListNode* head, int x) {
    ListNode* temp = new ListNode(x);
    temp->next = head;
    return temp;
}

// -------------------------------
// Insert at End
// -------------------------------
void insertAtEnd(ListNode*& head, int x) {
    if(head == NULL){
        head = new ListNode(x);
        return;
    }

    ListNode* temp = head;
    while(temp->next != NULL)
        temp = temp->next;

    temp->next = new ListNode(x);
}

// -------------------------------
// Search a value
// -------------------------------
bool searchValue(ListNode* head, int x) {
    while(head != NULL) {
        if(head->val == x) return true;
        head = head->next;
    }
    return false;
}

// -------------------------------
// Delete first occurrence of value
// -------------------------------
ListNode* deleteValue(ListNode* head, int x) {

    if(head == NULL) return NULL;

    // If deleting head
    if(head->val == x) {
        ListNode* temp = head->next;
        delete head;
        return temp;
    }

    ListNode* curr = head;
    while(curr->next != NULL && curr->next->val != x)
        curr = curr->next;

    if(curr->next != NULL) {
        ListNode* temp = curr->next;
        curr->next = curr->next->next;
        delete temp;
    }
    return head;
}

// -------------------------------
// Reverse Linked List (Iterative)
// -------------------------------
ListNode* reverseList(ListNode* head) {
    ListNode* prev = NULL;
    ListNode* curr = head;

    while(curr != NULL) {
        ListNode* nxt = curr->next;
        curr->next = prev;

        prev = curr;
        curr = nxt;
    }
    return prev;
}

// -------------------------------
// Find Middle (Slow/Fast)
// -------------------------------
ListNode* middleNode(ListNode* head) {
    ListNode* slow = head;
    ListNode* fast = head;

    while(fast && fast->next) {
        slow = slow->next;
        fast = fast->next->next;
    }
    return slow;
}

// -------------------------------
// Detect Cycle (Floyd)
// -------------------------------
bool hasCycle(ListNode* head) {
    ListNode* slow = head;
    ListNode* fast = head;

    while(fast && fast->next) {
        slow = slow->next;
        fast = fast->next->next;

        if(slow == fast) return true;
    }
    return false;
}

// -------------------------------
// Merge Two Sorted Linked Lists
// -------------------------------
ListNode* mergeTwoLists(ListNode* a, ListNode* b) {
    if(!a) return b;
    if(!b) return a;

    if(a->val < b->val) {
        a->next = mergeTwoLists(a->next, b);
        return a;
    } else {
        b->next = mergeTwoLists(a, b->next);
        return b;
    }
}

// -------------------------------
// Build List from input
// -------------------------------
ListNode* buildList(int n) {
    ListNode* head = NULL;
    ListNode* tail = NULL;

    for(int i = 0; i < n; i++) {
        int x;
        cin >> x;

        ListNode* node = new ListNode(x);

        if(head == NULL) {
            head = tail = node;
        }
        else {
            tail->next = node;
            tail = node;
        }
    }
    return head;
}

// -------------------------------
// MAIN FOR DEMO
// -------------------------------
int main() {
    cout << "Linked List Revision Code\n";

    // Build List
    cout << "Enter number of nodes: ";
    int n;
    cin >> n;

    cout << "Enter values: ";
    ListNode* head = buildList(n);

    cout << "Original List: ";
    printList(head);

    // Insert at head
    head = insertAtHead(head, 100);
    cout << "After inserting 100 at head: ";
    printList(head);

    // Insert at end
    insertAtEnd(head, 200);
    cout << "After inserting 200 at end: ";
    printList(head);

    // Search
    cout << "Search 30: " << (searchValue(head, 30) ? "Found" : "Not Found") << "\n";

    // Delete
    head = deleteValue(head, 100);
    cout << "After deleting 100: ";
    printList(head);

    // Reverse
    head = reverseList(head);
    cout << "After reversing: ";
    printList(head);

    // Middle
    ListNode* mid = middleNode(head);
    cout << "Middle value: " << mid->val << "\n";

    return 0;
}
