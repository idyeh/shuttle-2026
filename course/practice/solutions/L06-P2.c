/* L06-P2: 带日限额与冻结保护的银行账户结构体 */
#include <stdio.h>

typedef struct {
    int balance;
    int daily_spent;
    int daily_limit;
    int frozen; /* 0 = 正常, 1 = 冻结 */
} Account;

int deposit(Account *acc, int amount) {
    if (acc->frozen || amount <= 0) {
        return 0;
    }
    acc->balance += amount;
    return 1;
}

int withdraw(Account *acc, int amount) {
    if (acc->frozen || amount <= 0) {
        return 0;
    }
    if (amount > acc->balance) {
        return 0;
    }
    if (acc->daily_spent + amount > acc->daily_limit) {
        return 0;
    }
    acc->balance -= amount;
    acc->daily_spent += amount;
    return 1;
}

int main(void) {
    Account acc = {0, 0, 0, 0};
    int n = 0;

    if (scanf("%d %d %d", &acc.balance, &acc.daily_limit, &n) != 3) {
        return 1;
    }

    for (int i = 0; i < n; ++i) {
        char cmd = '\0';
        if (scanf(" %c", &cmd) != 1) {
            break;
        }
        if (cmd == 'D') {
            int amt = 0;
            if (scanf("%d", &amt) != 1) break;
            printf("%s %d\n", deposit(&acc, amt) ? "OK" : "FAIL", acc.balance);
        } else if (cmd == 'W') {
            int amt = 0;
            if (scanf("%d", &amt) != 1) break;
            printf("%s %d\n", withdraw(&acc, amt) ? "OK" : "FAIL", acc.balance);
        } else if (cmd == 'F') {
            acc.frozen = 1;
            printf("FROZEN %d\n", acc.balance);
        }
    }
    return 0;
}
