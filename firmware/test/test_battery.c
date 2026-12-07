/* Host test for the battery gauge curve (battery.c). */
#include <assert.h>
#include <stdio.h>
#include "battery.h"

static int checks = 0;
#define CHECK(cond)                                                        \
    do {                                                                   \
        checks++;                                                          \
        if (!(cond)) {                                                     \
            printf("FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond);          \
            return 1;                                                      \
        }                                                                  \
    } while (0)

/* the old linear gauge, to express raw readings as "what it used to say" */
static int old_raw(int old_pct) { return 1962 + old_pct * 416 / 100; }

int main(void) {
    CHECK(battery_pct(-1) == -1);            /* read error passes through */
    CHECK(battery_pct(0) == 0);              /* below empty clamps */
    CHECK(battery_pct(1962) == 0);
    CHECK(battery_pct(2378) == 100);
    CHECK(battery_pct(4095) == 100);         /* above full clamps (charging) */
    /* monotonic: more voltage never means less charge */
    int prev = 0;
    for (int raw = 1900; raw <= 2450; raw++) {
        int p = battery_pct(raw);
        CHECK(p >= prev && p >= 0 && p <= 100);
        prev = p;
    }
    /* the fitted shape: honest at the top, the mid-40s plateau, then the cliff */
    CHECK(battery_pct(old_raw(90)) >= 90 && battery_pct(old_raw(90)) <= 94);
    CHECK(battery_pct(old_raw(50)) >= 46 && battery_pct(old_raw(50)) <= 50);
    CHECK(battery_pct(old_raw(45)) >= 26 && battery_pct(old_raw(45)) <= 30);
    CHECK(battery_pct(old_raw(30)) >= 5 && battery_pct(old_raw(30)) <= 8);
    CHECK(battery_pct(old_raw(8)) <= 3);
    printf("test_battery: %d checks passed\n", checks);
    return 0;
}
