#include "CommitSorterByTime.h"
LinkedList::Node* CommitSorterByTime::mergeSort(LinkedList::Node* head) {
    if (head == nullptr || head->next == nullptr)
        return head;

    LinkedList::Node* first = head;
    LinkedList::Node* second = head;

    while (second->next != nullptr && second->next->next != nullptr) {
        first = first->next;
        second = second->next->next;
    }

    LinkedList::Node* secondHalf = first->next;
    first->next = nullptr;
    LinkedList::Node* left = mergeSort(head);
    LinkedList::Node* right = mergeSort(secondHalf);

    return merge(left, right);
}


LinkedList::Node* CommitSorterByTime::merge(LinkedList::Node* left,LinkedList::Node* right) {
    LinkedList::Node* newHead = nullptr;
    LinkedList::Node* tail = nullptr;

    while (left != nullptr && right != nullptr) {
        LinkedList::Node* currentNode;
        if (left->data->getCommitTime() <= right->data->getCommitTime()) {
            currentNode = left;
            left = left->next;
        }
        else {
            currentNode = right;
            right = right->next;
        }
        currentNode->next = nullptr;
        if (newHead == nullptr) {
            newHead = currentNode;
            tail = currentNode;
        }
        else {
            tail->next = currentNode;
            tail = currentNode;
        }
    }
    if (left != nullptr)
        tail->next = left;

    if (right != nullptr)
        tail->next = right;

    return newHead;
}


void CommitSorterByTime::sortByTime(CommitList& list) {
    LinkedList::Node* newHead = mergeSort(list.getHead());
    list.setHead(newHead);
}
