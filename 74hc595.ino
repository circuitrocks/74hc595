/*
 * 74HC595 Shift Register Demo
 * ----------------------------
 * Drives 8 outputs from just 3 Arduino pins using a 74HC595 serial-in,
 * parallel-out shift register. Runs a "Knight Rider" bounce across 8 LEDs.
 *
 * No external library required — uses built-in shiftOut().
 *
 * Target board: Arduino Uno (or any Arduino)
 * Wiring (74HC595 DIP-16, pin 1 at the notch):
 *   Pin 16 VCC   -> Arduino 5V
 *   Pin  8 GND   -> Arduino GND
 *   Pin 10 SRCLR -> Arduino 5V   (active low reset — tie high)
 *   Pin 13 OE    -> Arduino GND  (active low output enable — tie low)
 *   Pin 14 SER   -> Arduino D11  (serial data in)
 *   Pin 12 RCLK  -> Arduino D8   (latch / storage clock)
 *   Pin 11 SRCLK -> Arduino D12  (shift clock)
 *   Pins 15,1-7 = Q0..Q7 outputs -> 8x LED + 220 ohm resistor to GND
 *
 * (c) 2026 Circuitrocks. Released under the MIT License.
 * https://github.com/circuitrocks
 */

const uint8_t DATA_PIN  = 11;   // SER   (pin 14)
const uint8_t LATCH_PIN = 8;    // RCLK  (pin 12)
const uint8_t CLOCK_PIN = 12;   // SRCLK (pin 11)

void writeByte(uint8_t value) {
  digitalWrite(LATCH_PIN, LOW);
  shiftOut(DATA_PIN, CLOCK_PIN, MSBFIRST, value);
  digitalWrite(LATCH_PIN, HIGH);   // latch pushes the shifted byte to outputs
}

void setup() {
  pinMode(DATA_PIN, OUTPUT);
  pinMode(LATCH_PIN, OUTPUT);
  pinMode(CLOCK_PIN, OUTPUT);
  Serial.begin(9600);
  Serial.println(F("74HC595 demo: bouncing light on Q0..Q7"));
}

void loop() {
  // Forward
  for (uint8_t i = 0; i < 8; i++) {
    writeByte(1 << i);
    delay(100);
  }
  // Back
  for (int8_t i = 6; i > 0; i--) {
    writeByte(1 << i);
    delay(100);
  }
}
