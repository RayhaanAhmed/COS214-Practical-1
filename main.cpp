#include "PostgresFactory.h"
#include "BatchPipeline.h"
#include "TransformationRegistry.h"
#include "CheckpointManager.h"
#include "RunCheckpoint.h"
#include "DeduplicateStep.h"
#include "AggregateByRegionStep.h"
#include <iostream>

int main(){

    TransformationRegistry registry;
    registry.registerStep("dedup", new DeduplicateStep());
    registry.registerStep("aggregate", new AggregateByRegionStep());
    std::cout << "Registered transformation prototypes: dedup, aggregate\n";

    Pipeline* pipeline = new BatchPipeline(new PostgresFactory());
    std::cout << "Created a BatchPipeline with a PostgresFactory\n";

    Transformation* dedupStep = registry.create("dedup");
    Transformation* aggregateStep = registry.create("aggregate");
    if(dedupStep != nullptr){
        pipeline->addStep(dedupStep);
    }

    if(aggregateStep != nullptr){
        pipeline->addStep(aggregateStep);
    }
    std::cout << "Added cloned dedup and aggregate steps to the pipeline\n\n";

    CheckpointManager manager;
    std::cout << "Created a checkpoint manager\n\n";

    std::cout << "Running pipeline\n";
    pipeline->run();

    RunCheckpoint* checkpoint = pipeline->createCheckpoint();
    std::cout << "\nCheckpoint captured -> stage " << checkpoint->getStage()
              << ", " << checkpoint->getRecords().size() << " record(s)\n";
    manager.save(checkpoint);
    std::cout << "Checkpoint saved to the checkpoint manager\n\n";


    delete pipeline;
    std::cout << "Pipeline deleted - engine shutdown complete\n";

    return 0;
}