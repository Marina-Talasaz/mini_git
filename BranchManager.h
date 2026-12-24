#ifndef BRANCHMANAGER_H
#define BRANCHMANAGER_H

#include <string>
#include "Commit.h"

class BranchManager {

private:

    struct Branch {
        std::string name;
        Commit* head;

        Branch();
        Branch(const std::string& name, Commit* head);
    };

    Branch* branches;
    int count;
    int capacity;

    int findBranchIndex(const std::string& name) const;

    void resize();

public:

    BranchManager();
    ~BranchManager();

    BranchManager(const BranchManager&) = delete;
    BranchManager& operator=(const BranchManager&) = delete;

    bool createBranch(const std::string& name, Commit* head);

    bool deleteBranch(const std::string& name);

    bool branchExists(const std::string& name) const;

    Commit* getBranchHead(const std::string& name) const;

    bool setBranchHead(const std::string& name, Commit* head);

    int getCount() const;

    std::string getBranchName(int index) const;

    Commit* getBranchCommit(int index) const;

    void sortBranches();

    void displayBranches() const;

};

#endif
