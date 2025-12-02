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
};

// Turn left n times
Node* turnLeft(Node* now, int n) {
    Node* current = now;
    for (int i=0; i<n; ++i) {
        current = current->prev;
    }
    return current;
}

// Turn right n times
Node* turnRight(Node* now, int n) {
    Node* current = now;
    for (int i=0; i<n; ++i) {
        current = current->next;
    }
    return current;
}

int main() {
    // Our Password
    int dial = 0;
    // Pointer to check for 0
    Node* start = nullptr;

    Node* head = new Node;
    head->data = 0;

    Node* tail = new Node;
    tail->data = 99;
    
    head->prev = tail;
    tail->next = head;

    Node* current = head;
    start->data = 50;
    for (int i=0; i<100; ++i) {
        if (i==0 || i==99) {
            // Skip
        } else if (i==50) {
            start = new Node;
            current->next = start;
            start->prev = current;
            current = start;
        } else {
            Node* toAdd = new Node;
            toAdd->data = i;
            current->next = toAdd;
            toAdd->prev = current;
            current = toAdd;
        }
    }

    // Current is at 98
    current->next = tail;
    tail->prev = current;

    std::ifstream input("input.txt");
    std::string line;

    while (std::getline(input, line)) {
        char type = line[0];
        line.erase(0, 1);
        int amount = std::stoi(line);

        if (type == 'L') {
            start = turnLeft(start, amount);
        } else {
            start = turnRight(start, amount);
        }

        if (start->data == 0) {
            dial += 1;
        }
    }

    std::cout << "Password: " << dial << std::endl;
    return 0; 
}