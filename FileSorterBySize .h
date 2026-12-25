#include <iostream>
#ifndef FILESORTERBYSIZE_H
#define FILESORTERBYSIZE_H
#include "FileInfo.h"
#include "Queue.h"
class FileSorterBySize {
public:
    void sortBySize(Queue<FileInfo>& files);
private:
    void insertionSortByDigit( FileInfo array[], int n, long long exp);
};
#endif