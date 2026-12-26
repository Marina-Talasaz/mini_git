#include <iostream>
#include <string>
#include "CommandHandler.h"
#include <sstream>
#include <filesystem>
#include <fstream>
#include <iterator>
namespace fs = std::filesystem;
using namespace std;
using std::endl;
using std::cout;
CommandHandler::CommandHandler()
    : stagingStorage(".minigit/staging.dat"),
      stashStorage(".minigit/stash.dat"),
      history("."),
      commitSerializer(".minigit/commits.dat"),
      branchSerializer(".minigit/branches.dat")  {
    if (initManager.isInitialized(".")) {
    	if (fs::exists(".minigit/staging.dat")) {
        if(!stagingStorage.load(stagingArea))
        cout<<"Failed to load stagin data."<<endl;
    }
    if(fs::exists(".minigit/stash.dat")){
    if(stashStorage.load(stashManager.getStashStack()))
    cout<<"Failed to load stash data."<<endl;
	}
}
}
void CommandHandler::run() {
    string input;
    int sw;
    while (true) {
    	sw=1;
        cout << "> ";
        getline(cin, input);
        if (input == "exit")break;
        if (input.empty())sw=0;
        if(sw==1)executeCommand(input);
    }
}
void CommandHandler::executeCommand(const string& input) {
    stringstream s(input);
    string program;
    string command;
    s >> program;
    s >> command;
    if (program != "minigit") {
        cout << "Invalid program!" << endl;
        return;
    }
    if (command == "init") {
        Init();
    }
    else if (command == "add") {
        string filePath;
        getline(s>>ws,filePath);
        if (filePath.empty()) {
            cout << "Did not added the file path! " << endl;
            return;
        }
     Add(filePath);
    }
    else if (command == "status") {
       Status();
    }
    else if (command == "stash") {
        string operation;
        s >> operation;
        if (operation == "pop") {
            StashPop();
        }
        else if(operation.empty()) {
            Stash();
        }
        else cout<<"Invalid stash operation!"<<endl;
    }
 else {
        cout << "Invalid command!" << endl;
    }
}
void CommandHandler::Init() {
    initManager.initialize(".");
}
void CommandHandler::Add(const string& filePath) {
    bool success;
    bool saved;
    if (!initManager.isInitialized(".")) {
        cout << "Repository is not initialized." << endl;
        return;
    }
    if (!fs::exists(filePath) || !fs::is_regular_file(filePath)) {
        cout << "File does not exist." << endl;
        return;
    }
    FileInfo file;
    file.filePath = fs::absolute(filePath).string();
    file.fileName = fs::path(filePath).filename().string();
    file.size = fs::file_size(filePath);
    ifstream input(filePath, ios::binary);
    if (!input) {
        cout << "Failed to open file." << endl;
        return;
    }
    file.content.assign((istreambuf_iterator<char>(input)),istreambuf_iterator<char>());
success = stagingArea.addFile(file);
 saved = stagingStorage.save(stagingArea);
if (!saved) {
    cout << "Failed to save staging data." << endl;
    return;
}
 cout<<"Saved staging data."<<endl;
if (success)
    cout << "File added to staging area." << endl;
else
    cout << "Updated existing file." << endl;
}
void CommandHandler::Status() {
	    if (!initManager.isInitialized(".")) {
        cout << "Repository is not initialized." << endl;
        return;
    }
    stagingArea.displayStatus();
}
void CommandHandler::Stash() {
	bool stagingSaved,stashSaved;
    if (!initManager.isInitialized(".")) {
        cout << "Repository is not initialized." << endl;
        return;
    }	
    if (stagingArea.isEmpty()) {
        cout << "Staging area is empty." << endl;
    }
    else{
    stashManager.stash(stagingArea);
     stagingSaved = stagingStorage.save(stagingArea);
     stashSaved = stashStorage.save(stashManager.getStashStack());
    if (!stagingSaved || !stashSaved) {
        cout << "Failed to save stash data." << endl;
    }
    else
    cout << "Stash saved successfully." << endl;
}
}
void CommandHandler::StashPop() {
	bool success,stagingSaved,stashSaved;
    if (!initManager.isInitialized(".")) {
        cout << "Repository is not initialized." << endl;
        return;
    }	
    if (stashManager.isEmpty()) {
        cout << "stash is empty." << endl;
        return;
    }
    success = stashManager.stashPop(stagingArea);
    if (!success) {
        cout << "Failed to restore stash to stagin area." << endl;
        return;
    }
    stagingSaved = stagingStorage.save(stagingArea);
    stashSaved = stashStorage.save(stashManager.getStashStack());
    if (!stagingSaved || !stashSaved) {
        cout << "Failed to save restored data." << endl;
    }
    else cout << "Stash restored successfully." << endl;
}

string CommandHandler::getCurrentTime() const {

    time_t now = time(nullptr);

    tm localTime;

#ifdef _WIN32
    localtime_s(&localTime, &now);
#else
    localtime_r(&now, &localTime);
#endif

    stringstream result;

    result << put_time(&localTime, "%Y-%m-%d %H:%M:%S");

    return result.str();
}

bool CommandHandler::saveMetadata() {

    bool commitsSaved = commitSerializer.save(history);

    bool branchesSaved = branchSerializer.save(branchManager);

    return commitsSaved && branchesSaved;
}


void CommandHandler::CommitCommand(const string& message) {

    if (!initManager.isInitialized(".")) {
        cout << "Repository is not initialized." << endl;
        return;
    }

    if (stagingArea.isEmpty()) {
        cout << "Nothing to commit." << endl;
        return;
    }

    Commit* oldHead = history.getHEAD();

    int oldCount = (oldHead == nullptr ? 0 : oldHead->getFileCnt());


    int capacity = oldCount + stagingArea.getSize();

    FileInfo* snapshot = new FileInfo[capacity];

    int snapshotCount = 0;

 
    if (oldHead != nullptr) {

        FileInfo* oldFiles = oldHead->getFiles();

        for (int i = 0; i < oldCount; i++)
            snapshot[snapshotCount++] = oldFiles[i];
    }


    QueueIterator<FileInfo> iterator(stagingArea.getFiles());

    while (iterator.hasNext()) {

        const FileInfo& staged = iterator.next();

        bool found = false;

        for (int i = 0; i < snapshotCount; i++) {

            if (snapshot[i].filePath == staged.filePath) {

                snapshot[i] = staged;
                found = true;
                break;
            }
        }

        if (!found)
            snapshot[snapshotCount++] = staged;
    }

    Commit* newCommit = history.createCommit(
        message,
        getCurrentTime(),
        snapshot,
        snapshotCount,
        oldHead
    );

    delete[] snapshot;

    if (newCommit == nullptr) {
        cout << "Failed to create commit." << endl;
        return;
    }

    history.setHEAD(newCommit);

    // Update branch pointers that referenced the previous HEAD.
    for (int i = 0; i < branchManager.getCount(); i++) {

        string name = branchManager.getBranchName(i);

        if (branchManager.getBranchHead(name) == oldHead)
            branchManager.setBranchHead(name, newCommit);
    }

    if (!saveMetadata()) {
        cout << "Failed to save commit metadata." << endl;
        return;
    }

    stagingArea.clear();

    if (!stagingStorage.save(stagingArea))
        cout << "Warning: staging could not be saved." << endl;

    cout << "Commit created successfully." << endl;
    cout << "Commit ID: " << newCommit->getId() << endl;
}

void CommandHandler::CheckoutCommand(int id) {

    if (!initManager.isInitialized(".")) {
        cout << "Repository is not initialized." << endl;
        return;
    }

    Commit* oldHead = history.getHEAD();

    if (!history.checkout(id, stagingArea)) {
        cout << "Checkout failed." << endl;
        return;
    }

    UndoRecord record(
        UNDO_CHECKOUT,
        "",
        nullptr,
        nullptr,
        oldHead
    );

    undoManager.push(record);

    if (!commitSerializer.save(history)) {
        cout << "Warning: HEAD could not be saved." << endl;
        return;
    }

    cout << "Checkout completed." << endl;
}


void CommandHandler::BranchCommand(
    const string& operation,
    const string& branchName
) {

    if (!initManager.isInitialized(".")) {
    	cout << "Repository is not initialized." << endl;
        return;
    }

    // Display branches.
    if (operation.empty()) {

        branchManager.sortBranches();
        branchManager.displayBranches();

        return;
    }

    // Delete branch.
    if (operation == "-d") {

        if (!branchManager.hasBranch(branchName)) {
            cout << "Branch does not exist." << endl;
            return;
        }

        Commit* oldCommit =
            branchManager.getBranchHead(branchName);

        UndoRecord record(
            UNDO_DELETE_BRANCH,
            branchName,
            oldCommit,
            nullptr,
            history.getHEAD()
        );

        if (!branchManager.deleteBranch(branchName)) {
            cout << "Failed to delete branch." << endl;
            return;
        }

        undoManager.push(record);

        if (!branchSerializer.save(branchManager))
            cout << "Warning: branch data could not be saved." << endl;

        cout << "Branch deleted successfully." << endl;

        return;
    }

    // Create branch.
    if (operation == "create") {

        if (branchManager.hasBranch(branchName)) {
            cout << "Branch already exists." << endl;
            return;
        }

        Commit* current = history.getHEAD();

        if (!branchManager.createBranch(branchName, current)) {
            cout << "Failed to create branch." << endl;
            return;
        }

        UndoRecord record(
            UNDO_CREATE_BRANCH,
            branchName,
            nullptr,
            current,
            history.getHEAD()
        );

        undoManager.push(record);

        if (!branchSerializer.save(branchManager))
            cout << "Warning: branch data could not be saved." << endl;

        cout << "Branch created successfully." << endl;
    }
}


// Merge Sort for Commit Pointers


static void mergeCommitPointers(
    Commit** arr,
    Commit** temp,
    int left,
    int mid,
    int right
) {

    int i = left;
    int j = mid + 1;
    int k = left;

    while (i <= mid && j <= right) {

        if (arr[i]->getCommitTime() <= arr[j]->getCommitTime())
            temp[k++] = arr[i++];

        else
            temp[k++] = arr[j++];
    }

    while (i <= mid)
        temp[k++] = arr[i++];

    while (j <= right)
        temp[k++] = arr[j++];

    for (int x = left; x <= right; x++)
        arr[x] = temp[x];
}

static void mergeSortCommitPointers(
    Commit** arr,
    Commit** temp,
    int left,
    int right
) {

    if (left >= right)
        return;

    int mid = left + (right - left) / 2;

    mergeSortCommitPointers(arr, temp, left, mid);

    mergeSortCommitPointers(arr, temp, mid + 1, right);

    mergeCommitPointers(arr, temp, left, mid, right);
}

void CommandHandler::Log() {

    if (!initManager.isInitialized(".")) {
        cout << "Repository is not initialized." << endl;
        return;
    }

    int count = history.getCommitList().getSize();

    if (count == 0) {
        cout << "No commits yet." << endl;
        return;
    }

    Commit** commits = new Commit*[count];
    Commit** temp = new Commit*[count];

    LinkedList::Node* current =
        history.getCommitList().getHead();

    int index = 0;

    while (current != nullptr && index < count) {

        commits[index++] = current->data;

        current = current->next;
    }

    mergeSortCommitPointers(commits, temp, 0, index - 1);


    for (int i = index - 1; i >= 0; i--) {

        cout << "Commit ID: "
             << commits[i]->getId() << endl;

        cout << "Message: "
             << commits[i]->getMessage() << endl;

        cout << "Date: "
             << commits[i]->getCommitTime() << endl;

        cout << "------------------------" << endl;
    }

    delete[] commits;
    delete[] temp;
}

void CommandHandler::ListFiles() {

    if (!initManager.isInitialized(".")) {
        cout << "Repository is not initialized." << endl;
        return;
    }

    Commit* head = history.getHEAD();

    if (head == nullptr || head->getFileCnt() == 0) {
        cout << "No tracked files." << endl;
        return;
    }

    Queue<FileInfo> files;

    FileInfo* snapshot = head->getFiles();

    for (int i = 0; i < head->getFileCnt(); i++)
        files.InsertInQueue(snapshot[i]);

    FileSorterBySize sorter;

    sorter.sortBySize(files);

    QueueIterator<FileInfo> iterator(files);

    cout << "Files sorted by size:" << endl;

    while (iterator.hasNext()) {

        const FileInfo& file = iterator.next();

        cout << file.filePath
             << " | "
             << file.size
             << " bytes" << endl;
    }
}


void CommandHandler::Undo() {

    if (undoManager.isEmpty()) {
        std::cout << "Nothing to undo." << std::endl;
        return;
    }

    if (undoManager.undo(history, branchManager, stagingArea)) {

        saveMetadata();

        std::cout << "Undo completed successfully."
                  << std::endl;
    }
    else {
        std::cout << "Undo failed." << std::endl;
    }
}



void CommandHandler::GarbageCollect() {

    if (!initManager.isInitialized(".")) {
        cout << "Repository is not initialized." << endl;
        return;
    }

    int removed = garbageCollector.collect(
        history,
        branchManager,
        undoManager
    );

    if (!commitSerializer.save(history)) {
        cout << "Failed to save commit history." << endl;
        return;
    }

    cout << "Garbage collection completed." << endl;
    cout << "Removed commits: " << removed << endl;
}
