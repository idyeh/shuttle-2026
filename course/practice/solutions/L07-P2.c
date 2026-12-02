/* L07-P2: 路径坐标翻译为最简移动指令 (含非法步检查与容量保护) */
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

static int step_to_dir(int dx, int dy) {
    if (dx == 0 && dy == -1) return 0; /* N */
    if (dx == 1 && dy == 0)  return 1; /* E */
    if (dx == 0 && dy == 1)  return 2; /* S */
    if (dx == -1 && dy == 0) return 3; /* W */
    return -1;
}

static int push_cmd(char cmds[], int cap, int *len, char c) {
    if (*len >= cap) {
        return 0;
    }
    cmds[*len] = c;
    *len += 1;
    return 1;
}

int path_to_cmds(const int xs[], const int ys[], int k,
                 char start_h, char cmds[], int cap) {
    if (k <= 1) {
        return 0;
    }
    int cur_dir = heading_to_dir(start_h);
    if (cur_dir < 0 || cap < 0) {
        return -2;
    }

    int len = 0;
    for (int i = 0; i < k - 1; ++i) {
        int target_dir = step_to_dir(xs[i + 1] - xs[i], ys[i + 1] - ys[i]);
        if (target_dir < 0) {
            return -2;
        }
        int diff = (target_dir - cur_dir + 4) % 4;
        if (diff == 1) {
            if (!push_cmd(cmds, cap, &len, 'R')) return -1;
        } else if (diff == 2) {
            if (!push_cmd(cmds, cap, &len, 'R')) return -1;
            if (!push_cmd(cmds, cap, &len, 'R')) return -1;
        } else if (diff == 3) {
            if (!push_cmd(cmds, cap, &len, 'L')) return -1;
        }
        if (!push_cmd(cmds, cap, &len, 'F')) return -1;
        cur_dir = target_dir;
    }
    return len;
}

int main(void) {
    int k = 0, cap = 0;
    char start_h = 'N';
    int xs[50], ys[50];
    char cmds[256];

    if (scanf("%d %c %d", &k, &start_h, &cap) != 3 || k < 1 || k > 50) {
        return 1;
    }
    if (cap > 256) {
        cap = 256;
    }
    for (int i = 0; i < k; ++i) {
        if (scanf("%d %d", &xs[i], &ys[i]) != 2) {
            return 1;
        }
    }

    int res = path_to_cmds(xs, ys, k, start_h, cmds, cap);
    if (res <= 0) {
        printf("%d\n", res);
    } else {
        printf("%d ", res);
        for (int i = 0; i < res; ++i) {
            putchar(cmds[i]);
        }
        putchar('\n');
    }
    return 0;
}
