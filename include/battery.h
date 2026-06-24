/*
 * battery.h: A Zephyr battery level library for a LiPo.
 *
 * Tom Clayton 2026
 *
 */
#ifndef BATTERY_H
#define BATTERY_H

#include <stdint.h>

/*
 * Initialise the battery ADC channel.
 * 
 * @return 0 on success, <0 on failure.
 */
int battery_init(void);

/*
 * Check if battery is not flat.
 *
 * @return 1 if a battery is not flat, 0 otherwise.
 */
int battery_ok(void);

/*
 * Read the battery charge level as a percentage.
 *
 * @param percent: pointer to memory to store result.
 *
 * @return 0 on success, negative errno on failure.
 */
int battery_read_percent(uint8_t *percent);


/*
 * Read the battery charge level as a raw value and a percentage.
 *
 * @param percent: pointer to memory to store percentage result.
 * @param raw: pointer to memory to store raw result.
 *
 * @return 0 on success, negative errno on failure.
 */
int battery_read(int16_t *raw, uint8_t *percent);

#endif /* BATTERY_H */
