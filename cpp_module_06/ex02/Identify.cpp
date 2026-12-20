#include "Identify.hpp"
#include "A.hpp"
#include "B.hpp"
#include "C.hpp"
#include <cstdlib>
#include <exception>
#include <iostream>

Base *generate(void)
{
    const int choice = std::rand() % 3;
    std::cout << "Class " << "ABC"[choice] << " is generated\n";
    if (choice == 0)
        return new A;
    if (choice == 1)
        return new B;
    return new C;
}

void identify(Base *p)
{
    if (dynamic_cast<A *>(p) != NULL)
        std::cout << "Class A is identified\n";
    else if (dynamic_cast<B *>(p) != NULL)
        std::cout << "Class B is identified\n";
    else if (dynamic_cast<C *>(p) != NULL)
        std::cout << "Class C is identified\n";
    else
        std::cout << "Unknown type\n";
}

void identify(Base &p)
{
    try
    {
        (void)dynamic_cast<A &>(p);
        std::cout << "Class A is identified\n";
        return;
    }
    catch (const std::exception &) {}
    try
    {
        (void)dynamic_cast<B &>(p);
        std::cout << "Class B is identified\n";
        return;
    }
    catch (const std::exception &) {}
    try
    {
        (void)dynamic_cast<C &>(p);
        std::cout << "Class C is identified\n";
        return;
    }
    catch (const std::exception &) {}
    std::cout << "Unknown type\n";
}
