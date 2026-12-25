#include <iostream>
#include "StagingArea.h"
#include "QueueIterator.h"
using std::cout;
using std::endl;

bool StagingArea::addFile(const FileInfo& file) {
    QueueIterator<FileInfo> it(files);
    while (it.hasNext()) {
        FileInfo& currentFile = it.next();
        if (currentFile.filePath == file.filePath) {
            currentFile = file;
            return false;
        }
    }
        files.InsertInQueue(file);
        return true;
    
}

bool StagingArea::containsFile(const std::string& path) const {
    QueueIterator<FileInfo> it(files);
    while (it.hasNext()) {
    	FileInfo& currentFile=it.next();
    	 if (currentFile.filePath == path) {
            return true;
        }
    }

    return false;
}
void StagingArea::displayStatus() const{
	 QueueIterator<FileInfo> it(files);
	 if(isEmpty()) cout<<"StagingArea empty!"<<endl;
	 else{
	 cout<<"Files in Queue: "<<endl;
    while (it.hasNext()) {
    	cout<<it.next().fileName<<endl;
    }
}
}
bool StagingArea::isEmpty() const {
    return files.isEmpty();
}

int StagingArea::getSize() const {
    return files.getSize();
}

void StagingArea::clear() {
    files.clear();
}
const Queue<FileInfo>& StagingArea::getFiles() const{
	return files;
}