# CO3009 Two-Road Traffic Light Controller

An STM32F103RB controls two traffic lights at an intersection. It can run the lights automatically, let an operator advance the phases, or change the phase durations using four push buttons. A 16×2 LCD shows the road states and countdown. The onboard USER button switches the second row to temperature and relative humidity from a DHT20 sensor.

Note: this project run on STM32CubeIDE 2.3.0

## Build and flash with STM32CubeIDE

1. Clone or extract the complete project. Keep `STM32CubeIDE/`, `Core/`, `Drivers/`, and `CO3009.ioc` together inside `build-ide/CO3009/`. The IDE project links to files in these sibling folders, so include them when publishing to GitHub.
2. Open **File → Import → General → Existing Projects into Workspace**. For the root directory, select `build-ide/CO3009/STM32CubeIDE/`, which contains `.project`. Leave **Copy projects into workspace** unchecked and select **Finish**.
3. In the [board configuration](../Core/Inc/board_config.h), set `BOARD_DIAGNOSTIC` to `0` for the traffic controller. Right-click **CO3009 → Build Project** using the **Debug** configuration. The output is `Debug/CO3009.elf`.
4. Power the XNUCLEO-F103RB and connect the ST-LINK programmer over SWD. Right-click **CO3009 → Debug As → STM32 C/C++ Application**. If execution pauses at `main`, press **F8** to resume.
5. On reset, both roads show red for one second. Road 1 then turns green for five seconds while road 2 stays red.

## Connections

| Device | Expansion shield connection | STM32 signals |
| --- | --- | --- |
| Road 1 lamp | D3–D4 | PB3, PB5 |
| Road 2 lamp | D5–D6 | PB4, PB10 |
| Buttons B1 and B2 | D7–D8 | PA8, PA9 |
| Buttons B3 and B4 | D9–D10 | PC7, PB6 |
| DHT20 and LCD | One red I²C socket per device | PB8 (SCL), PB9 (SDA) |
| Onboard USER button | On the main board | PC13 |

The DHT20 uses the 7-bit address `0x38`. The LCD driver assumes a PCF8574-style adapter at `0x27`. Set the address to the value measured on the kit if it differs.

## Operating the controller

| Mode | Controls |
| --- | --- |
| Automatic | The two roads take turns. **USER** switches between the countdown and sensor readings. **B1** enters manual mode and sets both roads red. |
| Manual | After the one-second all-red hold, press **B2** to advance one phase. Green holds until the next press. During amber, wait for `B2: next phase`, then press again. **B1** opens timing adjustment. |
| Timing adjustment | Both roads stay red. **B2** selects red, green, or amber. **B3** adds one second and **B4** subtracts one. **B1** saves a valid setting and restarts automatic mode. **USER** discards the edit and returns to automatic mode. |

Default timings are **7 s red, 5 s green, and 2 s amber**. Red must equal green plus amber because each road stays red throughout the other road’s turn. Settings last until reset.

**Try a timing change.** From automatic, press and release **B1** twice to reach `SET RED 7s`. Press **B3** to set red to 8, **B2** to select green, and **B3** to set green to 6. At `R8 G6 A2`, press **B1** to save. Time the next green phase to verify the change.

## Sensor readings and board diagnostics

In automatic or manual mode, tap **USER** to show the latest temperature and humidity. The firmware requests a new DHT20 measurement about every two seconds. The second LCD row shows `Sensor offline` if the latest reading is invalid.

| What to check in CubeIDE | Where to look |
| --- | --- |
| Temperature and humidity | In **Live Expressions**, expand `'dht20.c'::reading`. When `valid` is true, divide `temperature10` and `humidity10` by 10 for °C and % RH. |
| LCD text | `'lcd.c'::wanted[1]` holds the requested second row. `'lcd.c'::shown[1]` holds the text the driver recorded after successful I²C writes. |
| LCD address and lamp colors | Set `BOARD_DIAGNOSTIC` to `1`, rebuild, flash, and resume. When `bench.scan_done` is true, inspect the first `bench.count` entries in `bench.acknowledged`. Watch `bench.road` and `bench.raw_code` as each lamp cycles through codes 0–3. |

If a lamp shows amber during its green phase, record the actual color for each code and update that road’s mapping in the board configuration. If the LCD shows blocks despite successful writes, check its contrast and adapter pin mapping. After diagnostics, restore `BOARD_DIAGNOSTIC` to `0`, rebuild, and flash to run the controller.

## Firmware layout

- [Scheduler](Application/User/Core/scheduler.c) — TIM2 supplies a 10 ms tick. The interrupt checks the head of the task queue in constant time. The main loop dispatches ready callbacks.
- [Application](Application/User/Core/app.c) — schedules the active mode, button sampling, LCD updates, and sensor reads. A one-shot task switches off PA5 three seconds after startup.
- [Traffic light outputs](Application/User/Core/traffic_light.c) — maps each intersection phase to both lamps. The automatic, manual, and tuning state machines are in the same directory.
- [DHT20 driver](Application/User/Core/dht20.c) and [LCD driver](Application/User/Core/lcd.c) — decode sensor frames and send changed characters to the display.
