#include <iostream>
#include "StagingArea.h"
using std::cout;
using std::endl;

void StagingArea::addFile(const FileInfo& file) {
    if (!containsFile(file.filePath)) {
        files.InsertInQueue(file);
    }
}

bool StagingArea::containsFile(const std::string& path) const {
    QueueIterator<FileInfo> it(files);
    while (it.hasNext()) {
    	FileInfo& currentFile=it.next();
    	 if (currentFile.filePath == path) {
            return true;
        }
        currentFile = it.next();
    }

    return false;
}
void StagingArea::displayStatus() const{
	 QueueIterator<FileInfo> it(files);
	 if(isEmpty()) cout<<"StagingArea empty!"<<endl;
	 else{
	 cout<<"Files in Queue: "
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
const Queue<FileInfo>& StaginArea::getFiles() const{
	return files;
}