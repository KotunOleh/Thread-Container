#pragma once

#include <string>
#include <vector>
#include <shared_mutex>


constexpr size_t NUM_FIELDS = 3;

class Container
{
public:
    Container();

    Container(const Container &) = delete;
    Container &operator=(const Container &) = delete;

    void set(size_t index, int value);
    int get(size_t index);

    operator std::string();

private:
    std::vector<int> fields;
    std::vector<std::shared_mutex> mutexes;
};