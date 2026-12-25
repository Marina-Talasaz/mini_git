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

    // Do not remove the record yet.
    UndoRecord record = top->data;

    bool success = false;

    switch (record.type) {

        case UNDO_CREATE_BRANCH:

            success = branches.deleteBranch(record.branchName);
            break;

        case UNDO_DELETE_BRANCH:

            success = branches.createBranch(
                record.branchName,
                record.oldCommit
            );
            break;

        case UNDO_MOVE_BRANCH:

            success = branches.setBranchHead(
                record.branchName,
                record.oldCommit
            );
            break;

        case UNDO_CHECKOUT:

            history.setHEAD(record.oldHEAD);
            success = true;
            break;
    }

    // Remove record faghat bad az inke success dashtim
    if (success) {
        UndoRecord removed;
        pop(removed);
    }

    return success;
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
