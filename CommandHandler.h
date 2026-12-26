#ifndef COMMANDHANDLER_H
#define COMMANDHANDLER_H
#include "InitManager.h"
#include "StagingArea.h"
#include "StagingStorage.h"
#include "StashManager.h"
#include "StashStorage.h"
#include "QueueIterator.h"
#include "FileSorterBySize.h"

#include "RepositoryHistory.h"
#include "BranchManager.h"
#include "UndoManager.h"
#include "GarbageCollector.h"
#include "CommitSerializer.h"
#include "BranchSerializer.h"
#include <string>
using std::string;
class CommandHandler {
public:
	CommandHandler();
    void run();
    void executeCommand(const string& command);
private:
	InitManager initManager;
	StagingArea stagingArea;
	StagingStorage stagingStorage;
	StashManager stashManager;
	StashStorage stashStorage;
	RepositoryHistory history;
    BranchManager branchManager;
    UndoManager undoManager;
    GarbageCollector garbageCollector;
    CommitSerializer commitSerializer;
    BranchSerializer branchSerializer;
    
    void Init();
    void Add(const string& filePath);
    void Status();
    void Stash();
    void StashPop();
    void CommitCommand(const std::string& message);
    void CheckoutCommand(int id);
    void BranchCommand(const std::string& operation,const std::string& branchName);
    void Log();
    void ListFiles();
    void Undo();
    void GarbageCollect();
    std::string getCurrentTime() const;
    bool saveMetadata();
};

#endif