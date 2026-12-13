# Hardware bring-up and acceptance tests

1. With power removed, wire the LED with a series resistor, PIR input with a 10 kΩ pull-down, and common ground. Verify no shorts and module supply/logic ratings.
2. Upload the canonical sketch to an Uno R3 or classic Nano. Open USB serial at 9600. Send ?, 1, 2, S and verify menu, LED and state.
3. Connect the passive piezo or the input of a compatible powered audio driver. Never wire a dynamic speaker directly across a GPIO and ground. Verify volume and supply stability at low volume.
4. Connect HC-05 UART (D10 RX, D11 TX through divider) and pair from a trusted Android SPP terminal. Send ? after connecting to open the menu.
5. Play 4 through 8 individually. Check pitch and tempo by ear or oscilloscope; confirm note-synchronized PWM on D5. While song 4 plays, send 6 and verify immediate override. Send X: audio stops and motion is disabled. Send 5: playback works in manual mode.
6. Send M to enable motion. After at least 30 seconds of warm-up, allow sensor output to return low. Walk past the sensor. The selected song should start once per rising edge, with no restart during playback or within 15 seconds of the last trigger. A new rising edge is required after cooldown. Adjust warm-up according to your sensor specifications.
7. Test L, +, -, 1, 2 and status. Verify all light effects can be turned off without muting music. Test sensor disconnected with pull-down fitted, held-high input, repeated commands, CR/LF, unsupported command, and power cycle.
8. Run the host logic test listed in README and compile using Arduino IDE or arduino-cli for arduino:avr:uno. SoftwareSerial transmission can briefly delay the cooperative scheduler; measure audible jitter on hardware. There is no claim of verified hardware compatibility.

The original physical circuit and exact speaker/sensor are unknown; this pin map is a proposed reconstruction. No mains loads, high-current LED strips without a driver, or direct low-impedance speaker connection.

## Optional original-style ultrasonic test

Set USE_SONAR=true, wire compatible sensor TRIG to D6, ECHO to D7 and power to its rated supply with common ground. For a 5 V Uno/classic Nano, a typical 5 V HC-SR04 echo is compatible; other boards may require level shifting. Check that the system does not trigger with no echo, starts at approximately 20 cm, holds near through 25 cm, and requires a new approach after leaving the detection zone. The bounded pulseIn wait may delay terminal processing and LED envelope updates by up to approximately 25 ms per 100 ms poll; hardware tone continues independently. Test the actual module and distance calibration.
