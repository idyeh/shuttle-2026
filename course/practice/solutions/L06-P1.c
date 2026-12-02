/* L06-P1: 通过指针实现「多返回值」函数与交换 */
#include <stdio.h>

void swap_int(int *a, int *b) {
    int tmp = *a;
    *a = *b;
    *b = tmp;
}

void min_max(const int arr[], int n, int *out_min, int *out_max) {
    int mn = arr[0];
    int mx = arr[0];
    for (int i = 1; i < n; ++i) {
        if (arr[i] < mn) mn = arr[i];
        if (arr[i] > mx) mx = arr[i];
    }
    *out_min = mn;
    *out_max = mx;
}

int main(void) {
    int n = 0;
    int arr[100];
    if (scanf("%d", &n) != 1 || n < 1 || n > 100) {
        return 1;
    }
    for (int i = 0; i < n; ++i) {
        if (scanf("%d", &arr[i]) != 1) {
            return 1;
        }
    }

    int mn = 0, mx = 0;
    min_max(arr, n, &mn, &mx);
    printf("min=%d max=%d\n", mn, mx);

    swap_int(&mn, &mx);
    printf("after_swap: %d %d\n", mn, mx);
    return 0;
}
