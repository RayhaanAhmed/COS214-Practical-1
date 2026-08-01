#include<string>
#include<vector>
#include "Transformation.h"

Transformation::Transformation(std::string name){
    this->name = name;
}

std::string Transformation::getName() const{
    return name;
}

Transformation::~Transformation(){
    
}


DeduplicateStep::DeduplicateStep() : Transformation("dedup"){

}

Transformation* DeduplicateStep::clone() const{
    return new DeduplicateStep();
}

vector<string> DeduplicateStep::apply(vector<string> records){
    std::vector<std::string> outcome;

    for (size_t i = 0; i < records.size(); i++){
        if (outcome.empty() || outcome.back() != records[i]){
            outcome.push_back(records[i]);
        }
    }

    return outcome;
}

AggregateByRegionStep::AggregateByRegionStep() : Transformation("aggregate"){

}

Transformation* AggregateByRegionStep::clone() const{
    return new AggregateByRegionStep();
}

std::vector<std::string> AggregateByRegionStep::apply(std::vector<std::string> records){
    return { "COUNT=" + to_string(records.size()) };
}