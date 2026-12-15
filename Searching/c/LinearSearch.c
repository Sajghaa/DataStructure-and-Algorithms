#include <stdio.h>

int linearSearch(int arr[], int size, int target)
{
    for(int i = 0; i < size; i++)
    {
        if(arr[i] == target)
            return i;
    }

    return -1;
}

int main()
{
    int arr[] = {15, 8, 23, 42, 7};
    int size = 5;

    int result = linearSearch(arr, size, 42);

    if(result != -1)
        printf("Found at index %d\n", result);
    else
        printf("Not found\n");

    return 0;
}