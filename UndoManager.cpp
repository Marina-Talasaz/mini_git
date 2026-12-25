#include "UndoManager.h"
#include "RepositoryHistory.h"
#include "BranchManager.h"

UndoManager::UndoManager()
    : top(nullptr), count(0) {
}

UndoManager::~UndoManager() {
    clear();
}

void UndoManager::push(const UndoRecord& record) {

    Node* newNode = new Node(record);

    newNode->next = top;
    top = newNode;

    count++;
}

bool UndoManager::pop(UndoRecord& record) {

    if (isEmpty())
        return false;

    Node* temp = top;

    record = temp->data;

    top = top->next;

    delete temp;

    count--;

    return true;
}

bool UndoManager::isEmpty() const {
    return top == nullptr;
}

int UndoManager::getSize() const {
    return count;
}

bool UndoManager::undo(
    RepositoryHistory& history,
    BranchManager& branches
) {
    if (isEmpty())
        return false;

    UndoRecord record;

    pop(record);

    switch (record.type) {

        case UNDO_CREATE_BRANCH:
            return branches.deleteBranch(record.branchName);

        case UNDO_DELETE_BRANCH:
            return branches.createBranch(
                record.branchName,
                record.oldCommit
            );

        case UNDO_MOVE_BRANCH:
            return branches.setBranchHead(
                record.branchName,
                record.oldCommit
            );

        case UNDO_CHECKOUT:
            history.setHEAD(record.oldHEAD);
            return true;
    }

    return false;
}

void UndoManager::clear() {

    while (top != nullptr) {

        Node* temp = top;
        top = top->next;

        delete temp;
    }

    count = 0;
}

UndoManager::Node* UndoManager::getTop() const {
    return top;
}
