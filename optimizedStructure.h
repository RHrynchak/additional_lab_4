#pragma once

#include <shared_mutex>
#include <string>
#include <vector>

class OptimizedStructure{
private:
    std::vector<int> m_fields;
    mutable std::vector<std::shared_mutex> m_mutexes;

public:
    OptimizedStructure( int m ) : m_fields(m, 0), m_mutexes(m) {}
    OptimizedStructure( const OptimizedStructure& ) = delete;
    OptimizedStructure& operator=( const OptimizedStructure& ) = delete;
    ~OptimizedStructure() = default;
    int get( int index ) const;
    void set( int index, int value );
    operator std::string() const;
};