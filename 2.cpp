#include <stdio.h>
#include <stdlib.h>
#include <time.h>

static void merge(double* a, int left, int mid, int right, double* tmp);
void mergeSortBottomTop(double* a, int n, double* tmpMemory);
static int isSorted(const double* a, int n);

static void merge(double* a, int left, int mid, int right, double* tmp) {
    int i = left;
    int j = mid + 1;
    int k = left;
    while (i <= mid && j <= right) {
        if (a[i] <= a[j])
            tmp[k++] = a[i++];
        else
            tmp[k++] = a[j++];
    }
    while (i <= mid) tmp[k++] = a[i++];
    while (j <= right) tmp[k++] = a[j++];
    for (i = left; i <= right; ++i) a[i] = tmp[i];
}

void mergeSortBottomTop(double* a, int n, double* tmpMemory) {
    int size;
    int left, mid, right;
    double* temp;
    int allocated = 0;

    if (tmpMemory == NULL) {
        temp = new double[n];
        allocated = 1;
    }
    else {
        temp = tmpMemory;
    }

    for (size = 1; size < n; size *= 2) {
        for (left = 0; left < n - size; left += 2 * size) {
            mid = left + size - 1;
            right = (left + 2 * size - 1 < n - 1) ? left + 2 * size - 1 : n - 1;
            merge(a, left, mid, right, temp);
        }
    }

    if (allocated) delete[] temp;
}

static int isSorted(const double* a, int n) {
    for (int i = 1; i < n; ++i)
        if (a[i] < a[i - 1]) return 0;
    return 1;
}

int main(void) {
    const int N = 1000000;
    double* arr = new double[N];
    int i;

    srand((unsigned)time(NULL));
    for (i = 0; i < N; ++i)
        arr[i] = (double)rand() / RAND_MAX * 1000.0;

    clock_t start = clock();
    mergeSortBottomTop(arr, N, NULL);
    clock_t end = clock();
    double seconds = (double)(end - start) / CLOCKS_PER_SEC;

    if (isSorted(arr, N)) printf("Sorting time: %.3f seconds \n", seconds);
    else printf("Sorting error\n");

    delete[] arr;
    return 0;
}