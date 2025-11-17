#include "fileGenerator.h"
#include <fstream>

FileGenerator::FileGenerator( const std::vector<Operation>& operations, const std::vector<double>& probabilities )
    : m_operations( operations ), m_totalProbabilities( probabilities.size() ),
      m_generator(
        [](){
            std::random_device rd;
            std::seed_seq seeds{ rd(), rd(), rd(), rd(), rd(), rd() };
            return std::mt19937( seeds );
        }()
      ),
      m_distribution( 0, 1 )
{
    double sum = 0;
    for ( int i = 0; i < probabilities.size(); ++i ){
        sum += probabilities[i];
        m_totalProbabilities[i] = sum;
    }
}

void FileGenerator::generate( const std::string& filename, int operationsNumber ){
    std::ofstream outputFile( filename );
    for ( int i = 0; i < operationsNumber; ++i ){
        double r = m_distribution( m_generator );
        for ( int j = 0; j < m_totalProbabilities.size(); ++j ){
            if ( r <= m_totalProbabilities[j] ){
                const auto& op = m_operations[j];
                switch ( op.type ){
                    case Operation::READ:
                        outputFile << "read " << op.index << '\n';
                        break;
                    case Operation::WRITE:
                        outputFile << "write " << op.index << " 1" << '\n';
                        break;
                    case Operation::STRING:
                        outputFile << "string" << '\n';
                        break;
                }
                break;
            }
        }
    }
}