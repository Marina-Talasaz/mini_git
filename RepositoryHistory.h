#ifndef REPOSITORYHISTORY_H
#define REPOSITORYHISTORY_H

#include "CommitList.h"

class RepositoryHistory {

private:
    CommitList commitList;
    Commit* HEAD;

    int nextCommitId;

public:
    RepositoryHistory();

    Commit* createCommit(
        const std::string& message,
        const std::string& commitTime,
        FileInfo* files,
        int fileCnt,
        Commit* parent = nullptr,
        Commit* parent2 = nullptr
    );

    Commit* findCommit(int id) const;

    bool checkout(int id);

    Commit* getHEAD() const;

    void setHEAD(Commit* commit);

    int getNextCommitId() const;

    void setNextCommitId(int id);

    CommitList& getCommitList();

    const CommitList& getCommitList() const;

};

#endif
