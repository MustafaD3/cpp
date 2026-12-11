#include "Serializer.hpp"
#include <cstddef>
#include <iostream>

int main()
{
    Data original;
    original.id = 42;
    original.name = "Module 06";
    original.score = 98.5;

    const uintptr_t raw = Serializer::serialize(&original);
    Data *restored = Serializer::deserialize(raw);
    std::cout << "Original pointer: " << &original << '\n'
              << "Serialized value: " << raw << '\n'
              << "Restored pointer: " << restored << '\n'
              << "Same pointer: " << std::boolalpha
              << (restored == &original) << '\n';
    if (restored != &original)
        return 1;
    std::cout << "Restored data: " << restored->id << ", "
              << restored->name << ", " << restored->score << '\n';
    restored->id = 84;
    std::cout << "Change through restored pointer: " << original.id << '\n';

    Data *nullPointer = NULL;
    const bool nullRoundTrip = Serializer::deserialize(
        Serializer::serialize(nullPointer)) == nullPointer;
    std::cout << "Null round trip: " << nullRoundTrip << '\n';
    return original.id == 84 && nullRoundTrip ? 0 : 1;
}
