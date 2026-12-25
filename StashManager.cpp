#include <iostream>
#include "StashManager.h"
#include "QueueIterator.h"
void StashManager::stash(StagingArea& staging) {
    if (staging.isEmpty()) {
        return;
    }

    stashStack.push(staging.getFiles());
    staging.clear();
}

bool StashManager::stashPop(StagingArea& staging) {
    if (stashStack.isEmpty()) {
        return false;
    }
    Queue<FileInfo> restored = stashStack.pop();
    QueueIterator<FileInfo> it(restored);
    while (it.hasNext()) {
        staging.addFile(it.next());
    }

    return true;
}

bool StashManager::isEmpty() const {
    return stashStack.isEmpty();
}

int StashManager::getStashCount() const {
    return stashStack.getSize();
}

Stack<Queue<FileInfo>>& StashManager::getStashStack() {
    return stashStack;
}

void StashManager::clear() {
    if (!stashStack.isEmpty()) {
        stashStack.clear();
    }
}
