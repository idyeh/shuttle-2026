/* L12-P2: 微型命令行成绩分析器 (结构体 + 数组 + 位掩码 + CSV 输出) */
#include <stdio.h>

#define FLAG_FAIL (1u << 0)
#define FLAG_HIGH (1u << 1)
#define FLAG_BAL  (1u << 2)

typedef struct {
    int id;
    int s1, s2, s3;
    int avg;
    unsigned flags;
} Student;

static void compute_student(Student *st) {
    st->avg = (st->s1 + st->s2 + st->s3) / 3;
    st->flags = 0u;
    if (st->s1 < 60 || st->s2 < 60 || st->s3 < 60) {
        st->flags |= FLAG_FAIL;
    }
    if (st->avg >= 90) {
        st->flags |= FLAG_HIGH;
    }
    if (st->s1 >= 80 && st->s2 >= 80 && st->s3 >= 80) {
        st->flags |= FLAG_BAL;
    }
}

int main(void) {
    int n = 0;
    Student list[30];
    if (scanf("%d", &n) != 1 || n < 1 || n > 30) {
        return 1;
    }

    for (int i = 0; i < n; ++i) {
        if (scanf("%d %d %d %d",
                  &list[i].id, &list[i].s1, &list[i].s2, &list[i].s3) != 4) {
            return 1;
        }
        compute_student(&list[i]);
    }

    printf("id,avg,flags\n");
    int fail_students = 0;
    int top_idx = 0;

    for (int i = 0; i < n; ++i) {
        printf("%d,%d,0x%02X\n", list[i].id, list[i].avg, list[i].flags);
        if ((list[i].flags & FLAG_FAIL) != 0u) {
            ++fail_students;
        }
        if (list[i].avg > list[top_idx].avg ||
            (list[i].avg == list[top_idx].avg && list[i].id < list[top_idx].id)) {
            top_idx = i;
        }
    }

    printf("SUMMARY,fail_students=%d,top_id=%d\n",
           fail_students, list[top_idx].id);
    return 0;
}
