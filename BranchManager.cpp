#include "BranchManager.h"
#include "Commit.h"

#include <iostream>
#include <stdexcept>

BranchManager::BranchManager()
    : branches(nullptr), count(0), capacity(5) {

    branches = new Branch[capacity];
}

BranchManager::~BranchManager() {
    delete[] branches;
}

void BranchManager::resize(int newCapacity) {

    Branch* newArray = new Branch[newCapacity];

    for (int i = 0; i < count; i++)
        newArray[i] = branches[i];

    delete[] branches;

    branches = newArray;
    capacity = newCapacity;
}

int BranchManager::findIndex(const std::string& name) const {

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
    if (name.empty() || hasBranch(name))
        return false;

    if (count == capacity)
        resize(capacity * 2);

    branches[count++] = Branch(name, head);

    return true;
}

bool BranchManager::deleteBranch(const std::string& name) {

    int index = findIndex(name);

    if (index == -1)
        return false;

    for (int i = index; i < count - 1; i++)
        branches[i] = branches[i + 1];

    count--;

    return true;
}

bool BranchManager::hasBranch(const std::string& name) const {
    return findIndex(name) != -1;
}

Commit* BranchManager::getBranchHead(
    const std::string& name
) const {

    int index = findIndex(name);

    if (index == -1)
        return nullptr;

    return branches[index].head;
}

bool BranchManager::setBranchHead(
    const std::string& name,
    Commit* head
) {
    int index = findIndex(name);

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

BranchManager::Branch* BranchManager::getBranches() {
    return branches;
}

const BranchManager::Branch* BranchManager::getBranches() const {
    return branches;
}

// Insertion Sort
void BranchManager::sortBranches() {

    for (int i = 1; i < count; i++) {

        Branch key = branches[i];
        int j = i - 1;

        while (j >= 0 && branches[j].name > key.name) {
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
            std::cout << " -> " << branches[i].head->getId();

        std::cout << std::endl;
    }
}

void BranchManager::clear(){
	count=0;
}
