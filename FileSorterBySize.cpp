#include <iostream>
#include "FileSorterBySize.h"
#include "QueueIterator.h"
void FileSorterBySize::insertionSortByDigit(FileInfo array[],int n,long long exp) {
    for (int i = 1; i < n; i++) {
        FileInfo current = array[i];
        int currentDigit = (current.size / exp) % 10;
        int j = i - 1;
        while (j >= 0 && (array[j].size / exp) % 10 > currentDigit) {
            array[j + 1] = array[j];
            j--;
        }
        array[j + 1] = current;
    }
}

void FileSorterBySize::sortBySize(Queue<FileInfo>& files) {
    int n = files.getSize();
    if(n<=1) return;
    FileInfo* array = new FileInfo[n];
    QueueIterator<FileInfo> it(files);
    int i = 0;
    while (it.hasNext()) {
        array[i] = it.next();
        i++;
    }
    long long Max = array[0].size;

    for (i = 1; i < n; i++) {
        if (array[i].size > Max)  Max = array[i].size;
    }
long long exp=1;
   while(Max/exp>0) {
        insertionSortByDigit(array, n, exp);
        exp *= 10;
    }

    files.clear();

    for (int i = 0; i < n; i++) {
        files.InsertInQueue(array[i]);
    }

    delete[] array;
}

