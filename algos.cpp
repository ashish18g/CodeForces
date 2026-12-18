#include <iostream>
#include <array>

using namespace std;

class Sorting
{

private:
    void merge(int *nums, int *temp, size_t left, size_t mid, size_t right, bool ascending)
    {
        for (size_t i = left; i <= right; i++)
        {
            temp[i] = nums[i];
        }

        size_t i = left;
        size_t j = mid + 1;
        size_t k = left;

        while (i <= mid && j <= right)
        {
            const bool take_left = ascending ? (temp[i] <= temp[j]) : (temp[i] >= temp[j]);
            if (take_left)
                nums[k++] = temp[i++];
            else
                nums[k++] = temp[j++];
        }

        while (i <= mid)
            nums[k++] = temp[i++];
    }

    void mergeSort(int *nums, int *temp, size_t left, size_t right, bool ascending)
    {
        if (left >= right)
        {
            return;
        }

        const size_t mid = left + (right - left) / 2;
        mergeSort(nums, temp, left, mid, ascending);
        mergeSort(nums, temp, mid + 1, right, ascending);
        merge(nums, temp, left, mid, right, ascending);
    }

public:
    static void bubbleSort(int *nums, size_t n)
    {
        int swapped = false;
        do
        {
            swapped = false;
            for (int i = 0; i < n - 1; i++)
            {
                if (nums[i] > nums[i + 1])
                {
                    int temp = nums[i];
                    nums[i] = nums[i + 1];
                    nums[i + 1] = temp;
                    swapped = true;
                }
            }
        } while (swapped);
    };

    void selectionSort(int *nums, size_t n)
    {
        for (int i = 0; i < n - 1; i++)
        {
            for (int j = i + 1; j > 0 && nums[j] < nums[j - 1]; j--)
            {
                int temp = nums[j - 1];
                nums[j - 1] = nums[j];
                nums[j] = temp;
            }
        }
    }

    void mergeSort(int *nums, size_t n)
    {
        if (nums == nullptr || n < 2)
            return;

        int *temp = new int[n]{};
        mergeSort(nums, temp, 0, n - 1, true);
        delete[] temp;
    }
};

int main()
{
    int arr[] = {8, 7, 6, 5, 4, 3, 2};
    Sorting sort;
    sort.mergeSort(arr, sizeof(arr) / sizeof(arr[0]));

    for (int i : arr)
    {
        cout << i << '\n';
    }
}
