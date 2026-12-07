/*
 * battery.h — battery ADC reading -> remaining charge, 0..100 %.
 */
#pragma once

/* raw: the battery channel's 12-bit SAADC reading (controls_read_raw(6)), or
 * negative on a read error. Returns 0..100, or -1 for an error. */
int battery_pct(int raw);
