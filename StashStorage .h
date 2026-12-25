#ifndef STASHSTORAGE_H
#define STASHSTORAGE_H

#include <string>
#include <fstream>

#include "Stack.h"
#include "Queue.h"
#include "FileInfo.h"

class StashStorage {
private:
    std::string filePath;

    static bool writeString(std::ofstream& out,
                            const std::string& str);

    static bool readString(std::ifstream& in, std::string& str);

public:
    StashStorage(const std::string& path);

    bool save(Stack<Queue<FileInfo>>& stashStack);

    bool load(Stack<Queue<FileInfo>>& stashStack);
};

#endif