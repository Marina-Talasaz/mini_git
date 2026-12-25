#ifndef UNDORECORD_H
#define UNDORECORD_H

#include <string>

class Commit;

enum UndoType {
    UNDO_CREATE_BRANCH,
    UNDO_DELETE_BRANCH,
    UNDO_MOVE_BRANCH,
    UNDO_CHECKOUT
};

struct UndoRecord {
    UndoType type;

    std::string branchName;

    Commit* oldCommit;
    Commit* newCommit;

    Commit* oldHEAD;

    UndoRecord()
        : type(UNDO_CHECKOUT),
          oldCommit(nullptr),
          newCommit(nullptr),
          oldHEAD(nullptr) {
    }

    UndoRecord(
        UndoType t,
        const std::string& name,
        Commit* oldC,
        Commit* newC,
        Commit* oldH
    )
        : type(t),
          branchName(name),
          oldCommit(oldC),
          newCommit(newC),
          oldHEAD(oldH) {
    }
};

#endif
