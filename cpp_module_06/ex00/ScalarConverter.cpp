#include "ScalarConverter.hpp"
#include <cctype>
#include <cfloat>
#include <climits>
#include <iomanip>
#include <iostream>
#include <sstream>

ScalarConverter::ScalarConverter() {}
ScalarConverter::ScalarConverter(const ScalarConverter &) {}
ScalarConverter &ScalarConverter::operator=(const ScalarConverter &)
{
    return *this;
}
ScalarConverter::~ScalarConverter() {}

static void printSpecial(const std::string &value)
{
    std::cout << "char: impossible\nint: impossible\n"
              << "float: " << value << "f\ndouble: " << value << '\n';
}

static bool readValue(const std::string &s, double &value)
{
    if (s.empty())
        return false;
    if (s.size() == 1 && std::isprint(static_cast<unsigned char>(s[0]))
        && !std::isdigit(static_cast<unsigned char>(s[0])))
    {
        value = static_cast<double>(s[0]);
        return true;
    }

    if (s.find_first_not_of("0123456789+-.eEfF") != std::string::npos)
        return false;
    const char last = s[s.size() - 1];
    if (last == 'f' || last == 'F')
    {
        std::istringstream input(s.substr(0, s.size() - 1));
        float f;
        if (!(input >> f) || !input.eof())
            return false;
        value = static_cast<double>(f);
        return true;
    }
    if (s.find_first_of(".eE") == std::string::npos)
    {
        std::istringstream input(s);
        int i;
        if (input >> i && input.eof())
        {
            value = static_cast<double>(i);
            return true;
        }
    }
    std::istringstream input(s);
    return (input >> value) && input.eof();
}

void ScalarConverter::convert(const std::string &literal)
{
    if (literal == "nan" || literal == "nanf")
        return printSpecial("nan");
    if (literal == "+inf" || literal == "+inff" || literal == "inf" || literal == "inff")
        return printSpecial("+inf");
    if (literal == "-inf" || literal == "-inff")
        return printSpecial("-inf");

    double value;
    if (!readValue(literal, value))
    {
        std::cout << "char: impossible\nint: impossible\n"
                  << "float: impossible\ndouble: impossible\n";
        return;
    }

    std::cout << "char: ";
    if (value <= CHAR_MIN - 1.0 || value >= CHAR_MAX + 1.0)
        std::cout << "impossible\n";
    else
    {
        const char c = static_cast<char>(value);
        if (std::isprint(static_cast<unsigned char>(c)))
            std::cout << '\'' << c << "'\n";
        else
            std::cout << "Non displayable\n";
    }

    const bool fitsInt = value > INT_MIN - 1.0 && value < INT_MAX + 1.0;
    if (fitsInt)
        std::cout << "int: " << static_cast<int>(value) << '\n';
    else
        std::cout << "int: impossible\n";

    std::ostringstream out;
    if (fitsInt && value == static_cast<int>(value))
        out << std::fixed << std::setprecision(1);

    if (value < -FLT_MAX || value > FLT_MAX)
        out << "float: impossible\n";
    else
        out << "float: " << static_cast<float>(value) << "f\n";

    out << "double: " << value << '\n';
    std::cout << out.str();
}
