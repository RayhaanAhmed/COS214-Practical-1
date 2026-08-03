#include <vector>
#include "RunCheckpoint.h"
#include "CheckpointManager.h"

void CheckpointManager::save(RunCheckpoint* checkpoint){
    if(checkpoint == nullptr){
        return; 
    }
    history.push_back(checkpoint);
}

RunCheckpoint* CheckpointManager::undo(){
    if(history.empty()){
        return nullptr;
    }

    RunCheckpoint* last = history.back();
    history.pop_back();
    return last;
}

CheckpointManager::~CheckpointManager(){
    for(size_t i = 0; i < history.size(); i++){
        delete history[i];
    }
    
    history.clear();
}