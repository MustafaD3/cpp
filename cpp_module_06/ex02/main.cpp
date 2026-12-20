#include "Identify.hpp"
#include <cstdlib>
#include <ctime>

int main()
{
    std::srand(static_cast<unsigned int>(std::time(NULL)));
    Base *instance = generate();
    identify(*instance);
    identify(instance);
    delete instance;
    return 0;
}
