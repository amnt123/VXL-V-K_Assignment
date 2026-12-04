#ifndef CO3009_BOARD_H
#define CO3009_BOARD_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

uint32_t board_irq_save(void);
void board_irq_restore(uint32_t state);
uint8_t board_raw_buttons(void); /* electrical levels */
uint8_t board_buttons(void); /* normalized pressed bits */
void board_lamps(uint8_t road1_code, uint8_t road2_code);
void board_led(unsigned index, bool on); /* 0 = PA5, 1 = PC9 */
bool board_i2c_write(uint8_t address, const uint8_t *data, size_t length);
bool board_i2c_read(uint8_t address, uint8_t *data, size_t length);
bool board_i2c_probe(uint8_t address);

#endif
