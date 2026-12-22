#include "LinkedList.h"

LinkedList::LinkedList()
    : head(nullptr), tail(nullptr), count(0) {
}

LinkedList::~LinkedList() {
    clear();
}

void LinkedList::append(Commit* value) {
    if (value == nullptr)
        return;

    Node* newNode = new Node(value);

    if (head == nullptr) {
        head = newNode;
        tail = newNode;
    }
    else {
        tail->next = newNode;
        tail = newNode;
    }

    count++;
}

LinkedList::Node* LinkedList::getHead() const {
    return head;
}

int LinkedList::size() const {
    return count;
}

bool LinkedList::isEmpty() const {
    return head == nullptr;
}

void LinkedList::clear() {
    Node* current = head;

    while (current != nullptr) {
        Node* temp = current;
        current = current->next;

        delete temp->data;
        delete temp;
    }

    head = nullptr;
    tail = nullptr;
    count = 0;
}
