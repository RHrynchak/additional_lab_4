#include "optimizedStructure.h"
#include <mutex>
#include <sstream>

int OptimizedStructure::get( int index ) const{
    std::shared_lock<std::shared_mutex> lock( m_mutexes[index] );
    return m_fields[index];
}

void OptimizedStructure::set( int index, int value ){
    std::unique_lock<std::shared_mutex> lock( m_mutexes[index] );
    m_fields[index] = value;
}

OptimizedStructure::operator std::string() const{
    std::shared_lock<std::shared_mutex> lock0(m_mutexes[0], std::defer_lock);
    std::shared_lock<std::shared_mutex> lock1(m_mutexes[1], std::defer_lock);
    std::lock(lock0, lock1);
    return std::to_string(m_fields[0]) + " " + std::to_string(m_fields[1]);
}