#include "ScalarConverter.hpp"
#include <iostream>

int main(int argc, char **argv)
{
    if (argc != 2 || argv[1][0] == '\0')
    {
        std::cout << "Usage: ./convert <arg>\n";
        return 1;
    }
    ScalarConverter::convert(argv[1]);
    return 0;
}
