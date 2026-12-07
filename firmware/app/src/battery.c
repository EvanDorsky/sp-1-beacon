/*
 * battery.c — battery ADC reading -> remaining charge.
 *
 * The cell voltage is nearly flat through the middle of a discharge and then
 * falls off a cliff, so a straight voltage-to-percent line (the old gauge:
 * raw 1962 = 0 %, 2378 = 100 %, calibration from feldd) read "45 %" when about a
 * quarter of the charge was left, and dropped from ~30 % to 0 within a day.
 *
 * This table maps the raw reading to the fraction of a full charge actually
 * left. It was fitted (2026-12-06) from Home Assistant's history of the old
 * percentage over two charge cycles on this firmware's power settings
 * (Oct 17 - Nov 13, full to empty in ~27.5 days, and Nov 13 - Dec 7), assuming
 * a constant average draw: charge left is then proportional to time left. The
 * left column is the old gauge's percentage converted back to raw counts, so
 * the two curves are combined into this one. Refit after more cycles.
 */
#include "battery.h"

static const struct {
    short raw;   /* SAADC counts, ascending */
    short pct10; /* remaining charge, tenths of a percent */
} CURVE[] = {
    {1962, 0}, /* was   0% */
    {1983, 10}, /* was   5% */
    {2004, 21}, /* was  10% */
    {2024, 31}, /* was  15% */
    {2045, 42}, /* was  20% */
    {2066, 52}, /* was  25% */
    {2087, 63}, /* was  30% */
    {2108, 114}, /* was  35% */
    {2128, 195}, /* was  40% */
    {2149, 275}, /* was  45% */
    {2170, 485}, /* was  50% */
    {2191, 561}, /* was  55% */
    {2212, 620}, /* was  60% */
    {2232, 661}, /* was  65% */
    {2253, 722}, /* was  70% */
    {2274, 795}, /* was  75% */
    {2295, 833}, /* was  80% */
    {2316, 858}, /* was  85% */
    {2336, 921}, /* was  90% */
    {2357, 959}, /* was  95% */
    {2378, 1000}, /* was 100% */
};
#define N_POINTS (int) (sizeof(CURVE) / sizeof(CURVE[0]))

int battery_pct(int raw) {
    if (raw < 0) {
        return -1;
    }
    if (raw <= CURVE[0].raw) {
        return 0;
    }
    if (raw >= CURVE[N_POINTS - 1].raw) {
        return 100;
    }
    for (int i = 1; i < N_POINTS; i++) {
        if (raw <= CURVE[i].raw) {
            int r0 = CURVE[i - 1].raw, r1 = CURVE[i].raw;
            int p0 = CURVE[i - 1].pct10, p1 = CURVE[i].pct10;
            int p10 = p0 + (p1 - p0) * (raw - r0) / (r1 - r0);
            return (p10 + 5) / 10; /* round to whole percent */
        }
    }
    return 100;
}
