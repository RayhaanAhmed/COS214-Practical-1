#include "PostgresFactory.h"
#include "BatchPipeline.h"
#include "TransformationRegistry.h"
#include "CheckpointManager.h"
#include "RunCheckpoint.h"
#include <iostream>

int main(){
    // 1. Create a registry for the transformation prototypes.The registry owns these prototypes; every step used later is a clone() of one of them
    TransformationRegistry registry;
    registry.registerStep("dedup", new DeduplicateStep());
    registry.registerStep("aggregate", new AggregateByRegionStep());
    std::cout << "Registered transformation prototypes: dedup, aggregate\n";

    // 2. Create a BatchPipeline backed by a PostgresFactory.
    //Pipeline takes ownership of the factory it is given, so it is responsible for deleting it in its own destructor.
    Pipeline* pipeline = new BatchPipeline(new PostgresFactory());
    std::cout << "Created a BatchPipeline with a PostgresFactory\n";

    // 3. Add cloned steps from the registry (never construct steps directly).
    Transformation* dedupStep = registry.create("dedup");
    Transformation* aggregateStep = registry.create("aggregate");
    if(dedupStep != nullptr){
        pipeline->addStep(dedupStep);
    }

    if(aggregateStep != nullptr){
        pipeline->addStep(aggregateStep);
    }
    std::cout << "Added cloned dedup and aggregate steps to the pipeline\n\n";

    // 4. Create a checkpoint manager to hold recovery snapshots.
    CheckpointManager manager;
    std::cout << "Created a checkpoint manager\n\n";

    // 5. Run the pipeline through its full lifecycle (connect, extract, transform, load)
    std::cout << "Running pipeline...\n";
    pipeline->run();

    RunCheckpoint* checkpoint = pipeline->createCheckpoint();
    std::cout << "\nCheckpoint captured -> stage " << checkpoint->getStage()
              << ", " << checkpoint->getRecords().size() << " record(s)\n";
    manager.save(checkpoint);
    std::cout << "Checkpoint saved to the checkpoint manager\n\n";

    // 6. Clean up everything
    //    - pipeline owns and deletes its factory + steps in ~Pipeline()
    //    - manager owns and deletes every saved checkpoint in ~CheckpointManager()
    //    - registry owns and deletes its prototypes in ~TransformationRegistry()
    delete pipeline;
    std::cout << "Pipeline deleted - engine shutdown complete\n";

    return 0;
}