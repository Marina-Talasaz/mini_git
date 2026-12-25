#include <iostream>
#ifndef STASHMANAGER_H
#define STASHMANAGER_H
#include "StagingArea.h"
#include "Stack.h"
#include "Queue.h"
class StashManager {
private:
    Stack<Queue<FileInfo>> stashStack;
public:
    void stash(StagingArea& staging);
    bool stashPop(StagingArea& staging);
    bool isEmpty() const;
    int getStashCount() const;
    Stack<Queue<FileInfo>>& getStashStack();
    void clear();
};
#endif