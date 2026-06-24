# zephyr-battery

A zephyr battery level monitor library for a LiPo on a Xiao nrf52840.

## Installation

Include battery.c and battery.h in the CMakeKists.txt

## Usage

Include the header:

```C
#include battery.h
```

Initialise the battery monitor:

```C
int battery_init(void);
```

The percentage values of the battery are hard-coded for a 4.2v LiPo read through the
built-in potential divider of the Xiao.<br>
Read the battery percentage or raw value or check it against a hard-coded threshold:

```C
int battery_ok(void);
int battery_read_percent(uint8_t *percent);
int battery_read(int16_t *raw, uint8_t *percent);
```

## Todo

Include tables for other battery / divider combinations.