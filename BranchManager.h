#ifndef BRANCHMANAGER_H
#define BRANCHMANAGER_H

#include <string>
#include "Commit.h"

class BranchManager {
public:
    struct Branch {
        std::string name;
        Commit* head;

        Branch() : head(nullptr) {}

        Branch(const std::string& n, Commit* h)
            : name(n), head(h) {}
    };

private:
    Branch* branches;
    int count;
    int capacity;

    void resize(int newCapacity);

    int findIndex(const std::string& name) const;

public:
    BranchManager();
    ~BranchManager();

    BranchManager(const BranchManager&) = delete;
    BranchManager& operator=(const BranchManager&) = delete;

    bool createBranch(const std::string& name, Commit* head);
    bool deleteBranch(const std::string& name);

    bool hasBranch(const std::string& name) const;

    Commit* getBranchHead(const std::string& name) const;
    bool setBranchHead(const std::string& name, Commit* head);

    int getCount() const;
    std::string getBranchName(int index) const;

    Branch* getBranches();
    const Branch* getBranches() const;

    void sortBranches();
    void displayBranches() const;
    
    void clear();
};

#endif
