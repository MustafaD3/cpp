#include "Identify.hpp"
#include "A.hpp"
#include "B.hpp"
#include "C.hpp"
#include <cstddef>
#include <iostream>

int main()
{
    A a;
    B b;
    C c;
    std::cout << "Known A (pointer / reference):\n";
    identify(&a);
    identify(a);
    std::cout << "Known B (pointer / reference):\n";
    identify(&b);
    identify(b);
    std::cout << "Known C (pointer / reference):\n";
    identify(&c);
    identify(c);

    std::cout << "Random instances (pointer / reference):\n";
    for (int i = 0; i < 10; ++i)
    {
        Base *instance = generate();
        identify(instance);
        identify(*instance);
        delete instance;
    }

    Base base;
    std::cout << "Unknown Base (pointer / reference):\n";
    identify(&base);
    identify(base);
    std::cout << "Null pointer:\n";
    identify(NULL);
    return 0;
}
