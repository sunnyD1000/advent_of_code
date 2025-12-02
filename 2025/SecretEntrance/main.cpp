/* 
Strategy
- Implement a doubly circular linked list from 0 to 99
- Keep track of current pointer
- When pointer lands on 0, increment dial
*/

#include <iostream>
#include <fstream>

struct Node {
    int data;
    Node* next = nullptr;
    Node* prev = nullptr;

    Node(int d) : data(d), next(nullptr), prev(nullptr) {}
};

// Make Circular List
Node* makeCircularList() {
    Node* start = nullptr;
    Node* head = new Node(0);
    Node* current = head;

    for (int i=1; i<100 ; ++i) {
        Node* toAdd = new Node(i);

        current->next = toAdd;
        toAdd->prev = current;
        current = toAdd;

        if (i==50) {
            start = toAdd;
        }
    }
    Node* tail = current;
    tail->next = head;
    head->prev = tail;

    return start;
}

// Turn left n times
Node* turnLeft(Node* now, int n, int& dial) {
    Node* current = now;
    for (int i=0; i<n; ++i) {
        current = current->prev;
        if (current->data == 0 && i != (n-1)) {
            dial += 1;
        }
    }
    return current;
}

// Turn right n times
Node* turnRight(Node* now, int n, int& dial) {
    Node* current = now;
    for (int i=0; i<n; ++i) {
        current = current->next;
        if (current->data == 0 && i != (n-1)) {
            dial += 1;
        }
    }
    return current;
}

int main() {
    // Our Password
    int dial = 0;
    // Pointer to check for 0
    Node* start = makeCircularList();

    std::ifstream input("input.txt");
    std::string line;

    while (std::getline(input, line)) {
        char type = line[0];
        line.erase(0, 1);
        int amount = std::stoi(line);

        if (type == 'L') {
            start = turnLeft(start, amount, dial);
        } else {
            start = turnRight(start, amount, dial);
        }

        if (start->data == 0) {
            dial += 1;
        }
    }
    input.close();
    std::cout << "Password: " << dial << std::endl;
    return 0; 
}