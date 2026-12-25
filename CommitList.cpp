#include "CommitList.h"

CommitList::CommitList() {
}

void CommitList::addCommit(Commit* commit) {
    commits.append(commit);
}

Commit* CommitList::findCommit(int id) const {
    return commits.find(id);
}

bool CommitList::removeCommit(int id) {
    return commits.remove(id);
}

LinkedList::Node* CommitList::getHead() const {
    return commits.getHead();
}

void CommitList::setHead(LinkedList::Node* newHead) {
    commits.setHead(newHead);
}

int CommitList::getSize() const {
    return commits.size();
}

bool CommitList::isEmpty() const {
    return commits.isEmpty();
}

void CommitList::clear() {
    commits.clear();
}
