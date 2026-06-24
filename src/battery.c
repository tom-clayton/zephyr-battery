/*
 * battery.h: A Zephyr battery level library for a LiPo.
 *
 * Tom Clayton 2026
 *
 */
#include "battery.h"

#include <zephyr/drivers/adc.h>
#include <zephyr/logging/log.h>

#define THRESHOLD 514

LOG_MODULE_REGISTER(battery);

/* Battery ADC channel — board must define a 'battery-adc' alias pointing to an ADC channel node */
//static const struct adc_dt_spec adc_ch = ADC_DT_SPEC_GET(DT_ALIAS(battery_adc));
static const struct adc_dt_spec adc_ch = ADC_DT_SPEC_GET(DT_PATH(zephyr_user));

static int16_t sample_buf;
static struct adc_sequence seq = {
  .buffer      = &sample_buf,
  .buffer_size = sizeof(sample_buf),
};

int battery_init(void)
{
  if (!adc_is_ready_dt(&adc_ch)) {
    return -1;
  }

  int err = adc_channel_setup_dt(&adc_ch);
  if (err) {
    return err;
  }

  adc_sequence_init_dt(&adc_ch, &seq);
  return 0;
}

struct battery_level_point {
  uint8_t percent;
  int16_t raw;
};

static const struct battery_level_point levels[] = {
    { 100, 583 },
    {  90, 572 },
    {  80, 560 },
    {  70, 551 },
    {  60, 540 },
    {  50, 536 },
    {  40, 531 },
    {  30, 527 },
    {  20, 522 },
    {  10, 517 },
    {   0,   0 },
};

static uint8_t raw_to_percent(int16_t raw)
{
  for (size_t i = 0; i < ARRAY_SIZE(levels) - 1; i++) {
    if (raw >= levels[i].raw) {
      return levels[i].percent;
    }
  }
  return levels[ARRAY_SIZE(levels) - 1].percent;
}

int battery_ok(void)
{
  int err = adc_read(adc_ch.dev, &seq);
    if (err < 0) {
      LOG_ERR("Could not read battery(%d)", err);
      return 0;
    }
  return sample_buf > THRESHOLD;
}

int battery_read(int16_t *raw, uint8_t *percent)
{    
  int err = adc_read(adc_ch.dev, &seq);
  if (err) {
    LOG_ERR("Could not read battery(%d)", err);
    return err; 
  }
  *raw = sample_buf;
  *percent = raw_to_percent(sample_buf);
  return 0;
}

int battery_read_percent(uint8_t *percent)
{
  int err = adc_read(adc_ch.dev, &seq);
  if (err) {
    LOG_ERR("Could not read battery(%d)", err);
    return err;
  }

  *percent = raw_to_percent(sample_buf);
  return 0;
}
