#include "BranchSerializer.h"
#include "BranchManager.h"
#include "RepositoryHistory.h"
#include "Commit.h"

#include <fstream>
#include <cstdint>

using namespace std;

static bool writeBranchString(ofstream& out,const string& value) {
    uint64_t length = value.size();

    out.write(
        reinterpret_cast<const char*>(&length),
        sizeof(length)
    );

    if (length > 0)
        out.write(value.data(), static_cast<streamsize>(length));

    return static_cast<bool>(out);
}

static bool readBranchString(ifstream& in,string& value) {
    uint64_t length = 0;

    in.read(
        reinterpret_cast<char*>(&length),
        sizeof(length)
    );

    if (!in || length > 1000000)
        return false;

    value.resize(static_cast<size_t>(length));

    if (length > 0)
        in.read(&value[0], static_cast<streamsize>(length));

    return static_cast<bool>(in);
}

BranchSerializer::BranchSerializer(const string& path)
    : filePath(path) {
}

bool BranchSerializer::save(const BranchManager& branches) const {

    ofstream out(filePath.c_str(), ios::binary | ios::trunc);

    if (!out)
        return false;

    uint64_t count = branches.getCount();

    out.write(
        reinterpret_cast<const char*>(&count),
        sizeof(count)
    );

    const BranchManager::Branch* array = branches.getBranches();

    for (int i = 0; i < branches.getCount(); i++) {

        if (!writeBranchString(out, array[i].name))
            return false;

        int commitId = array[i].head == nullptr
            ? -1
            : array[i].head->getId();

        out.write(
            reinterpret_cast<const char*>(&commitId),
            sizeof(commitId)
        );

        if (!out)
            return false;
    }

    return static_cast<bool>(out);
}

bool BranchSerializer::load(BranchManager& branches,const RepositoryHistory& history) const {

    ifstream in(filePath.c_str(), ios::binary);

    if (!in)
        return false;

    uint64_t count = 0;

    in.read(
        reinterpret_cast<char*>(&count),
        sizeof(count)
    );

    if (!in || count > 100000)
        return false;

    struct LoadedBranch {
        string name;
        int commitId;
    };

    LoadedBranch* temp = new LoadedBranch[count];

    for (uint64_t i = 0; i < count; i++) {

        if (!readBranchString(in, temp[i].name)) {
            delete[] temp;
            return false;
        }

        in.read(
            reinterpret_cast<char*>(&temp[i].commitId),
            sizeof(temp[i].commitId)
        );

        if (!in || temp[i].name.empty() || temp[i].commitId < -1) {
            delete[] temp;
            return false;
        }

        if (temp[i].commitId != -1 &&
            history.findCommit(temp[i].commitId) == nullptr) {
            delete[] temp;
            return false;
        }

        for (uint64_t j = 0; j < i; j++) {
            if (temp[j].name == temp[i].name) {
                delete[] temp;
                return false;
            }
        }
    }

    // faghat bad az barrasi branches taghyir mikone
    branches.clear();

    for (uint64_t i = 0; i < count; i++) {

        Commit* commit = nullptr;

        if (temp[i].commitId != -1)
            commit = history.findCommit(temp[i].commitId);

        if (!branches.createBranch(temp[i].name, commit)) {
            branches.clear();
            delete[] temp;
            return false;
        }
    }

    delete[] temp;

    return true;
}
