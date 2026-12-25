#include "RepositoryHistory.h"

#include <iostream>
#include <fstream>
#include <set>
#include <filesystem>

RepositoryHistory::RepositoryHistory(const std::string& path):HEAD(nullptr), nextCommitId(1),repositoryPath(path) {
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


bool RepositoryHistory::checkout(int id,const StagingArea& staging) {
    if (!staging.isEmpty()) {
        std::cout << "Cannot checkout: staging area is not empty."
                  << std::endl;
        return false;
    }

    Commit* target = findCommit(id);

    if (target == nullptr) {
        std::cout << "Commit not found." << std::endl;
        return false;
    }

    if (target == HEAD)
        return true;

    namespace fs = std::filesystem;

    // barrasi taghyirate sabt nashode dar file haye tahte control HEAD
    if (HEAD != nullptr) {

        FileInfo* currentFiles = HEAD->getFiles();

        for (int i = 0; i < HEAD->getFileCnt(); i++) {

            if (!isSafeRelativePath(currentFiles[i].filePath))
                return false;

            fs::path path =
                fs::path(repositoryPath) / currentFiles[i].filePath;

            std::ifstream in(path, std::ios::binary);

            if (!in) {
                std::cout << "Working tree has missing files."
                          << std::endl;
                return false;
            }

            std::string content(
                (std::istreambuf_iterator<char>(in)),
                std::istreambuf_iterator<char>()
            );

            if (content != currentFiles[i].content) {
                std::cout << "Working tree has modified files."
                          << std::endl;
                return false;
            }
        }
    }

    FileInfo* targetFiles = target->getFiles();

    std::set<std::string> targetPaths;
    std::set<std::string> currentPaths;

    for (int i = 0; i < target->getFileCnt(); i++) {

        if (!isSafeRelativePath(targetFiles[i].filePath))
            return false;

        if (!targetPaths.insert(targetFiles[i].filePath).second)
            return false;
    }

    if (HEAD != nullptr) {

        FileInfo* oldFiles = HEAD->getFiles();

        for (int i = 0; i < HEAD->getFileCnt(); i++)
            currentPaths.insert(oldFiles[i].filePath);
    }

    //ghable taghyir file ha backup migirim
    struct Backup {
        std::string path;
        std::string content;
        bool existed;
    };

    int backupCount = 0;

    for (std::set<std::string>::const_iterator it = currentPaths.begin();
         it != currentPaths.end(); ++it) {

        if (targetPaths.find(*it) == targetPaths.end())
            backupCount++;
    }

    backupCount += target->getFileCnt();

    Backup* backups = new Backup[backupCount];
    int used = 0;

    std::set<std::string> allPaths = currentPaths;

    for (std::set<std::string>::const_iterator it = targetPaths.begin();
         it != targetPaths.end(); ++it) {
        allPaths.insert(*it);
    }

    for (std::set<std::string>::const_iterator it = allPaths.begin();
         it != allPaths.end(); ++it) {

        fs::path fullPath =fs::path(repositoryPath) / *it;

        backups[used].path = *it;
        backups[used].existed = fs::exists(fullPath);

        if (backups[used].existed) {

            std::ifstream in(fullPath, std::ios::binary);

            if (!in) {
                delete[] backups;
                return false;
            }

            backups[used].content.assign(
                (std::istreambuf_iterator<char>(in)),
                std::istreambuf_iterator<char>()
            );
        }

        used++;
    }


    bool success = true;

    for (int i = 0; i < target->getFileCnt(); i++) {

        if (!writeFile(targetFiles[i])) {
            success = false;
            break;
        }
    }

    if (success) {

        for (std::set<std::string>::const_iterator it = currentPaths.begin();
             it != currentPaths.end(); ++it) {

            if (targetPaths.find(*it) == targetPaths.end()) {

                if (!deleteFile(*it)) {
                    success = false;
                    break;
                }
            }
        }
    }

    if (!success) {
    	//bargardoondane file ha be vaziate ghabl az Checkout
        for (int i = 0; i < used; i++) {

            fs::path path =
                fs::path(repositoryPath) / backups[i].path;

            if (backups[i].existed) {

                fs::create_directories(path.parent_path());

                std::ofstream out(
                    path,
                    std::ios::binary | std::ios::trunc
                );

                if (out && !backups[i].content.empty()) {
                    out.write(
                        backups[i].content.data(),
                        static_cast<std::streamsize>(
                            backups[i].content.size()
                        )
                    );
                }
            }
            else {
                if (fs::exists(path))
                    fs::remove(path);
            }
        }

        delete[] backups;
        return false;
    }

    delete[] backups;

    HEAD = target;

    std::cout << "Checkout completed successfully."
              << std::endl;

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

void RepositoryHistory::clearHistory() {
    HEAD = nullptr;
    nextCommitId = 1;
    commitList.clear();
}

void RepositoryHistory::addLoadedCommit(Commit* commit) {
    if (commit == nullptr)
        return;

    commitList.addCommit(commit);

    if (commit->getId() >= nextCommitId)
        nextCommitId = commit->getId() + 1;
}

void RepositoryHistory::clearHistory() {
    HEAD = nullptr;
    nextCommitId = 1;
    commitList.clear();
}

void RepositoryHistory::addLoadedCommit(Commit* commit) {

    if (commit == nullptr)
        return;

    commitList.addCommit(commit);

    if (commit->getId() >= nextCommitId)
        nextCommitId = commit->getId() + 1;
}
