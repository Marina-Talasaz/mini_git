#ifndef BRANCHSERIALIZER_H
#define BRANCHSERIALIZER_H

#include <string>

class BranchManager;
class RepositoryHistory;

class BranchSerializer {
private:
    std::string filePath;

public:
    explicit BranchSerializer(const std::string& path);

    bool save(const BranchManager& branches) const;

    bool load(
        BranchManager& branches,
        const RepositoryHistory& history
    ) const;
};

#endif
