# ControlArduinoWithPhone — Musical Motion Lights

**A phone-controlled musical light and walk-by chime system by [Tech-World LLC](https://tech-worldllc.com).**

Version **2.0.1** restores the original HC-05 Arduino experiment as an educational embedded system with selectable songs, mathematical tone generation, PWM lighting and motion activation.

> Reference firmware, not yet validated on original hardware. The original sensor for this combined controller, pinout and fifth melody are not known. The companion historical music-box sketch confirms an ultrasonic proximity implementation.

## Features

- Bluetooth classic serial terminal on Android via HC-05; USB serial works too.
- Five built-in simplified traditional melodies: O Christmas Tree, We Wish You a Merry Christmas, Ode to Joy, Joy to the World and Jingle Bells (provisional fifth title).
- Frequency calculated mathematically from each note; no audio recordings, SD card or MP3 player required.
- LED pulse and decay synchronized to each note using PWM.
- Motion-triggered playback with sensor warm-up, edge detection and cooldown; optional ultrasonic proximity mode.
- Immediate manual song override; stop and hold in manual mode until motion is reenabled.
- Nonblocking playback state machine and retained original LED/menu commands.

## Phone terminal

Pair a compatible Android phone with the HC-05 using its configured pairing PIN. Open a trusted Bluetooth **classic SPP** terminal and connect. Send **?** or **3** to display the menu.

| Command | Action |
| --- | --- |
| 1 / 2 | Idle LED on / off |
| 3 / ? | Show terminal menu |
| 4 / A | O Christmas Tree |
| 5 / B | We Wish You a Merry Christmas |
| 6 / C | Ode to Joy |
| 7 / D | Joy to the World |
| 8 / E | Jingle Bells |
| P | Replay selected song |
| X | Stop and enter manual mode (no automatic chimes) |
| M | Toggle automatic motion activation |
| L | Toggle light effects |
| + / - | Adjust maximum LED brightness |
| S | Show selected song, playback state, mode and brightness |

Selecting a melody interrupts the current song immediately and updates the song used by motion mode. Motion never interrupts a playing song. After X, songs can still be selected manually; M reenables motion. On boot, auto mode is enabled with song 4 selected. Send each command individually; CR/LF is ignored. HC-05 is not BLE; ordinary iOS applications generally do not support generic SPP modules.

## Wiring (assumed Uno R3 / classic Nano)

| Function | Arduino pin | Connection |
| --- | --- | --- |
| Bluetooth RX | D10 | HC-05 TXD; verify logic compatibility |
| Bluetooth TX | D11 | HC-05 RXD via 1 kΩ series / 2 kΩ to ground divider |
| Sound | D8 | Suitable high-impedance piezo or amplifier input |
| Musical light | D5 | LED with 330 Ω series resistor to ground |
| Status light | D13 | Built-in LED |
| Motion input | D2 | Compatible PIR OUT; 10 kΩ pull-down to ground |
| Ground | GND | Common ground |

Use the exact HC-05 breakout and PIR module specifications for power. A regulated breakout supply is not the same as its 3.3 V UART logic. **Never drive a low-impedance 4 Ω or 8 Ω speaker directly from an Arduino GPIO.** Use a suitable powered audio amplifier and correctly rated speaker, with attenuation/coupling according to the amplifier datasheet. Do not ground a bridged amplifier output. External lights require an appropriately rated driver and power supply. Low-voltage only.

## Original-style ultrasonic option

The [original lighthouse music-box sketch](https://github.com/jaredfutch/Music-Box-with-Arduino/blob/main/Let_Your_Light_Shine.ino) used a trigger/echo distance sensor, a speaker and LED, with a 20 cm threshold and microsecond half-period tone generation. This version can recreate the proximity behavior: set `USE_SONAR = true` in the canonical sketch, connect a compatible 5 V ultrasonic sensor TRIG to D6 and ECHO to D7 on the 5 V Uno/classic Nano, and follow its power specifications. Sonar enters the near state at approximately 20 cm, leaves beyond 25 cm, and polls every 100 ms; a missing echo does not trigger a song. The original companion repository is preserved unchanged. The new pinout avoids conflicts with the HC-05, speaker and PWM LED.

## Install

Install Arduino AVR Boards in Arduino IDE. Open [controlwithphone/controlwithphone.ino](controlwithphone/controlwithphone.ino), choose Uno or the appropriate classic Nano variant and upload. No external Arduino libraries are needed beyond the AVR core's SoftwareSerial. Use USB Serial Monitor at 9600 to test without Bluetooth. HC-05 UART must be configured for 9600 or the firmware adjusted to match it. Change default pairing credentials if supported and restrict physical access; no application-layer authentication is implemented.

The original root sketch is retained as a historical example. The folder above is the canonical version 2 sketch. See [hardware and test plan](docs/hardware-and-tests.md) and [frequency mathematics](docs/sound-math.md).

## Architecture

- melodies.h: pitch/duration arrays in program flash.
- logic.h: frequency, note timing, LED envelope, song command mapping and motion edge/cooldown functions.
- controlwithphone.ino: hardware I/O, cooperative playback and terminal interface.
- tests/logic_test.cpp: host-side mathematical and motion logic regression tests.

Host test command: `g++ -std=c++11 tests/logic_test.cpp -o /tmp/motion-lights-test && /tmp/motion-lights-test`.

The arrangements are simplified recreations, not recovered original compositions/firmware. Physical AVR compilation, audible melody verification and HC-05/PIR/sonar/speaker tests remain necessary before treating this as operational.
