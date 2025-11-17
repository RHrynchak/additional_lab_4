#pragma once

#include "operation.h"
#include <vector>
#include <random>
#include <string>

class FileGenerator{
private:
    std::vector<Operation> m_operations;
    std::vector<double> m_totalProbabilities;
    std::mt19937 m_generator;
    std::uniform_real_distribution<double> m_distribution;

public:
    FileGenerator( const std::vector<Operation>& operations, const std::vector<double>& probabilities );
    void generate( const std::string& filename, int operationsNumber );
};