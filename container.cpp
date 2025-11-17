#include "container.h"
#include <sstream>  
#include <mutex>        
#include <functional>   

Container::Container() : fields(NUM_FIELDS, 0), mutexes(NUM_FIELDS)
{}

//write oper
void Container::set(size_t index, int value) {
    if (index >= NUM_FIELDS) return;
    std::lock_guard<std::shared_mutex> guard(mutexes[index]);
    fields[index] = value;
}

//read oper
int Container::get(size_t index) {
    if (index >= NUM_FIELDS) return 0;
    std::shared_lock<std::shared_mutex> guard(mutexes[index]);
    return fields[index];
}

Container::operator std::string()
{
    std::shared_lock<std::shared_mutex> lk0(mutexes[0], std::defer_lock);
    std::shared_lock<std::shared_mutex> lk1(mutexes[1], std::defer_lock);
    std::shared_lock<std::shared_mutex> lk2(mutexes[2], std::defer_lock);
    
    std::lock(lk0, lk1, lk2);

    std::stringstream stream;
    stream << "Fields: [";
    for (size_t i = 0; i < NUM_FIELDS; ++i)
    {
        stream << fields[i] << (i == NUM_FIELDS - 1 ? "" : ", ");
    }
    stream << "]";
    return stream.str();
}