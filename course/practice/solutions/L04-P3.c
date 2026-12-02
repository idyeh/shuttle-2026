/* L04-P3: O(1) 额外空间的数组原地循环右移 (三次反转法) */
#include <stdio.h>

void reverse_range(int a[], int l, int r) {
    while (l < r) {
        int tmp = a[l];
        a[l] = a[r];
        a[r] = tmp;
        ++l;
        --r;
    }
}

void rotate_right(int a[], int n, int k) {
    if (n <= 1) {
        return;
    }
    k %= n;
    if (k == 0) {
        return;
    }
    reverse_range(a, 0, n - 1);
    reverse_range(a, 0, k - 1);
    reverse_range(a, k, n - 1);
}

int main(void) {
    int n = 0, k = 0;
    int a[100];
    if (scanf("%d %d", &n, &k) != 2 || n < 1 || n > 100 || k < 0) {
        return 1;
    }
    for (int i = 0; i < n; ++i) {
        if (scanf("%d", &a[i]) != 1) {
            return 1;
        }
    }

    rotate_right(a, n, k);

    for (int i = 0; i < n; ++i) {
        if (i > 0) {
            printf(" ");
        }
        printf("%d", a[i]);
    }
    printf("\n");
    return 0;
}
