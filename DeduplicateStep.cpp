#include<string>
#include<vector>
#include"DeduplicateStep.h"

DeduplicateStep::DeduplicateStep() : Transformation("dedup"){
    
}
 

Transformation* DeduplicateStep::clone() const{
    return new DeduplicateStep();
}

std::vector<std::string> DeduplicateStep::apply(std::vector<std::string> records){
    std::vector<std::string> outcome;

    for (size_t i = 0; i < records.size(); i++){
        if (outcome.empty() || outcome.back() != records[i]){
            outcome.push_back(records[i]);
        }
    }

    return outcome;
}