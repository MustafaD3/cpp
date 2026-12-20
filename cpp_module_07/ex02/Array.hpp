#ifndef ARRAY_HPP
#define ARRAY_HPP

#include <cstddef>
#include <stdexcept>

template <typename T>
class Array
{
private:
    T *_data;
    unsigned int _size;

    void checkIndex(std::size_t index) const
    {
        if (index >= _size)
            throw std::out_of_range("Array index out of bounds");
    }

public:
    Array(unsigned int n = 0) : _data(n ? new T[n]() : NULL), _size(n)
    {
    }

    Array(const Array &other) : _data(NULL), _size(0)
    {
        try
        {
            *this = other;
        }
        catch (...)
        {
            delete[] _data;
            throw;
        }
    }

    Array &operator=(const Array &other)
    {
        if (this == &other)
            return *this;

        T *newData = other._size ? new T[other._size]() : NULL;
        delete[] _data;
        _data = newData;
        _size = other._size;

        for (unsigned int i = 0; i < _size; ++i)
            _data[i] = other._data[i];
        return *this;
    }

    ~Array()
    {
        delete[] _data;
    }

    T &operator[](std::size_t index)
    {
        checkIndex(index);
        return _data[index];
    }

    const T &operator[](std::size_t index) const
    {
        checkIndex(index);
        return _data[index];
    }

    unsigned int size() const
    {
        return _size;
    }
};

#endif
