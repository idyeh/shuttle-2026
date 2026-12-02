/* L05-P3: 顺时针螺旋矩阵 (方向向量 + 碰撞右转) */
#include <stdio.h>

int main(void) {
    int n = 0;
    int mat[10][10] = {{0}};
    const int dr[4] = {0, 1, 0, -1}; /* 右、下、左、上 */
    const int dc[4] = {1, 0, -1, 0};

    if (scanf("%d", &n) != 1 || n < 1 || n > 10) {
        return 1;
    }

    int r = 0, c = 0, dir = 0;
    for (int val = 1; val <= n * n; ++val) {
        mat[r][c] = val;
        int nr = r + dr[dir];
        int nc = c + dc[dir];
        if (nr < 0 || nr >= n || nc < 0 || nc >= n || mat[nr][nc] != 0) {
            dir = (dir + 1) % 4;
            nr = r + dr[dir];
            nc = c + dc[dir];
        }
        r = nr;
        c = nc;
    }

    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            printf("%3d", mat[i][j]);
        }
        printf("\n");
    }
    return 0;
}
