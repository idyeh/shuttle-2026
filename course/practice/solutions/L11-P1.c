/* L11-P1: 双车目标格冲突仲裁器 (按同步起点占位 + 实体 ID 优先) */
#include <stdio.h>

typedef struct {
    int id;
    int x, y;
    int tx, ty;
    char intent;
} Car;

void arbitrate(const Car cars[2], char actions[2]) {
    actions[0] = (cars[0].intent == 'F') ? 'F' : 'W';
    actions[1] = (cars[1].intent == 'F') ? 'F' : 'W';

    /* 规则 2: 若目标格为另一辆车的 tick 起点，则必须等待 (含尾随与迎面对换) */
    if (actions[0] == 'F' &&
        cars[0].tx == cars[1].x && cars[0].ty == cars[1].y) {
        actions[0] = 'W';
    }
    if (actions[1] == 'F' &&
        cars[1].tx == cars[0].x && cars[1].ty == cars[0].y) {
        actions[1] = 'W';
    }

    /* 规则 3: 两车都意图前进到同一空位，id 较小者优先 */
    if (actions[0] == 'F' && actions[1] == 'F' &&
        cars[0].tx == cars[1].tx && cars[0].ty == cars[1].ty) {
        if (cars[0].id < cars[1].id) {
            actions[1] = 'W';
        } else {
            actions[0] = 'W';
        }
    }
}

int main(void) {
    Car cars[2];
    for (int i = 0; i < 2; ++i) {
        if (scanf("%d %d %d %d %d %c",
                  &cars[i].id, &cars[i].x, &cars[i].y,
                  &cars[i].tx, &cars[i].ty, &cars[i].intent) != 6) {
            return 1;
        }
    }

    char actions[2];
    arbitrate(cars, actions);
    printf("%c %c\n", actions[0], actions[1]);
    return 0;
}
