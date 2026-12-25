#include <iostream>
#ifndef STAGINGAREA_H
#define STAGINGAREA_H
#include "FileInfo.h"
#include "Queue.h"
# include <string>
class StagingArea{
	private:
    Queue<FileInfo> files;
public:
    bool addFile(const FileInfo& file);
    bool containsFile(const std::string& filePath) const;
    bool isEmpty() const;
    int getSize() const;
    void clear();
    void displayStatus() const;
    const Queue<FileInfo>& getFiles() const;	 
};
#endif