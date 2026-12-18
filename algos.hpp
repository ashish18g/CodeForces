#pragma once
#include <vector>
#include <cstddef>
#include <utility>
using namespace std;

class Sorting
{
private:
    static void merge(int *nums, int *temp, std::size_t left, std::size_t mid, std::size_t right, bool ascending)
    {
        for (std::size_t i = left; i <= right; ++i)
        {
            temp[i] = nums[i];
        }

        std::size_t i = left;
        std::size_t j = mid + 1;
        std::size_t k = left;

        while (i <= mid && j <= right)
        {
            const bool take_left = ascending ? (temp[i] <= temp[j]) : (temp[i] >= temp[j]);
            if (take_left)
            {
                nums[k++] = temp[i++];
            }
            else
            {
                nums[k++] = temp[j++];
            }
        }

        while (i <= mid)
        {
            nums[k++] = temp[i++];
        }

        while (j <= right)
        {
            nums[k++] = temp[j++];
        }
    }

    static void mergeSort(int *nums, int *temp, std::size_t left, std::size_t right, bool ascending)
    {
        if (left >= right)
        {
            return;
        }

        const std::size_t mid = left + (right - left) / 2;
        mergeSort(nums, temp, left, mid, ascending);
        mergeSort(nums, temp, mid + 1, right, ascending);
        merge(nums, temp, left, mid, right, ascending);
    }

public:
    static void bubbleSort(int *nums, std::size_t n)
    {
        if (nums == nullptr || n < 2)
        {
            return;
        }

        bool swapped = false;
        do
        {
            swapped = false;
            for (std::size_t i = 0; i + 1 < n; ++i)
            {
                if (nums[i] > nums[i + 1])
                {
                    std::swap(nums[i], nums[i + 1]);
                    swapped = true;
                }
            }
        } while (swapped);
    }

    static void insertionSort(int *nums, std::size_t n)
    {
        if (nums == nullptr || n < 2)
        {
            return;
        }

        for (std::size_t i = 1; i < n; ++i)
        {
            const int key = nums[i];
            std::size_t j = i;
            while (j > 0 && nums[j - 1] > key)
            {
                nums[j] = nums[j - 1];
                --j;
            }
            nums[j] = key;
        }
    }

    static void selectionSort(int *nums, std::size_t n)
    {
        if (nums == nullptr || n < 2)
        {
            return;
        }

        for (std::size_t i = 0; i + 1 < n; ++i)
        {
            std::size_t min_idx = i;
            for (std::size_t j = i + 1; j < n; ++j)
            {
                if (nums[j] < nums[min_idx])
                {
                    min_idx = j;
                }
            }
            if (min_idx != i)
            {
                std::swap(nums[i], nums[min_idx]);
            }
        }
    }

    static void mergeSort(int *nums, std::size_t n, bool ascending = true)
    {
        if (nums == nullptr || n < 2)
        {
            return;
        }

        int *temp = new int[n]{};
        mergeSort(nums, temp, 0, n - 1, ascending);
        delete[] temp;
    }
};

class Searching
{
public:
    static size_t linearSearch(int *nums, int target, size_t n)
    {
        for (size_t i = 0; i < n; i++)
            if (nums[i] == target)
                return i;
        return -1;
    }

    static int binarySearch(int *nums, int target, size_t n)
    {
        if (nums == nullptr || nums[0] > target || nums[n - 1] < target)
            return -1;

        size_t left = 0;
        size_t right = n - 1;
        size_t mid = left + (right - left) / 2;
        do
        {
            mid = left + (right - left) / 2;
            if (nums[mid] == target)
                return mid;
            if (nums[mid] > target)
            {
                right = mid - 1;
            }
            else if (nums[mid] < target)
            {
                left = mid + 1;
            }
        } while (left <= right);
        return -1;
    }

    static size_t binaryPlaceSearch(int *nums, int target, size_t n)
    {
        if (nums == nullptr)
            return 0;
        size_t left = 0;
        size_t right = n - 1;
        size_t mid = left + (right - left) / 2;

        if (nums[0] > target)
            return 0;
        if (nums[n - 1] < target)
            return n;
        while (left < right)
        {
            mid = left + (right - left) / 2;

            if (nums[mid] < target)
            {
                left = mid + 1;
            }
            else
            {
                right = mid;
            }
        }

        return left;
    }
};

class Arithmetic
{
public:
    static int gcd(int a, int b)
    {
        if (a < 0)
            a = -a;
        if (b < 0)
            b = -b;

        while (b != 0)
        {
            const int rem = a % b;
            a = b;
            b = rem;
        }
        return a;
    }

    static int lcm(int a, int b)
    {
        if (a == 0 || b == 0)
            return 0;
        return (a / gcd(a, b)) * b;
    }

    static vector<pair<int, int>> primeFactors(int a)
    {
        vector<pair<int, int>> primefactors;
        if (a <= 1)
            return primefactors;

        int count = 0;
        while (a % 2 == 0)
        {
            ++count;
            a /= 2;
        }
        if (count > 0)
        {
            primefactors.emplace_back(2, count);
        }

        for (int d = 3; d <= a / d; d += 2)
        {
            count = 0;
            while (a % d == 0)
            {
                ++count;
                a /= d;
            }
            if (count > 0)
            {
                primefactors.emplace_back(d, count);
            }
        }

        if (a > 1)
            primefactors.emplace_back(a, 1);
        return primefactors;
    }
};