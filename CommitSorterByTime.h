#include <iostream>
#ifndef COMMITSORTERBYTIME_H
#define COMMITSORTERBYTIME_H
#include "Commit.h"
#include "LinkedList.h"
#include "CommitList"
class CommitSorterByTime {
public:
    static void sortByTime(CommitList& list);
private:
    static LinkedList::Node* mergeSort mergeSort(LinkedList::Node* head);
    static LinkedList::Node* merge(LinkedList::Node* left, LinkedList::Node* right);
};
#endif
