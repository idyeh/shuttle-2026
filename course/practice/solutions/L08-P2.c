/* L08-P2: 物联网数据帧 XOR 校验与状态字解码 */
#include <stdio.h>

int main(void) {
    int n = 0;
    unsigned bytes[32];
    if (scanf("%d", &n) != 1 || n < 2 || n > 32) {
        return 1;
    }
    for (int i = 0; i < n; ++i) {
        if (scanf("%x", &bytes[i]) != 1) {
            return 1;
        }
        bytes[i] &= 0xFFu;
    }

    unsigned xor_sum = 0u;
    for (int i = 0; i < n - 1; ++i) {
        xor_sum ^= bytes[i];
    }

    if (xor_sum != bytes[n - 1]) {
        printf("CORRUPT\n");
        return 0;
    }

    printf("VALID\n");
    unsigned status = bytes[0];
    const unsigned masks[4] = {0x01u, 0x02u, 0x04u, 0x08u};
    const char *names[4] = {"OVERHEAT", "LOW_VOLT", "DOOR_OPEN", "OFFLINE"};

    int printed = 0;
    for (int i = 0; i < 4; ++i) {
        if ((status & masks[i]) != 0u) {
            if (printed) {
                putchar(' ');
            }
            printf("%s", names[i]);
            printed = 1;
        }
    }
    if (!printed) {
        printf("OK");
    }
    putchar('\n');
    return 0;
}
