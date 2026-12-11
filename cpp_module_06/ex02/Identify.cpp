#include "Identify.hpp"
#include "A.hpp"
#include "B.hpp"
#include "C.hpp"
#include <cstdlib>
#include <ctime>
#include <iostream>

Base *generate(void)
{
    static bool seeded = false;
    if (!seeded)
    {
        std::srand(static_cast<unsigned int>(std::time(NULL)));
        seeded = true;
    }
    const int choice = std::rand() % 3;
    if (choice == 0)
        return new A;
    if (choice == 1)
        return new B;
    return new C;
}

void identify(Base *p)
{
    if (dynamic_cast<A *>(p) != NULL)
        std::cout << "A\n";
    else if (dynamic_cast<B *>(p) != NULL)
        std::cout << "B\n";
    else if (dynamic_cast<C *>(p) != NULL)
        std::cout << "C\n";
    else
        std::cout << "Unknown type\n";
}

void identify(Base &p)
{
    try
    {
        (void)dynamic_cast<A &>(p);
        std::cout << "A\n";
        return;
    }
    catch (...) {}
    try
    {
        (void)dynamic_cast<B &>(p);
        std::cout << "B\n";
        return;
    }
    catch (...) {}
    try
    {
        (void)dynamic_cast<C &>(p);
        std::cout << "C\n";
        return;
    }
    catch (...) {}
    std::cout << "Unknown type\n";
}
