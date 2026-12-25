#ifndef GARBAGECOLLECTOR_H
#define GARBAGECOLLECTOR_H

class RepositoryHistory;
class BranchManager;
class UndoManager;
class Commit;

class GarbageCollector {
private:
    Commit** commits;
    bool* marked;
    int count;

    int findIndex(Commit* commit) const;

    void markCommit(Commit* commit);

public:
    GarbageCollector();
    ~GarbageCollector();

    int collect(RepositoryHistory& history,const BranchManager& branches,const UndoManager& undo);
};

#endif
