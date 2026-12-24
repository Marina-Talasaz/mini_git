#include "RepositoryHistory.h"

RepositoryHistory::RepositoryHistory()
    : HEAD(nullptr), nextCommitId(1) {
}

Commit* RepositoryHistory::createCommit(
    const std::string& message,
    const std::string& commitTime,
    FileInfo* files,
    int fileCnt,
    Commit* parent,
    Commit* parent2
) {

    Commit* newCommit = new Commit(
        nextCommitId,
        message,
        commitTime,
        files,
        fileCnt,
        parent,
        parent2
    );

    commitList.addCommit(newCommit);

    HEAD = newCommit;

    nextCommitId++;

    return newCommit;
}

Commit* RepositoryHistory::findCommit(int id) const {
    return commitList.findCommit(id);
}

bool RepositoryHistory::checkout(int id) {

    Commit* target = findCommit(id);

    if (target == nullptr)
        return false;

    HEAD = target;

    return true;
}

Commit* RepositoryHistory::getHEAD() const {
    return HEAD;
}

void RepositoryHistory::setHEAD(Commit* commit) {
    HEAD = commit;
}

int RepositoryHistory::getNextCommitId() const {
    return nextCommitId;
}

void RepositoryHistory::setNextCommitId(int id) {
    if (id > 0)
        nextCommitId = id;
}

CommitList& RepositoryHistory::getCommitList() {
    return commitList;
}

const CommitList& RepositoryHistory::getCommitList() const {
    return commitList;
}
