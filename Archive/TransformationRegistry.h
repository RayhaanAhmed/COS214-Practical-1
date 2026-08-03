#ifndef TRANSFORMATION_REGISTRY_H
#define TRANSFORMATION_REGISTRY_H
#include <map>
#include <string>
#include "Transformation.h"

using namespace std;

class TransformationRegistry {
    private:
        map<string, Transformation*> prototypes;
    public:
        void registerStep(string key, Transformation* prototype);
        Transformation* create(string key);
        ~TransformationRegistry();
};

#endif