#ifndef INITMANAGER_H
#define INITMANAGER_H
#include <string>
class InitManager {
public:
    bool initialize(const std::string& repositoryPath);
    bool isInitialized(const std::string& repositoryPath) const;
};
#endif