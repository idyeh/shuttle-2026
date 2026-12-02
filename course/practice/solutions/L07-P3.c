/* L07-P3: 转向指令代数化简器 (模 4 循环群合并) */
#include <stdio.h>

static void flush_turns(int *turn, int *printed) {
    if (*turn == 1) {
        putchar('R');
        *printed = 1;
    } else if (*turn == 2) {
        printf("RR");
        *printed = 1;
    } else if (*turn == 3) {
        putchar('L');
        *printed = 1;
    }
    *turn = 0;
}

int main(void) {
    char cmds[256];
    if (scanf("%255s", cmds) != 1) {
        return 1;
    }

    int turn = 0;
    int printed = 0;
    for (int i = 0; cmds[i] != '\0'; ++i) {
        if (cmds[i] == 'R') {
            turn = (turn + 1) % 4;
        } else if (cmds[i] == 'L') {
            turn = (turn + 3) % 4;
        } else if (cmds[i] == 'F') {
            flush_turns(&turn, &printed);
            putchar('F');
            printed = 1;
        }
    }
    flush_turns(&turn, &printed);

    if (!printed) {
        printf("EMPTY");
    }
    putchar('\n');
    return 0;
}
