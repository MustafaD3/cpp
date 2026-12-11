#include "Data.hpp"

Data::Data() : id(0), name(), score(0.0) {}

Data::Data(const Data &other)
    : id(other.id), name(other.name), score(other.score) {}

Data &Data::operator=(const Data &other)
{
    if (this != &other)
    {
        id = other.id;
        name = other.name;
        score = other.score;
    }
    return *this;
}

Data::~Data() {}
