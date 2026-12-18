#include "algos.hpp"

#include <cstddef>
#include <iostream>

int main()
{
    int arr[] = {8, 7, 6, 5, 4, 3, 2};
    const std::size_t n = sizeof(arr) / sizeof(arr[0]);

    Sorting::mergeSort(arr, n);

    for (std::size_t i = 0; i < n; ++i)
    {
        std::cout << arr[i] << (i + 1 < n ? ' ' : '\n');
    }

    return 0;
}