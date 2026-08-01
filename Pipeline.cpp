#include "Pipeline.h"
#include <iostream>

Pipeline::Pipeline(ConnectorFactory* factory) : stage(0) {}

void Pipeline::addStep(Transformation* step){
    if (step == nullptr){
        return;
    }
    steps.push_back(step);//append new number to end 
}

Pipeline::~Pipeline() {
    delete factory;
    for (Transformation* step : steps){
        delete step;
    }
}

void Pipeline::run() {
    connect();
    extract();
    transform();
    load();
}

void Pipeline::connect(){
    Connector* connector = factory->createConnector();
    std::cout << "Connecting to " << connector->getSource() << "\n";
    stage = 1;
    delete connector;
}

void Pipeline::transform(){
    for (Transformation* step : steps){
        records = step->apply(records);
    }
    stage = 3;
}

