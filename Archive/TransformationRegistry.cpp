#include <map>
#include <string>
#include "TransformationRegistry.h"

void TransformationRegistry::registerStep(std::string key, Transformation* prototype){
    if (prototype == nullptr){
        return;
    }
   
    if (prototypes.count(key) > 0){
        delete prototypes[key];
    }

    prototypes[key] = prototype;
}

Transformation* TransformationRegistry::create(std::string key) {
    if (prototypes.count(key) == 0){
       return nullptr;
    }

    return prototypes[key]->clone();
}

TransformationRegistry::~TransformationRegistry() {
    for (std::map<std::string, Transformation*>::iterator it = prototypes.begin(); it != prototypes.end(); it++){
        delete it->second;
    }
    prototypes.clear();
}