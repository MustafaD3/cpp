#include "iter.hpp"
#include <iostream>
#include <string>

template <typename T>
void print(const T &value)
{
    std::cout << value << std::endl;
}

void increment(int &value)
{
    ++value;
}

int main()
{
    int numbers[] = {0, 1, 2, 3, 4};
    const std::string words[] = {"Hello", "World"};

    std::cout << "Before increment:" << std::endl;
    iter(numbers, 5, print);

    iter(numbers, 5, increment);
    std::cout << "After increment:" << std::endl;
    iter(numbers, 5, print<int>);

    std::cout << "Const strings:" << std::endl;
    iter(words, 2, print);
    return 0;
}
