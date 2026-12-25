#include "GarbageCollector.h"

#include "RepositoryHistory.h"
#include "BranchManager.h"
#include "UndoManager.h"
#include "Commit.h"

GarbageCollector::GarbageCollector()
    : commits(nullptr), marked(nullptr), count(0) {
}

GarbageCollector::~GarbageCollector() {
    delete[] commits;
    delete[] marked;
}

int GarbageCollector::findIndex(Commit* commit) const {

    if (commit == nullptr)
        return -1;

    for (int i = 0; i < count; i++) {
        if (commits[i] == commit)
            return i;
    }

    return -1;
}

void GarbageCollector::markCommit(Commit* commit) {

    int index = findIndex(commit);

    if (index == -1 || marked[index])
        return;

    marked[index] = true;

    markCommit(commit->getParent());
    markCommit(commit->getParent2());
}

int GarbageCollector::collect(
    RepositoryHistory& history,
    const BranchManager& branches,
    const UndoManager& undo
) {

    count = history.getCommitList().getSize();

    delete[] commits;
    delete[] marked;

    commits = new Commit*[count];
    marked = new bool[count];

    LinkedList::Node* current = history.getCommitList().getHead();

    int index = 0;

    while (current != nullptr) {
        commits[index] = current->data;
        marked[index] = false;

        index++;
        current = current->next;
    }

    // Root 1: HEAD
    markCommit(history.getHEAD());

    // Root 2: Branch heads
    const BranchManager::Branch* branchArray = branches.getBranches();

    for (int i = 0; i < branches.getCount(); i++)
        markCommit(branchArray[i].head);

    // Root 3: Commit pointer haye zakhire shode dar undo records
    UndoManager::Node* undoNode = undo.getTop();

    while (undoNode != nullptr) {

        markCommit(undoNode->data.oldCommit);
        markCommit(undoNode->data.newCommit);
        markCommit(undoNode->data.oldHEAD);

        undoNode = undoNode->next;
    }

    int removedCount = 0;

    for (int i = 0; i < count; i++) {

        if (!marked[i]) {

            int id = commits[i]->getId();

            if (history.getCommitList().removeCommit(id))
                removedCount++;
        }
    }

    delete[] commits;
    delete[] marked;

    commits = nullptr;
    marked = nullptr;
    count = 0;

    return removedCount;
}
