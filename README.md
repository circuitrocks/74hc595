# 74HC595 — 8-bit shift register

Sample sketch for the **[74HC595 Shift Register](https://circuit.rocks/products/74hc595-shift-register-3-pack)**, sold by [Circuitrocks](https://circuit.rocks/).

Drives 8 outputs from just 3 Arduino pins. Runs a "Knight Rider" bounce across 8 LEDs. **No external library required** — uses the built-in `shiftOut()`.

## What you need

- 1x 74HC595 (DIP-16)
- 1x Arduino Uno (or compatible)
- 8x LEDs + 8x 220 Ω resistors
- 1x breadboard + jumper wires

## Wiring

74HC595 pin 1 is at the notch/dot. Pins:

| 74HC595 pin | Name  | Connect to              |
|-------------|-------|-------------------------|
| 16          | VCC   | Arduino 5V              |
| 8           | GND   | Arduino GND             |
| 10          | SRCLR | 5V (tie high — reset off)|
| 13          | OE    | GND (tie low — outputs on)|
| 14          | SER   | Arduino D11 (data)      |
| 12          | RCLK  | Arduino D8 (latch)      |
| 11          | SRCLK | Arduino D12 (shift clock)|
| 15, 1–7     | Q0–Q7 | 8× (LED → 220 Ω → GND)  |

## How it works

1. `shiftOut()` clocks 8 bits into the register one at a time on SRCLK.
2. Pulsing RCLK (latch) copies all 8 bits to the Q0–Q7 outputs simultaneously.
3. Because the outputs only change on the latch, there's no flicker while shifting.

## Cascading

Chain multiple 74HC595s for 16, 24, 32+ outputs: connect **Q7' (pin 9)** of one chip to **SER (pin 14)** of the next. Share RCLK and SRCLK across all chips. Then `shiftOut()` twice (or more) before latching.

## More info & pinout

[74HC595 pinout & wiring (circuit.rocks)](https://circuit.rocks/products/74hc595-shift-register-3-pack)

## Troubleshooting

- **All LEDs on or all off** — check OE (pin 13) is LOW and SRCLR (pin 10) is HIGH. Floating either one breaks it.
- **Outputs flicker while updating** — RCLK latch isn't wired, so outputs follow the shift directly. Wire pin 12 to D8.
- **LEDs very dim** — you skipped the current-limiting resistors, or the 74HC595 can't source enough current for 8 bright LEDs at once (20 mA/pin, 70 mA total chip limit). Use lower-current LEDs or a driver.

## License

MIT — see [LICENSE](LICENSE).

## Got stuck?

Drop by [circuit.rocks](https://circuit.rocks/) — happy to help our customers get their modules working.
