/* L08-P1: 文件权限位 (rwx) 编解码器 */
#include <stdio.h>

#define PERM_READ  (1u << 2)
#define PERM_WRITE (1u << 1)
#define PERM_EXEC  (1u << 0)

unsigned apply_perm(unsigned cur, char op, unsigned mask) {
    mask &= 7u;
    if (op == '+') {
        return (cur | mask) & 7u;
    }
    if (op == '-') {
        return (cur & ~mask) & 7u;
    }
    if (op == '=') {
        return mask;
    }
    return cur & 7u;
}

void perm_to_str(unsigned p, char out[4]) {
    out[0] = ((p & PERM_READ)  != 0u) ? 'r' : '-';
    out[1] = ((p & PERM_WRITE) != 0u) ? 'w' : '-';
    out[2] = ((p & PERM_EXEC)  != 0u) ? 'x' : '-';
    out[3] = '\0';
}

int main(void) {
    unsigned perm = 0u;
    int n = 0;
    if (scanf("%u %d", &perm, &n) != 2) {
        return 1;
    }
    perm &= 7u;

    for (int i = 0; i < n; ++i) {
        char op = '\0';
        unsigned mask = 0u;
        if (scanf(" %c %u", &op, &mask) != 2) {
            break;
        }
        perm = apply_perm(perm, op, mask);
    }

    char text[4];
    perm_to_str(perm, text);
    printf("%u %s\n", perm, text);
    return 0;
}
