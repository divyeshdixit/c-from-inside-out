int sum_prices(const int *arr, int count)
{
    int total = 0;
    for (int i = 0; i < count; i = i + 1) {
        total = total + arr[i];   /* Indexing a pointer works just like an array */
    }
    return total;
}
