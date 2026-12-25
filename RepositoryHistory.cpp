#include "RepositoryHistory.h"

#include <iostream>
#include <fstream>
#include <filesystem>
#include <iterator>

namespace fs = std::filesystem;

RepositoryHistory::RepositoryHistory(const std::string& path)
    : HEAD(nullptr),
      nextCommitId(1),
      repositoryPath(
          fs::absolute(path).lexically_normal().string()
      ) {
}

// Check karadan inke  path dakhel repository hast ya na
bool RepositoryHistory::isSafeAbsolutePath(
    const std::string& filePath
) const {

    fs::path root =
        fs::absolute(repositoryPath).lexically_normal();

    fs::path target =
        fs::absolute(filePath).lexically_normal();

    fs::path relative = target.lexically_relative(root);

    if (relative.empty() || relative == ".")
        return false;

    if (relative.is_absolute())
        return false;

    for (const auto& part : relative) {
        if (part == "..")
            return false;
    }

    return true;
}
// Write file using its absolute path.
bool RepositoryHistory::writeFile(const FileInfo& file) const {

    fs::path path = fs::absolute(file.filePath).lexically_normal();

    if (!isSafeAbsolutePath(path.string()))
        return false;

    try {
        fs::create_directories(path.parent_path());

        std::ofstream out(
            path,
            std::ios::binary | std::ios::trunc
        );

        if (!out)
            return false;

        if (!file.content.empty()) {
            out.write(
                file.content.data(),
                static_cast<std::streamsize>(file.content.size())
            );
        }

        return static_cast<bool>(out);
    }
    catch (...) {
        return false;
    }
}

bool RepositoryHistory::deleteFile(
    const std::string& absolutePath
) const {

    fs::path path =
        fs::absolute(absolutePath).lexically_normal();

    if (!isSafeAbsolutePath(path.string()))
        return false;

    try {
        if (!fs::exists(path))
            return true;

        return fs::remove(path);
    }
    catch (...) {
        return false;
    }
}
// Search in a string array.
static bool containsPath(
    const std::string* paths,
    int count,
    const std::string& value
) {
    for (int i = 0; i < count; i++) {
        if (paths[i] == value)
            return true;
    }

    return false;
}

// Checkout implementation.
bool RepositoryHistory::checkout(
    int id,
    const StagingArea& staging
) {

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

    // Check whether current tracked files were modified.
    if (HEAD != nullptr) {

        FileInfo* currentFiles = HEAD->getFiles();

        for (int i = 0; i < HEAD->getFileCnt(); i++) {

            if (!isSafeAbsolutePath(currentFiles[i].filePath))
                return false;

            fs::path path = currentFiles[i].filePath;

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

    int targetCount = target->getFileCnt();

    int currentCount = HEAD == nullptr
        ? 0
        : HEAD->getFileCnt();

    FileInfo* currentFiles = HEAD == nullptr
        ? nullptr
        : HEAD->getFiles();

    // Validate target paths and detect duplicates.
    std::string* targetPaths = new std::string[targetCount];

    for (int i = 0; i < targetCount; i++) {

        targetPaths[i] =
            fs::absolute(targetFiles[i].filePath).lexically_normal().string();

        if (!isSafeAbsolutePath(targetPaths[i])) {
            delete[] targetPaths;
            return false;
        }

        if (containsPath(targetPaths, i, targetPaths[i])) {
            delete[] targetPaths;
            return false;
        }
    }

    // Collect current paths.
    std::string* currentPaths = new std::string[currentCount];

    for (int i = 0; i < currentCount; i++) {

        currentPaths[i] =
            fs::absolute(currentFiles[i].filePath).lexically_normal().string();

        if (!isSafeAbsolutePath(currentPaths[i])) {
            delete[] targetPaths;
            delete[] currentPaths;
            return false;
        }
    }

    // Create a unique list of all affected paths.
    int maxPaths = targetCount + currentCount;

    std::string* allPaths = new std::string[maxPaths];

    int allCount = 0;

    for (int i = 0; i < currentCount; i++) {

        if (!containsPath(allPaths, allCount, currentPaths[i]))
            allPaths[allCount++] = currentPaths[i];
    }

    for (int i = 0; i < targetCount; i++) {

        if (!containsPath(allPaths, allCount, targetPaths[i]))
            allPaths[allCount++] = targetPaths[i];
    }

    // Backup all affected files.
    struct Backup {
        std::string path;
        std::string content;
        bool existed;
    };

    Backup* backups = new Backup[allCount];

    bool backupSuccess = true;

    for (int i = 0; i < allCount; i++) {

        backups[i].path = allPaths[i];
        backups[i].existed = fs::exists(allPaths[i]);

        if (backups[i].existed) {

            std::ifstream in(allPaths[i], std::ios::binary);

            if (!in) {
                backupSuccess = false;
                break;
            }

            backups[i].content.assign(
                std::istreambuf_iterator<char>(in),
                std::istreambuf_iterator<char>()
            );
        }
    }

    if (!backupSuccess) {
        delete[] backups;
        delete[] allPaths;
        delete[] currentPaths;
        delete[] targetPaths;
        return false;
    }

    // Write target snapshot.
    bool success = true;

    for (int i = 0; i < targetCount; i++) {

        if (!writeFile(targetFiles[i])) {
            success = false;
            break;
        }
    }

    // Delete files that exist in current snapshot but not in target.
    if (success) {

        for (int i = 0; i < currentCount; i++) {

            if (!containsPath(
                    targetPaths,
                    targetCount,
                    currentPaths[i]
                )) {

                if (!deleteFile(currentPaths[i])) {
                    success = false;
                    break;
                }
            }
        }
    }

    // Restore backups if checkout failed.
    if (!success) {

        for (int i = 0; i < allCount; i++) {

            fs::path path = backups[i].path;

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
        delete[] allPaths;
        delete[] currentPaths;
        delete[] targetPaths;

        return false;
    }

    // Checkout succeeded.
    HEAD = target;

    delete[] backups;
    delete[] allPaths;
    delete[] currentPaths;
    delete[] targetPaths;

    std::cout << "Checkout completed successfully." << std::endl;

    return true;
}Path(targetPaths[i])) {
            delete[] targetPaths;
            return false;
        }

        if (containsPath(targetPaths, i, targetPaths[i])) {
            delete[] targetPaths;
            return false;
        }
    }

    // Collect current paths.
    std::string* currentPaths = new std::string[currentCount];

    for (int i = 0; i < currentCount; i++) {

        currentPaths[i] =
            fs::absolute(currentFiles[i].filePath).lexically_normal().string();

        if (!isSafeAbsolutePath(currentPaths[i])) {
            delete[] targetPaths;
            delete[] currentPaths;
            return false;
        }
    }

    // Create a unique list of all affected paths.
    int maxPaths = targetCount + currentCount;

    std::string* allPaths = new std::string[maxPaths];

    int allCount = 0;

    for (int i = 0; i < currentCount; i++) {

        if (!containsPath(allPaths, allCount, currentPaths[i]))
            allPaths[allCount++] = currentPaths[i];
    }

    for (int i = 0; i < targetCount; i++) {

        if (!containsPath(allPaths, allCount, targetPaths[i]))
            allPaths[allCount++] = targetPaths[i];
    }

    // Backup all affected files.
    struct Backup {
        std::string path;
        std::string content;
        bool existed;
    };

    Backup* backups = new Backup[allCount];

    bool backupSuccess = true;

    for (int i = 0; i < allCount; i++) {

        backups[i].path = allPaths[i];
        backups[i].existed = fs::exists(allPaths[i]);

        if (backups[i].existed) {

            std::ifstream in(allPaths[i], std::ios::binary);

            if (!in) {
                backupSuccess = false;
                break;
            }

            backups[i].content.assign(
                std::istreambuf_iterator<char>(in),
                std::istreambuf_iterator<char>()
            );
        }
    }

    if (!backupSuccess) {
        delete[] backups;
        delete[] allPaths;
        delete[] currentPaths;
        delete[] targetPaths;
        return false;
    }

    // Write target snapshot.
    bool success = true;

    for (int i = 0; i < targetCount; i++) {

        if (!writeFile(targetFiles[i])) {
            success = false;
            break;
        }
    }

    // Delete files that exist in current snapshot but not in target.
    if (success) {

        for (int i = 0; i < currentCount; i++) {

            if (!containsPath(
                    targetPaths,
                    targetCount,
                    currentPaths[i]
                )) {

                if (!deleteFile(currentPaths[i])) {
                    success = false;
                    break;
                }
            }
        }
    }

    // Restore backups if checkout failed.
    if (!success) {

        for (int i = 0; i < allCount; i++) {

            fs::path path = backups[i].path;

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
        delete[] allPaths;
        delete[] currentPaths;
        delete[] targetPaths;

        return false;
    }

    // Checkout succeeded.
    HEAD = target;

    delete[] backups;
    delete[] allPaths;
    delete[] currentPaths;
    delete[] targetPaths;

    std::cout << "Checkout completed successfully." << std::endl;

    return true;
}
