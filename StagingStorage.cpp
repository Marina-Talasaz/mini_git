#include "StagingStorage.h"
#include "QueueIterator.h"
#include <fstream>
#include <cstdint>
#include <limits>
using namespace std;
using std::cout;
using std::endl;
StagingStorage::StagingStorage(const string& path) {
    filePath = path;
}

bool StagingStorage::writeString(ofstream& out, const string& str) {
    uint64_t length = str.size();
    out.write(reinterpret_cast<const char*>(&length),sizeof(length));
    if (length > 0) {
        out.write(str.data(), length);
    }
    return static_cast<bool>(out);
}

bool StagingStorage::readString(ifstream& in, string& str) {
    uint64_t length = 0;
    in.read(reinterpret_cast<char*>(&length),sizeof(length));
    if (!in || length > 100000000) {
    	cout<<"Failed reading from storage! "<<endl;
        return false;
    }
    str.resize(static_cast<size_t>(length));
    if (length > 0) {
        in.read(&str[0], static_cast<streamsize>(length));
    }
    return static_cast<bool>(in);
}
bool StagingStorage::save(const StagingArea& staging) const {
    ofstream out(filePath.c_str(),ios::binary | ios::trunc);
    if (!out) {
    	cout<<"Failed at opening file!"<<endl;
        return false;
    }
    uint64_t count = staging.getSize();
    out.write(reinterpret_cast<const char*>(&count), sizeof(count));
    QueueIterator<FileInfo> it(staging.getFiles());
    while (it.hasNext()) {
        const FileInfo& file = it.next();
        if (!writeString(out, file.fileName)){
        	cout<<"Failed at saving data!"<<endl;
                    return false;	
		}
        if (!writeString(out, file.filePath)){
           	cout<<"Failed at saving data!"<<endl;
                    return false;     	
		}
        out.write(reinterpret_cast<const char*>(&file.size), sizeof(file.size));
        if (!out){
        	cout<<"Failed at saving data!"<<endl;
                    return false;
		}
        if (!writeString(out, file.content)){
         	cout<<"Failed at saving data!"<<endl;
                    return false;
		}
    }
    return static_cast<bool>(out);
}
bool StagingStorage::load(StagingArea& staging) const {
    ifstream in(filePath.c_str(), ios::binary);
    if (!in){
    	cout<<"Failed at opening file!"<<endl;
                    return false;
	}
    uint64_t fileCount = 0;
    in.read(reinterpret_cast<char*>(&fileCount), sizeof(fileCount));
    if (!in || fileCount > 100000){
    		cout<<"Failed at opening file!"<<endl;
                    return false;
	}
    Queue<FileInfo> tempQueue;

    for (uint64_t i = 0; i < fileCount; i++) {
        FileInfo file;
        if (!readString(in, file.fileName)){
        		cout<<"Failed at loading data!"<<endl;
                    return false;
		}
        if (!readString(in, file.filePath)){
        		cout<<"Failed at loading data!"<<endl;
                    return false;
		}
        in.read(reinterpret_cast<char*>(&file.size), sizeof(file.size));
        if (!in || file.size < 0){
        		cout<<"Failed at loading data!"<<endl;
                    return false;
		}
        if (!readString(in, file.content)){
        		cout<<"Failed at loading data!"<<endl;
                    return false;
		}
        tempQueue.InsertInQueue(file);
    }
    staging.clear();
    QueueIterator<FileInfo> it(tempQueue);
    while (it.hasNext()) {
        staging.addFile(it.next());
    }
    return true;
}
