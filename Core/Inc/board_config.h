#ifndef CO3009_BOARD_CONFIG_H
#define CO3009_BOARD_CONFIG_H

#define TL1_OFF_CODE   0u
#define TL1_GREEN_CODE 2u
#define TL1_AMBER_CODE 1u
#define TL1_RED_CODE   3u
#define TL2_OFF_CODE   0u
#define TL2_GREEN_CODE 2u
#define TL2_AMBER_CODE 1u
#define TL2_RED_CODE   3u

/* Bits 0..4 correspond to B1, B2, B3, B4 and USER. 1 means active-low. */
#define BUTTON_ACTIVE_LOW_MASK 0x1fu
#define LCD_ADDRESS_7BIT 0x21u
/* Set to 1 for the separate bench checkout program, then rebuild. */
#ifndef BOARD_DIAGNOSTIC
#define BOARD_DIAGNOSTIC 0
#endif

#endif
