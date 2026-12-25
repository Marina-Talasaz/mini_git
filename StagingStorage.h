#ifndef STAGINGSTORAGE_H
#define STAGINGSTORAGE_H
#include <string>
#include <fstream>
#include "StagingArea.h"
using std::ofstream;
using std::ifstream;

class StagingStorage {
private:
    string filePath;
    static bool writeString(ofstream& out, const string& str);
    static bool readString(ifstream& in, string& str);
public:
    StagingStorage(const std::string& path);
    bool save(const StagingArea& staging) const;
    bool load(StagingArea& staging) const;
};

#endif