#ifndef COMMITSERIALIZER_H
#define COMMITSERIALIZER_H

#include <string>

class RepositoryHistory;

class CommitSerializer {
private:
    std::string filePath;

public:
    explicit CommitSerializer(const std::string& path);

    bool save(const RepositoryHistory& history) const;
    bool load(RepositoryHistory& history) const;
};

#endif
