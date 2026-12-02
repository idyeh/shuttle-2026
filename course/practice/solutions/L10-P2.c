/* L10-P2: 电动快递车安全返航策略与边界单元测试 */
#include <stdio.h>

int must_charge_now(int soc, int dist_home, int next_round_trip,
                    int low_soc, int reserve) {
    if (soc <= low_soc) {
        return 1;
    }
    if (soc <= dist_home + reserve) {
        return 1;
    }
    if (soc < next_round_trip + reserve) {
        return 1;
    }
    return 0;
}

static int run_case(const char *name, int actual, int expected) {
    if (actual == expected) {
        printf("PASS: %s\n", name);
        return 1;
    }
    printf("FAIL: %s (expected %d, got %d)\n", name, expected, actual);
    return 0;
}

int main(void) {
    int passed = 0;
    int total = 0;

    /* 1. 仅触发条件 1: soc <= low_soc (soc=20, low=20, dist=5, rt=10, res=5) */
    ++total;
    passed += run_case("trigger_low_soc_only",
                       must_charge_now(20, 5, 10, 20, 5), 1);

    /* 2. 仅触发条件 2: soc <= dist_home + reserve (soc=40, dist=35, rt=30, low=20, res=5) */
    ++total;
    passed += run_case("trigger_dist_home_only",
                       must_charge_now(40, 35, 30, 20, 5), 1);

    /* 3. 仅触发条件 3: soc < next_round_trip + reserve (soc=44, dist=10, rt=40, low=20, res=5) */
    ++total;
    passed += run_case("trigger_round_trip_only",
                       must_charge_now(44, 10, 40, 20, 5), 1);

    /* 4. 条件 3 临界不触发: soc == next_round_trip + reserve (45 == 40 + 5) */
    ++total;
    passed += run_case("boundary_round_trip_exact_ok",
                       must_charge_now(45, 10, 40, 20, 5), 0);

    /* 5. 条件 1 和条件 2 临界均刚好不触发 (soc=26 > 25, soc=26 > 20+5, soc=26 >= 21+5) */
    ++total;
    passed += run_case("all_conditions_just_clear",
                       must_charge_now(26, 20, 21, 25, 5), 0);

    printf("SUMMARY: %d/%d passed\n", passed, total);
    return (passed == total) ? 0 : 1;
}
