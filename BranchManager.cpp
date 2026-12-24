#include "BranchManager.h"
#include <iostream>
#include <string>

BranchManager::Branch::Branch()
    : name(""), head(nullptr) {
}

BranchManager::Branch::Branch(
    const std::string& name,
    Commit* head
)
    : name(name), head(head) {
}

BranchManager::BranchManager()
    : branches(nullptr), count(0), capacity(2) {

    branches = new Branch[capacity];
}

BranchManager::~BranchManager() {
    delete[] branches;
}

void BranchManager::resize() {

    capacity *= 2;

    Branch* newBranches = new Branch[capacity];

    for (int i = 0; i < count; i++)
        newBranches[i] = branches[i];

    delete[] branches;

    branches = newBranches;
}

int BranchManager::findBranchIndex(
    const std::string& name
) const {

    for (int i = 0; i < count; i++) {

        if (branches[i].name == name)
            return i;
    }

    return -1;
}

bool BranchManager::createBranch(
    const std::string& name,
    Commit* head
) {

    if (name.empty() || branchExists(name))
        return false;

    if (count == capacity)
        resize();

    branches[count] = Branch(name, head);

    count++;

    return true;
}

bool BranchManager::deleteBranch(
    const std::string& name
) {

    int index = findBranchIndex(name);

    if (index == -1)
        return false;

    for (int i = index; i < count - 1; i++)
        branches[i] = branches[i + 1];

    count--;

    return true;
}

bool BranchManager::branchExists(
    const std::string& name
) const {

    return findBranchIndex(name) != -1;
}

Commit* BranchManager::getBranchHead(
    const std::string& name
) const {

    int index = findBranchIndex(name);

    if (index == -1)
        return nullptr;

    return branches[index].head;
}

bool BranchManager::setBranchHead(
    const std::string& name,
    Commit* head
) {

    int index = findBranchIndex(name);

    if (index == -1)
        return false;

    branches[index].head = head;

    return true;
}

int BranchManager::getCount() const {
    return count;
}

std::string BranchManager::getBranchName(int index) const {

    if (index < 0 || index >= count)
        return "";

    return branches[index].name;
}

Commit* BranchManager::getBranchCommit(int index) const {

    if (index < 0 || index >= count)
        return nullptr;

    return branches[index].head;
}

void BranchManager::sortBranches() {

    // Insertion Sort

    for (int i = 1; i < count; i++) {

        Branch key = branches[i];

        int j = i - 1;

        while (j >= 0 &&
               branches[j].name > key.name) {

            branches[j + 1] = branches[j];

            j--;
        }

        branches[j + 1] = key;
    }
}

void BranchManager::displayBranches() const {

    for (int i = 0; i < count; i++) {

        std::cout << branches[i].name;

        if (branches[i].head != nullptr)
            std::cout << " -> "
                      << branches[i].head->getId();

        std::cout << std::endl;
    }
}
