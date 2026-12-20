#ifndef ITER_HPP
#define ITER_HPP

#include <cstddef>

template <typename T, typename F>
void iter(T *array, const std::size_t length, F function)
{
    for (std::size_t i = 0; i < length; ++i)
        function(array[i]);
}

// Deduce print<T> from the array when the caller passes just print.
template <typename T>
void iter(const T *array, const std::size_t length, void (&function)(const T &))
{
    iter(array, length, &function);
}

#endif
