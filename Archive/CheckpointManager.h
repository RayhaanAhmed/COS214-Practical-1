#ifndef CHECKPOINTMANAGER_H
#define CHECKPOINTMANAGER_H

#include <vector>
#include "RunCheckpoint.h"

class CheckpointManager{
    private:
        std::vector<RunCheckpoint*> history;

    public:
        void save(RunCheckpoint* checkpoint);
        RunCheckpoint* undo();
        ~CheckpointManager();
};

#endif