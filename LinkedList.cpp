#include "LinkedList.h"

LinkedList::LinkedList()
    : head(nullptr), tail(nullptr), count(0) {
}

LinkedList::~LinkedList() {
    clear();
}
void LinkedList::setHead(Node* newHead) {
    head = newHead;
    tail = nullptr;

    Node* current = head;

    while (current != nullptr) {
        tail = current;
        current = current->next;
    }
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

bool LinkedList::remove(int commitId) {

    Node* current = head;
    Node* previous = nullptr;

    while (current != nullptr) {

        if (current->data->getId() == commitId) {

            if (previous == nullptr)
                head = current->next;
            else
                previous->next = current->next;

            if (current == tail)
                tail = previous;

            delete current->data;
            delete current;

            count--;

            return true;
        }

        previous = current;
        current = current->next;
    }

    return false;
}

Commit* LinkedList::find(int commitId) const {

    Node* current = head;

    while (current != nullptr) {

        if (current->data->getId() == commitId)
            return current->data;

        current = current->next;
    }

    return nullptr;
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
