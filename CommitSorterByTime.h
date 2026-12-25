#include <iostream>
#ifndef COMMITSORTERBYTIME_H
#define COMMITSORTERBYTIME_H
#include "Commit.h"
#include "CommitList.h"
#include "LinkedList.h"
class CommitSorterByTime {
public:
    static void sortByTime(CommitList& list);
private:
    static LinkedList::Node*  mergeSort(LinkedList::Node* head);
    static LinkedList::Node* merge(LinkedList::Node* left, LinkedList::Node* right);
};
#endif
