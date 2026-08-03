#ifndef TRANSFORMATION_H
#define TRANSFORMATION_H
#include<string>
#include<vector>

class Transformation {
    protected:
        std::string name;
    public:
        Transformation(std::string name);
        std::string getName() const;
        virtual Transformation* clone() const = 0;
        virtual std::vector<std::string> apply(std::vector<std::string> records) = 0;
        virtual ~Transformation();
};

#endif
