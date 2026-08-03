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
