# Frequency and light mathematics

For equal-tempered MIDI note n, f(n) = 440 × 2^((n − 69)/12) Hz. A4 (69) is 440 Hz; C4 (60) is about 261.63 Hz; E4 (64) is about 329.63 Hz; C5 (72) is about 523.25 Hz. An octave doubles the frequency.

Period T = 1/f. A 440 Hz square wave has a period of about 2.273 ms and a half-period of 1.136 ms. Arduino tone() produces a square wave by toggling a pin at the selected frequency. Changing the frequency creates the melody. This is discrete frequency switching, rather than classical carrier-based FM synthesis. The square wave contains harmonics; no digital audio files are played.

At tempo B beats/minute, a quarter note lasts 60000/B milliseconds. An eighth-note tick lasts 30000/B ms. Each note sounds for 85% of the scheduled duration, then rests briefly for articulation. LED duty cycle is controlled separately by analogWrite(): 180/255 is about 70.6% duty. The PWM envelope fades linearly during each note to create a visual beat. On classic Uno, tone() interferes with PWM on D3/D11; D5 is used for lighting and D11 only for digital serial TX.

A nominal 8 Ω speaker at 5 V would imply 625 mA under a simple resistive approximation; this is far beyond an Arduino GPIO rating. Use a suitable amplifier or rated high-impedance passive piezo. Reference: https://docs.arduino.cc/language-reference/en/functions/advanced-io/tone/
