#include "Array.hpp"
#include <iostream>
#include <string>

template <typename T>
void printArray(const char *label, const Array<T> &array)
{
    std::cout << label;
    for (unsigned int i = 0; i < array.size(); ++i)
        std::cout << " " << array[i];
    std::cout << std::endl;
}

static void testIndex(const Array<int> &numbers, int index)
{
    std::cout << "Index " << index << ": ";
    try
    {
        std::cout << numbers[index] << std::endl;
    }
    catch (const std::exception &e)
    {
        std::cout << e.what() << std::endl;
    }
}

int main()
{
    Array<int> empty;
    std::cout << "Empty size: " << empty.size() << std::endl;

    Array<int> numbers(3);
    printArray("Default values:", numbers);
    numbers[0] = 42;
    testIndex(numbers, 0);
    testIndex(numbers, -2);
    testIndex(numbers, numbers.size());

    Array<std::string> original(2);
    original[0] = "red";
    original[1] = "blue";

    const Array<std::string> copy(original);
    Array<std::string> assigned;
    assigned = original;

    original[0] = "green";
    assigned[1] = "black";
    printArray("Original:", original);
    printArray("Copy:", copy);
    printArray("Assigned:", assigned);
    return 0;
}
