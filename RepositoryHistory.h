#ifndef REPOSITORYHISTORY_H
#define REPOSITORYHISTORY_H

#include <string>
#include "CommitList.h"
#include "StagingArea.h"

class RepositoryHistory {
private:
    CommitList commitList;
    Commit* HEAD;
    int nextCommitId;
    std::string repositoryPath;

    bool writeFile(const FileInfo& file) const;
    bool deleteFile(const std::string& absolutePath) const;
    bool isSafeAbsolutePath(const std::string& path) const;

public:
    explicit RepositoryHistory(const std::string& path);

    Commit* createCommit(
        const std::string& message,
        const std::string& commitTime,
        const FileInfo* files,
        int fileCnt,
        Commit* parent = nullptr,
        Commit* parent2 = nullptr
    );

    Commit* findCommit(int id) const;

    bool checkout(int id, const StagingArea& staging);

    Commit* getHEAD() const;
    void setHEAD(Commit* commit);

    int getNextCommitId() const;
    void setNextCommitId(int id);

    CommitList& getCommitList();
    const CommitList& getCommitList() const;

    std::string getRepositoryPath() const;

    void clearHistory();
    void addLoadedCommit(Commit* commit);
};

#endif
