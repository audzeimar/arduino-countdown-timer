# Arduino 4-Digit 7-Segment Countdown Timer

An Arduino-based customizable countdown timer using a 4-digit 7-segment display. The project features multiplexed display rendering, an interactive time-setting mode with a blinking cursor, and full playback controls (Start, Pause, and Reset).

## Features
* **Interactive Time Setting:** Adjust minutes and seconds individually before starting the countdown. The active digit blinks to indicate editing mode.
* **Full Playback Controls:** Separate buttons for navigating digits, incrementing values, starting the timer, and pausing/resetting mid-cycle.
* **Efficient Display Multiplexing:** Utilizes direct digital pinning to control a 4-digit display seamlessly without external driver ICs.
* **Non-blocking Timing:** Time tracking is handled using `millis()`, ensuring responsive button inputs and smooth display updates.

## Pin Configuration

### Buttons (Internal Pull-Up)
* `PIN_LEFT` (A4): Navigate and select which digit to edit / Reset timer.
* `PIN_PLUS` (A5): Increment the value of the active digit.
* `PIN_START` (11): Start the countdown.
* `PIN_PAUSE` (10): Pause the active countdown.

### 7-Segment Display
* **Segments (A to DP):** Pins `2, 3, 4, 5, 6, 7, 8, 9`
* **Digits (1 to 4):** Pins `A0, A2, A1, A3` (ordered sequentially from left to right)

## How to Use
1. **Set Time:** When the timer is stopped, use the **Left** button to cycle through the digits (MM:SS). Use the **Plus** button to increment the flashing digit.
2. **Start:** Press the **Start** button to begin the countdown.
3. **Pause:** Press the **Pause** button at any time to pause.
4. **Reset:** Pressing the **Left** button while the timer is running will stop and reset the countdown.

## Setup & Deployment
1. Connect the hardware components according to the pin configuration.
2. Open the code in Arduino IDE or VS Code (with PlatformIO / Arduino extension).
3. Select your board (e.g., **Arduino Nano** / `ATmega328P`).
4. Compile and upload the code to the microcontroller.
