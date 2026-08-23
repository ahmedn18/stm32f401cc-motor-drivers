# STM32F401CC Motor Driver Codebase

Modular motor-control code for the **STM32F401CC (Black Pill)**, written for the
Arduino IDE. One common interface drives three different motor driver
architectures: **L298N**, **Cytron MD10A**, and **BTS7960**.

MIA Robotics — Electrical Team Training 26/27, Task 8.1.

## Pin map

| Driver | Signal | Pin | Function |
| --- | --- | --- | --- |
| L298N | IN1 | `PB12` | GPIO |
| L298N | IN2 | `PB13` | GPIO |
| L298N | ENA | `PB6` | TIM4_CH1 |
| Cytron MD10A | DIR | `PB14` | GPIO |
| Cytron MD10A | PWM | `PB7` | TIM4_CH2 |
| BTS7960 | RPWM | `PB8` | TIM4_CH3 |
| BTS7960 | LPWM | `PB9` | TIM4_CH4 |

### Why these pins

All four PWM outputs sit on **TIM4, channels 1-4**, so every driver switches
from one timer at one frequency (20 kHz, set once in `setup()`).

Two groups of pins were avoided on purpose:

- **Complementary channels.** On the F401CC, `PA7`, `PB0`, `PB1`, `PB13`,
  `PB14` and `PB15` map to `TIMx_CHxN` by default. A complementary channel
  outputs an *inverted* duty cycle, which silently reverses the speed command.
  `PB13` and `PB14` appear above as plain GPIO direction pins only — they are
  never used for PWM.
- **Reserved pins.** `PA11`/`PA12` (USB D-/D+), `PA13`/`PA14` (SWDIO/SWCLK),
  `PA0` (KEY button), `PB2` (BOOT1) and `PC13` (onboard LED).

Pin assignments live in [`main/Pins.h`](main/Pins.h) — change them there.

## Wiring notes

- Tie the BTS7960 `R_EN` and `L_EN` pins **high** (3.3 V); this code drives
  `RPWM`/`LPWM` only.
- Remove the L298N `ENA` jumper so the pin accepts PWM instead of being
  strapped to 5 V.
- The STM32 and every driver module must share a **common ground**.
- The F401CC is **not 5 V tolerant** on all pins. The L298N logic inputs accept
  3.3 V as a logic high, but do not feed 5 V back into the STM32.

## Structure

```
main/
├── main.ino          demo: sweeps each motor forward then backward
├── Pins.h            pin map and PWM frequency
├── MotorDriver.h/cpp abstract base: forward / backward / stop
├── L298N.h/cpp       IN1 + IN2 direction, ENA speed
├── CytronMD10A.h/cpp DIR direction, PWM speed
├── BTS7960.h/cpp     one PWM per half bridge
└── MotorAPI.h/cpp    procedural wrappers (task sheet sections 2-4)
```

## API

Speed is signed throughout: `+255` is full forward, `-255` full reverse, `0`
stop. Values outside that range are clamped.

```cpp
L298N       l298n(L298N_IN1_PIN, L298N_IN2_PIN, L298N_ENA_PIN);
CytronMD10A cytron(CYTRON_DIR_PIN, CYTRON_PWM_PIN);
BTS7960     bts(BTS_RPWM_PIN, BTS_LPWM_PIN);

l298n.begin();
l298n.forward(200);
l298n.backward(120);
l298n.stop();
l298n.drive(-80);      // signed form
```

Because all three derive from `MotorDriver`, they are interchangeable:

```cpp
MotorDriver* motors[] = { &l298n, &cytron, &bts };
motors[i]->forward(150);
```

`MotorAPI.h` exposes the same behaviour through the procedural signatures given
in the task sheet, forwarding to the classes above so the logic is not
duplicated:

```cpp
L298N_init(IN1, IN2, ENA);
L298N_drive(IN1, IN2, ENA, speed_in_pwm);
Cytron_init(DIR, PWM);
Cytron_drive(DIR, PWM, speed_in_pwm);
BTS_init(RPWM, LPWM);
BTS_drive(RPWM, LPWM, speed_in_pwm);
```

## Environment setup

1. Install the **Arduino IDE 2.x**.
2. In *Settings → Additional Boards Manager URLs*, add:
   ```
   https://github.com/stm32duino/BoardManagerFiles/raw/main/package_stmicroelectronics_index.json
   ```
3. In *Tools → Board → Boards Manager*, install **STM32 MCU based boards**
   (built against 3.0.0), then restart the IDE.
4. Select *Tools → Board → Generic STM32F4 series*, then
   *Board part number → BlackPill F401CC*.
5. Install **STM32CubeProgrammer** for flashing. If you have STM32CubeIDE it
   already ships a copy — put its `tools/bin` directory on your `PATH`.

## Build

Open `main/main.ino` in the Arduino IDE and compile, or use the CLI:

```bash
arduino-cli compile --fqbn "STMicroelectronics:stm32:GenF4:pnum=BLACKPILL_F401CC" main
```

Upload over DFU with the board in bootloader mode (hold BOOT0, tap NRST):

```bash
arduino-cli upload --fqbn "STMicroelectronics:stm32:GenF4:pnum=BLACKPILL_F401CC" main
```

Verified: builds clean with `--warnings all`, using 6% of flash and 2% of RAM.
