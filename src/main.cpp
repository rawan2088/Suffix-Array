#include <iostream>
#include <string>
#include <cctype>
using namespace std;

template <class T, class Compare>
void Merge(T *arr, T *temp, int left, int middle, int right, Compare compare)
{
    int i = left;
    int j = middle + 1;
    int k = left;

    while (i <= middle)
    {
        if (j > right) break;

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

struct Tag
{
    int id;
    int key1;
    int key2;
    int rank;
};

bool compareByKeys(const Tag &a, const Tag &b)
{
    if (a.key1 != b.key1)
    {
        return a.key1 < b.key1;
    }
    return a.key2 < b.key2;
}

// pass the array and tag arrays to the function to use it
void FirstRanking(const int *arr, Tag *tags, int size, int k)
{
    //generate tags
    for (int i = 0; i < size; i++)
    {
        tags[i].id = i;
        tags[i].key1 = arr[i];
        if (i + k < size)
        {
            tags[i].key2 = arr[i + k];
        }
        else
        {
            tags[i].key2 = -1;
        }
    }
    MergeSort(tags, size, compareByKeys);

    int current_rank = 0;
    tags[0].rank = current_rank;
    for (int i = 1; i < size; i++)
    {
        if (tags[i-1].key1 != tags[i].key1 || tags[i-1].key2 != tags[i].key2)
        {
            current_rank++;
        }
        tags[i].rank = current_rank;
    }
}

bool compareByIds(const Tag &tag_a, const Tag &tag_b)
{
    return tag_a.id < tag_b.id;
}

void secondRanking(int *arr, Tag *tags, int size)
{
    MergeSort(tags, size, compareByIds);

    //copy the ranks back into the array
    for (int i = 0; i < size; i++)
    {
        arr[i] = tags[i].rank;
    }
}

int main()
{
    string text;
    cin >> text;
    int n = text.size();
    for (int i = 0; i < n; i++)
    {
        text[i] = tolower(text[i]);
    }

    if (n == 0)
    {
        cout << "Empty String!";
        return 0;
    }

    int *arr = new int[n];
    Tag *tags = new Tag[n];

    for (int i = 0; i < n; i++)
    {
        arr[i] = text[i];
    }

    int k = 1;
    int it = 1;
    bool done = false;

    while (!done)
    {
        FirstRanking(arr, tags, n, k);
        if (tags[n-1].rank == n-1) done = true;
        // we reached the last iteration (check before sorting by IDs)

        secondRanking(arr, tags, n);

        cout << "Iteration " << it << " (first " << 2*k << " characters)" << endl;
        cout << "Inverse SA: ";
        for (int i = 0; i < n; i++) cout << arr[i] << " ";
        cout << endl << endl;

        k *= 2;
        it++;
    }

    int *SA = new int[n];
    for (int i = 0; i < n; i++) SA[arr[i]] = i;

    cout << "Final Suffix Array: ";
    for (int i = 0; i < n; i++) cout << SA[i] << " ";
    cout << endl;

    delete[] arr;
    delete[] tags;
    delete[] SA;

    return 0;
}