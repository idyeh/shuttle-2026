/* L04-P1: 评委打分：去掉一个最高分和一个最低分 */
#include <stdio.h>

int trimmed_mean(const int scores[], int n) {
    int sum = scores[0];
    int min_val = scores[0];
    int max_val = scores[0];

    for (int i = 1; i < n; ++i) {
        sum += scores[i];
        if (scores[i] < min_val) {
            min_val = scores[i];
        }
        if (scores[i] > max_val) {
            max_val = scores[i];
        }
    }
    return (sum - min_val - max_val) / (n - 2);
}

int main(void) {
    int n = 0;
    int scores[50];
    if (scanf("%d", &n) != 1 || n < 3 || n > 50) {
        return 1;
    }
    for (int i = 0; i < n; ++i) {
        if (scanf("%d", &scores[i]) != 1) {
            return 1;
        }
    }
    printf("%d\n", trimmed_mean(scores, n));
    return 0;
}
