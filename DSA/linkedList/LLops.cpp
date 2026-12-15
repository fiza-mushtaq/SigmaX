
#include <iostream>
using namespace std;

class Node {
public:
    int data;
    Node* next;

    Node(int val) {
        data = val;
        next = NULL;
    }
};

class List {
    Node* head;
    Node* tail;

    // Helper function for recursive search
    int helper(Node* temp, int key) {
        if (temp == NULL) {
            return -1;
        }

        if (temp->data == key) {
            return 0;
        }

        int idx = helper(temp->next, key);

        if (idx == -1) {
            return -1;
        }

        return idx + 1;
    }

public:
    // Constructor
    List() {
        head = NULL;
        tail = NULL;
    }

    // Destructor
    ~List() {
        delete_list();
    }

    // 1. Print the linked list
    void print() {
        Node* temp = head;

        while (temp != NULL) {
            cout << temp->data << " -> ";
            temp = temp->next;
        }

        cout << "NULL" << endl;
    }

    // 2. Insert at the front
    void push_front(int val) {
        Node* newNode = new Node(val);

        if (head == NULL) {
            head = tail = newNode;
        } else {
            newNode->next = head;
            head = newNode;
        }
    }

    // 3. Insert at the back
    void push_back(int val) {
        Node* newNode = new Node(val);

        if (head == NULL) {
            head = tail = newNode;
        } else {
            tail->next = newNode;
            tail = newNode;
        }
    }

    // 4. Insert at a given position
    // Positions are zero-based.
    void insert_middle(int pos, int val) {
        if (pos < 0) {
            cout << "Invalid position" << endl;
            return;
        }

        if (pos == 0) {
            push_front(val);
            return;
        }

        Node* temp = head;

        for (int i = 0; i < pos - 1 && temp != NULL; i++) {
            temp = temp->next;
        }

        if (temp == NULL) {
            cout << "Invalid position" << endl;
            return;
        }

        if (temp == tail) {
            push_back(val);
            return;
        }

        Node* newNode = new Node(val);
        newNode->next = temp->next;
        temp->next = newNode;
    }

    // 5. Delete from the front
    void pop_front() {
        if (head == NULL) {
            cout << "List is empty" << endl;
            return;
        }

        Node* temp = head;
        head = head->next;

        if (head == NULL) {
            tail = NULL;
        }

        delete temp;
    }

    // 6. Delete from the back
    void pop_back() {
        if (head == NULL) {
            cout << "List is empty" << endl;
            return;
        }

        if (head == tail) {
            delete head;
            head = tail = NULL;
            return;
        }

        Node* temp = head;

        while (temp->next != tail) {
            temp = temp->next;
        }

        delete tail;
        tail = temp;
        tail->next = NULL;
    }

    // 7. Delete the entire linked list
    void delete_list() {
        Node* temp = head;

        while (temp != NULL) {
            Node* nextNode = temp->next;
            delete temp;
            temp = nextNode;
        }

        head = tail = NULL;
    }

    // 8. Iterative search
    // Returns the zero-based index, or -1 if absent.
    int search_iterative(int key) {
        Node* temp = head;
        int idx = 0;

        while (temp != NULL) {
            if (temp->data == key) {
                return idx;
            }

            temp = temp->next;
            idx++;
        }

        return -1;
    }

    // 9. Recursive search
    int search_recursive(int key) {
        return helper(head, key);
    }

    // 10. Reverse the linked list iteratively
    void reverse() {
        Node* curr = head;
        Node* prev = NULL;

        tail = head;

        while (curr != NULL) {
            Node* nextNode = curr->next;
            curr->next = prev;

            prev = curr;
            curr = nextNode;
        }

        head = prev;
    }

    // 11. Find the size of the linked list
    int size() {
        int sz = 0;
        Node* temp = head;

        while (temp != NULL) {
            sz++;
            temp = temp->next;
        }

        return sz;
    }

    // 12. Remove the nth node from the end
    // n = 1 means the last node.
    void removeNth(int n) {
        int sz = size();

        if (n <= 0 || n > sz) {
            cout << "Invalid n" << endl;
            return;
        }

        // Special case: remove the head
        if (n == sz) {
            pop_front();
            return;
        }

        Node* prev = head;

        for (int i = 1; i < sz - n; i++) {
            prev = prev->next;
        }

        Node* toDel = prev->next;
        prev->next = toDel->next;

        if (toDel == tail) {
            tail = prev;
        }

        delete toDel;
    }
};

int main() {
    List ll;

    // Insertion
    ll.push_front(3);
    ll.push_front(2);
    ll.push_front(1);
    ll.push_back(4);

    cout << "Original list: ";
    ll.print();

    // Insert at position 2
    ll.insert_middle(2, 10);
    cout << "After insertion: ";
    ll.print();

    // Searching
    cout << "Iterative search (10): "
         << ll.search_iterative(10) << endl;

    cout << "Recursive search (4): "
         << ll.search_recursive(4) << endl;

    // Deletion
    ll.pop_front();
    ll.pop_back();

    cout << "After pop operations: ";
    ll.print();

    // Reverse
    ll.reverse();
    cout << "Reversed list: ";
    ll.print();

    // Remove the second node from the end
    ll.removeNth(2);
    cout << "After removeNth(2): ";
    ll.print();

    // Delete everything
    ll.delete_list();
    cout << "After deleting the list: ";
    ll.print();

    return 0;
}
