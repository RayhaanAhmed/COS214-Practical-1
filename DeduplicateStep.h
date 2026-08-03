#ifndef DEDUPLICATESTEP_H
#define DEDUPLICATESTEP_H
#include "Transformation.h"

class DeduplicateStep : public Transformation{
    public:
        DeduplicateStep();
        Transformation* clone() const;
        std::vector<std::string> apply(vector<std::string> records);
};

#endif