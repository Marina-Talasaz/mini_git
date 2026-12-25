#ifndef UNDOMANAGER_H
#define UNDOMANAGER_H

#include "UndoRecord.h"

class RepositoryHistory;
class BranchManager;
class StagingArea;

class UndoManager {
public:
    struct Node {
        UndoRecord data;
        Node* next;

        Node(const UndoRecord& value)
            : data(value), next(nullptr) {
        }
    };

private:
    Node* top;
    int count;

public:
    UndoManager();
    ~UndoManager();

    UndoManager(const UndoManager&) = delete;
    UndoManager& operator=(const UndoManager&) = delete;

    void push(const UndoRecord& record);
    bool pop(UndoRecord& record);

    bool isEmpty() const;
    int getSize() const;

    bool undo(
        RepositoryHistory& history,
        BranchManager& branches,
        const StagingArea& staging
    );

    void clear();
    Node* getTop() const;
};

#endif
