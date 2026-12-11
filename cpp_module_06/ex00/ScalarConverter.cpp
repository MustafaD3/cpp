#include "ScalarConverter.hpp"
#include <cctype>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <limits>
#include <locale>
#include <sstream>

ScalarConverter::ScalarConverter() {}
ScalarConverter::ScalarConverter(const ScalarConverter &other) { (void)other; }
ScalarConverter &ScalarConverter::operator=(const ScalarConverter &other)
{
    (void)other;
    return *this;
}
ScalarConverter::~ScalarConverter() {}

namespace
{
    enum LiteralType { INVALID, CHARACTER, INTEGER, FLOAT, DOUBLE };

    bool isDigit(char c)
    {
        return c >= '0' && c <= '9';
    }

    bool isPrintable(char c)
    {
        return std::isprint(static_cast<unsigned char>(c)) != 0;
    }

    LiteralType detectType(const std::string &s)
    {
        if (s.empty())
            return INVALID;
        if (s.size() == 1 && !isDigit(s[0]) && isPrintable(s[0]))
            return CHARACTER;
        if (s.size() == 3 && s[0] == '\'' && s[2] == '\''
            && isPrintable(s[1]) && s[1] != '\'' && s[1] != '\\')
            return CHARACTER;
        if (s == "nanf" || s == "+inff" || s == "-inff")
            return FLOAT;
        if (s == "nan" || s == "+inf" || s == "-inf")
            return DOUBLE;

        std::string::size_type i = 0;
        if (s[i] == '+' || s[i] == '-')
            ++i;
        bool digits = false;
        while (i < s.size() && isDigit(s[i]))
        {
            digits = true;
            ++i;
        }
        bool floating = false;
        if (i < s.size() && s[i] == '.')
        {
            floating = true;
            ++i;
            while (i < s.size() && isDigit(s[i]))
            {
                digits = true;
                ++i;
            }
        }
        if (!digits)
            return INVALID;
        if (i < s.size() && (s[i] == 'e' || s[i] == 'E'))
        {
            floating = true;
            ++i;
            if (i < s.size() && (s[i] == '+' || s[i] == '-'))
                ++i;
            const std::string::size_type start = i;
            while (i < s.size() && isDigit(s[i]))
                ++i;
            if (start == i)
                return INVALID;
        }
        if (i == s.size())
            return floating ? DOUBLE : INTEGER;
        if (floating && i + 1 == s.size() && s[i] == 'f')
            return FLOAT;
        return INVALID;
    }

    template <typename T>
    bool parseNumber(const std::string &s, T &value)
    {
        std::istringstream input(s);
        input.imbue(std::locale::classic());
        input >> std::noskipws >> value;
        return !input.fail() && input.eof();
    }

    void printImpossible()
    {
        std::cout << "char: impossible\nint: impossible\n"
                  << "float: impossible\ndouble: impossible\n";
    }

    template <typename T>
    std::string formatFloating(T value)
    {
        if (value != value)
            return "nan";
        if (value == std::numeric_limits<T>::infinity())
            return "+inf";
        if (value == -std::numeric_limits<T>::infinity())
            return "-inf";
        std::ostringstream output;
        output.imbue(std::locale::classic());
        output << std::setprecision(std::numeric_limits<T>::digits10 + 2)
               << value;
        std::string result = output.str();
        if (result.find('.') == std::string::npos)
        {
            const std::string::size_type exponent = result.find_first_of("eE");
            if (exponent == std::string::npos)
                result += ".0";
            else
                result.insert(exponent, ".0");
        }
        return result;
    }

    template <typename T>
    void printConversions(T value)
    {
        // Widen only for range checks; every result is cast from the source type.
        const long double wide = static_cast<long double>(value);
        const bool finite = wide == wide
            && wide <= std::numeric_limits<long double>::max()
            && wide >= -std::numeric_limits<long double>::max();
        long double truncated = 0;
        if (finite)
            truncated = wide < 0 ? std::ceil(wide) : std::floor(wide);

        std::cout << "char: ";
        if (!finite || truncated < std::numeric_limits<char>::min()
            || truncated > std::numeric_limits<char>::max())
            std::cout << "impossible\n";
        else
        {
            const char character = static_cast<char>(value);
            if (isPrintable(character))
                std::cout << '\'' << character << "'\n";
            else
                std::cout << "Non displayable\n";
        }

        std::cout << "int: ";
        if (!finite || truncated < std::numeric_limits<int>::min()
            || truncated > std::numeric_limits<int>::max())
            std::cout << "impossible\n";
        else
            std::cout << static_cast<int>(value) << '\n';

        std::cout << "float: ";
        if (finite && (wide > std::numeric_limits<float>::max()
            || wide < -std::numeric_limits<float>::max()))
            std::cout << "impossible\n";
        else
            std::cout << formatFloating(static_cast<float>(value)) << "f\n";
        std::cout << "double: "
                  << formatFloating(static_cast<double>(value)) << '\n';
    }

    template <typename T>
    void convertFloating(const std::string &s)
    {
        T value = 0;
        if (s == "nan" || s == "nanf")
            value = std::numeric_limits<T>::quiet_NaN();
        else if (s == "+inf" || s == "+inff")
            value = std::numeric_limits<T>::infinity();
        else if (s == "-inf" || s == "-inff")
            value = -std::numeric_limits<T>::infinity();
        else
        {
            std::string number = s;
            if (number[number.size() - 1] == 'f')
                number.erase(number.size() - 1);
            if (!parseNumber(number, value))
            {
                printImpossible();
                return;
            }
        }
        printConversions(value);
    }
}

void ScalarConverter::convert(const std::string &literal)
{
    const LiteralType type = detectType(literal);
    if (type == CHARACTER)
        printConversions(literal.size() == 1 ? literal[0] : literal[1]);
    else if (type == INTEGER)
    {
        int value = 0;
        if (parseNumber(literal, value))
            printConversions(value);
        else
            printImpossible();
    }
    else if (type == FLOAT)
        convertFloating<float>(literal);
    else if (type == DOUBLE)
        convertFloating<double>(literal);
    else
        printImpossible();
}
