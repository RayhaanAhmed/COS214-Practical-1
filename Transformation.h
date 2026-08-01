#ifndef TRANSFORMATION_H
#define TRANSFORMATION_H
#include<string>
#include<vector>

using namespace std;

class Transformation {
    protected:
        string name;
    public:
        Transformation(string name);
        std::string getName() const;
        virtual Transformation* clone() const = 0;
        virtual vector<string> apply(vector<string> records) = 0;
        virtual ~Transformation();
};

class DeduplicateStep : public Transformation {
    public:
        DeduplicateStep();
        Transformation* clone() const;
        vector<string> apply(vector<string> records);
};

class AggregateByRegionStep : public Transformation {
public:
    AggregateByRegionStep();
    Transformation* clone() const;
    vector<string> apply(vector<string> records);
};

#endif
