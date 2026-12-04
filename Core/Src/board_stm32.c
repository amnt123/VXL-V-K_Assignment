#include "main.h"
#include "board_stm32.h"
#include "board.h"
#include "board_config.h"
#include "scheduler.h"
#include "app.h"
#include "diagnostic.h"
#include "traffic_light.h"

extern I2C_HandleTypeDef hi2c1;
extern TIM_HandleTypeDef htim2;
typedef struct { GPIO_TypeDef *port; uint16_t pin; } Pin;
static const Pin keys[] = {
    {BTN_1_GPIO_Port, BTN_1_Pin}, {BTN_2_GPIO_Port, BTN_2_Pin}, {BTN_3_GPIO_Port, BTN_3_Pin},
    {BTN_4_GPIO_Port, BTN_4_Pin}, {USER_BTN_GPIO_Port, USER_BTN_Pin}
};

uint32_t board_irq_save(void) {
    uint32_t old = __get_PRIMASK();
    __disable_irq();
    return old;
}
void board_irq_restore(uint32_t state) { __set_PRIMASK(state); }
uint8_t board_raw_buttons(void) {
    uint8_t levels = 0;
    for (unsigned i = 0; i < 5; ++i)
        if (HAL_GPIO_ReadPin(keys[i].port, keys[i].pin) == GPIO_PIN_SET)
            levels |= (uint8_t)(1u << i);
    return levels;
}
uint8_t board_buttons(void) { return (board_raw_buttons() ^ BUTTON_ACTIVE_LOW_MASK) & 31u; }
void board_lamps(uint8_t a, uint8_t b) {
    const uint32_t mask = TL1_A_Pin | TL1_B_Pin | TL2_A_Pin | TL2_B_Pin;
    uint32_t high = ((a & 2u) ? TL1_A_Pin : 0u) | ((a & 1u) ? TL1_B_Pin : 0u)
                  | ((b & 2u) ? TL2_A_Pin : 0u) | ((b & 1u) ? TL2_B_Pin : 0u);
    GPIOB->BSRR = high | ((mask & ~high) << 16);
}
void board_led(unsigned index, bool on) {
    const Pin leds[] = {{BOOT_LED_GPIO_Port, BOOT_LED_Pin}, {SENSOR_LED_GPIO_Port, SENSOR_LED_Pin}};
    if (index < 2) HAL_GPIO_WritePin(leds[index].port, leds[index].pin, on ? GPIO_PIN_SET : GPIO_PIN_RESET);
}
bool board_i2c_write(uint8_t address, const uint8_t *data, size_t length) {
    return HAL_I2C_Master_Transmit(&hi2c1, (uint16_t)(address << 1), (uint8_t *)data,
                                   (uint16_t)length, 4) == HAL_OK;
}
bool board_i2c_read(uint8_t address, uint8_t *data, size_t length) {
    return HAL_I2C_Master_Receive(&hi2c1, (uint16_t)(address << 1), data,
                                  (uint16_t)length, 4) == HAL_OK;
}
bool board_i2c_probe(uint8_t address) {
    return HAL_I2C_IsDeviceReady(&hi2c1, (uint16_t)(address << 1), 1, 4) == HAL_OK;
}
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *timer) {
    if (timer->Instance == TIM2) SCH_Update();
}
void board_start_application(void) {
    /* AFIO_MAPR SWJ_CFG readback is undefined. Write the complete intended map. */
    __HAL_RCC_AFIO_CLK_ENABLE();
    AFIO->MAPR = AFIO_MAPR_SWJ_CFG_JTAGDISABLE | AFIO_MAPR_I2C1_REMAP;
    traffic_apply(ALL_RED);
    GPIO_InitTypeDef input = {.Mode = GPIO_MODE_INPUT};
    for (unsigned i = 0; i < 5; ++i) {
        input.Pin = keys[i].pin;
        input.Pull = (BUTTON_ACTIVE_LOW_MASK & (1u << i)) ? GPIO_PULLUP : GPIO_PULLDOWN;
        HAL_GPIO_Init(keys[i].port, &input);
    }
    SCH_Init();
    bool ok = BOARD_DIAGNOSTIC ? diagnostic_start() : app_start();
    /* HAL_TIM_Base_Init issues an update to load PSC. Exclude that artificial tick. */
    __HAL_TIM_SET_COUNTER(&htim2, 0);
    __HAL_TIM_CLEAR_FLAG(&htim2, TIM_FLAG_UPDATE);
    if (!ok || HAL_TIM_Base_Start_IT(&htim2) != HAL_OK) {
        traffic_apply(ALL_RED);
        Error_Handler();
    }
}
