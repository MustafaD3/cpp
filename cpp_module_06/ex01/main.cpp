#include "Serializer.hpp"
#include <iostream>

int main()
{
    Data original = {42};
    std::cout << "Original Address: " << &original << '\n'
              << "Original Value  : " << original.val << "\n\n";

    const uintptr_t raw = Serializer::serialize(&original);
    std::cout << "Serialized (uintptr_t): " << raw << "\n\n";
    Data *restored = Serializer::deserialize(raw);
    std::cout << "Deserialized Address: " << restored << '\n';
    if (restored != &original)
    {
        std::cout << "\nERROR: Addresses do not match!\n";
        return 1;
    }
    std::cout << "Deserialized Value  : " << restored->val << "\n\n"
              << "SUCCESS: Addresses match!\n";
    return 0;
}
