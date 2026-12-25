#include "CommitSerializer.h"
#include "RepositoryHistory.h"
#include "Commit.h"

#include <fstream>
#include <cstdint>
#include <limits>

using namespace std;

static bool writeString(ofstream& out, const string& value) {

    uint64_t length = value.size();

    out.write(
        reinterpret_cast<const char*>(&length),
        sizeof(length)
    );

    if (length > 0)
        out.write(value.data(), static_cast<streamsize>(length));

    return static_cast<bool>(out);
}

static bool readString(ifstream& in, string& value) {

    uint64_t length = 0;

    in.read(
        reinterpret_cast<char*>(&length),
        sizeof(length)
    );

    if (!in || length > 100000000)
        return false;

    value.resize(static_cast<size_t>(length));

    if (length > 0)
        in.read(&value[0], static_cast<streamsize>(length));

    return static_cast<bool>(in);
}

CommitSerializer::CommitSerializer(const string& path)
    : filePath(path) {
}

bool CommitSerializer::save(
    const RepositoryHistory& history
) const {

    ofstream out(filePath.c_str(), ios::binary | ios::trunc);

    if (!out)
        return false;

    const CommitList& list = history.getCommitList();

    uint64_t count = list.getSize();

    int headId = history.getHEAD() == nullptr
        ? -1
        : history.getHEAD()->getId();

    int nextId = history.getNextCommitId();

    out.write(reinterpret_cast<const char*>(&count), sizeof(count));
    out.write(reinterpret_cast<const char*>(&headId), sizeof(headId));
    out.write(reinterpret_cast<const char*>(&nextId), sizeof(nextId));

    LinkedList::Node* current = list.getHead();

    while (current != nullptr) {

        Commit* commit = current->data;

        int id = commit->getId();

        int parentId = commit->getParent() == nullptr
            ? -1
            : commit->getParent()->getId();

        int parent2Id = commit->getParent2() == nullptr
            ? -1
            : commit->getParent2()->getId();

        int fileCount = commit->getFileCnt();

        out.write(reinterpret_cast<const char*>(&id), sizeof(id));
        out.write(reinterpret_cast<const char*>(&parentId), sizeof(parentId));
        out.write(reinterpret_cast<const char*>(&parent2Id), sizeof(parent2Id));
        out.write(reinterpret_cast<const char*>(&fileCount), sizeof(fileCount));

        if (!writeString(out, commit->getMessage()))
            return false;

        if (!writeString(out, commit->getCommitTime()))
            return false;

        FileInfo* files = commit->getFiles();

        for (int i = 0; i < fileCount; i++) {

            if (!writeString(out, files[i].fileName))
                return false;

            if (!writeString(out, files[i].filePath))
                return false;

            out.write(
                reinterpret_cast<const char*>(&files[i].size),
                sizeof(files[i].size)
            );

            if (!out)
                return false;

            if (!writeString(out, files[i].content))
                return false;
        }

        current = current->next;
    }

    return static_cast<bool>(out);
}

bool CommitSerializer::load(
    RepositoryHistory& history
) const {

    ifstream in(filePath.c_str(), ios::binary);

    if (!in)
        return false;

    uint64_t count = 0;
    int headId = -1;
    int nextId = 1;

    in.read(reinterpret_cast<char*>(&count), sizeof(count));
    in.read(reinterpret_cast<char*>(&headId), sizeof(headId));
    in.read(reinterpret_cast<char*>(&nextId), sizeof(nextId));

    if (!in || count > 1000000 || nextId < 1)
        return false;

    struct ParentInfo {
        Commit* commit;
        int parentId;
        int parent2Id;
    };

    ParentInfo* parents = new ParentInfo[count];

    for (uint64_t i = 0; i < count; i++) {

        int id, parentId, parent2Id, fileCount;

        in.read(reinterpret_cast<char*>(&id), sizeof(id));
        in.read(reinterpret_cast<char*>(&parentId), sizeof(parentId));
        in.read(reinterpret_cast<char*>(&parent2Id), sizeof(parent2Id));
        in.read(reinterpret_cast<char*>(&fileCount), sizeof(fileCount));

        if (!in || id <= 0 || fileCount < 0 || fileCount > 1000000) {
            delete[] parents;
            return false;
        }

        string message, time;

        if (!readString(in, message) || !readString(in, time)) {
            delete[] parents;
            return false;
        }

        FileInfo* files = nullptr;

        if (fileCount > 0)
            files = new FileInfo[fileCount];

        bool valid = true;

        for (int j = 0; j < fileCount; j++) {

            if (!readString(in, files[j].fileName) ||
                !readString(in, files[j].filePath)) {
                valid = false;
                break;
            }

            in.read(
                reinterpret_cast<char*>(&files[j].size),
                sizeof(files[j].size)
            );

            if (!in || files[j].size < 0) {
                valid = false;
                break;
            }

            if (!readString(in, files[j].content)) {
                valid = false;
                break;
            }
        }

        if (!valid) {
            delete[] files;
            delete[] parents;
            return false;
        }

        Commit* commit = new Commit(
            id,
            message,
            time,
            files,
            fileCount
        );

        delete[] files;

        parents[i].commit = commit;
        parents[i].parentId = parentId;
        parents[i].parent2Id = parent2Id;
    }

    // bazsazie ertebate parent ha ba estefade az id
    for (uint64_t i = 0; i < count; i++) {

        Commit* parent1 = nullptr;
        Commit* parent2 = nullptr;

        if (parents[i].parentId != -1) {

            for (uint64_t j = 0; j < count; j++) {
                if (parents[j].commit->getId() == parents[i].parentId) {
                    parent1 = parents[j].commit;
                    break;
                }
            }

            if (parent1 == nullptr) {
                for (uint64_t j = 0; j < count; j++)
                    delete parents[j].commit;

                delete[] parents;
                return false;
            }
        }

        if (parents[i].parent2Id != -1) {

            for (uint64_t j = 0; j < count; j++) {
                if (parents[j].commit->getId() == parents[i].parent2Id) {
                    parent2 = parents[j].commit;
                    break;
                }
            }

            if (parent2 == nullptr) {
                for (uint64_t j = 0; j < count; j++)
                    delete parents[j].commit;

                delete[] parents;
                return false;
            }
        }

        parents[i].commit->setParent(parent1);
        parents[i].commit->setParent2(parent2);
    }

    Commit* loadedHead = nullptr;

    for (uint64_t i = 0; i < count; i++) {
        if (parents[i].commit->getId() == headId) {
            loadedHead = parents[i].commit;
            break;
        }
    }

    if (headId != -1 && loadedHead == nullptr) {
        for (uint64_t i = 0; i < count; i++)
            delete parents[i].commit;

        delete[] parents;
        return false;
    }

    // az inja be bad classe RepositoryHistory Commit ha ro edare mikone
    history.clearHistory();

    for (uint64_t i = 0; i < count; i++)
        history.addLoadedCommit(parents[i].commit);

    history.setHEAD(loadedHead);
    history.setNextCommitId(nextId);

    delete[] parents;

    return true;
}
