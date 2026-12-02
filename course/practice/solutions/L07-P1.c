/* L07-P1: 简易海龟模拟器 (方向查找表 + 模 4 转向) */
#include <stdio.h>

static int heading_to_dir(char h) {
    switch (h) {
        case 'N': return 0;
        case 'E': return 1;
        case 'S': return 2;
        case 'W': return 3;
        default:  return -1;
    }
}

int main(void) {
    const int dx[4] = {0, 1, 0, -1};
    const int dy[4] = {-1, 0, 1, 0};
    const char dir_ch[4] = {'N', 'E', 'S', 'W'};

    int x = 0, y = 0;
    char h = 'N';
    char cmds[128];

    if (scanf("%d %d %c", &x, &y, &h) != 3) {
        return 1;
    }
    if (scanf("%127s", cmds) != 1) {
        return 1;
    }

    int dir = heading_to_dir(h);
    if (dir < 0) {
        return 1;
    }

    for (int i = 0; cmds[i] != '\0'; ++i) {
        switch (cmds[i]) {
            case 'F':
                x += dx[dir];
                y += dy[dir];
                break;
            case 'R':
                dir = (dir + 1) % 4;
                break;
            case 'L':
                dir = (dir + 3) % 4;
                break;
            case 'B':
                dir = (dir + 2) % 4;
                break;
            default:
                break;
        }
    }

    printf("%d %d %c\n", x, y, dir_ch[dir]);
    return 0;
}
