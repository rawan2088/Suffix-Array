template <class T, class Compare>
void Merge(T *arr, T *temp, int left, int middle, int right, Compare compare)
{
    int i = left;
    int j = middle + 1;
    int k = left;

    while (i <= middle && j <= right)
    {
        // Taking the left item when the items are equal keeps the sort stable.
        if (compare(arr[j], arr[i]))
        {
            temp[k] = arr[j];
            j++;
        }
        else
        {
            temp[k] = arr[i];
            i++;
        }
        k++;
    }

    while (i <= middle)
    {
        temp[k] = arr[i];
        i++;
        k++;
    }

    while (j <= right)
    {
        temp[k] = arr[j];
        j++;
        k++;
    }

    for (i = left; i <= right; i++)
    {
        arr[i] = temp[i];
    }
}

template <class T, class Compare>
void MergeSortRecursive(T *arr, T *temp, int left, int right, Compare compare)
{
    if (left >= right)
        return;

    int middle = left + (right - left) / 2;

    MergeSortRecursive(arr, temp, left, middle, compare);
    MergeSortRecursive(arr, temp, middle + 1, right, compare);

    Merge(arr, temp, left, middle, right, compare);
}

// Sorts arr[0..n-1] in ascending order according to compare.
// compare(a, b) must return true when a should appear before b.
template <class T, class Compare>
void MergeSort(T *arr, int n, Compare compare)
{
    if (arr == 0 || n <= 1)
        return;

    T *temp = new T[n];

    MergeSortRecursive(arr, temp, 0, n - 1, compare);

    delete[] temp;
}
