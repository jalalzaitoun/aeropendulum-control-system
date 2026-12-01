# Hardware and control-box documentation

![Physical prototype](../media/prototype.jpg)

## Installed components

| Component | Specification / evidence |
| --- | --- |
| Controller | Arduino Uno (original report and firmware) |
| Angle sensor | OPKON PRI 50AR8 optical incremental rotary encoder, push-pull, 1024 pulses/revolution (nameplate photo) |
| Encoder supply | Nameplate: 5–24 V DC; used at 5 V (author confirmation) |
| Encoder channels | A and B used; Z is not used by the archived firmware |
| Motor | A2212 BLDC, 1500 KV (author correction; original Arabic report lists 1000 KV) |
| Motor drive | ESC, nominal 30 A rating (author and report) |
| Power supply | 12 V DC (author confirmation); current capacity not established |
| Mechanical assembly | Pivoted arm, propeller, frame and propeller guard |

KV is the nominal motor speed constant in rpm/V, not a power or voltage rating. The ESC's 30 A rating is not a measurement of motor current or the power supply capacity.

## Control box and functional interfaces

![Control-box functional diagram](../media/control-box-diagram.png)

[Editable SVG diagram](../media/control-box-diagram.svg)

This is a functional grouping of the system, reconstructed from the archived firmware and author-confirmed specifications. It does **not** document the physical enclosure layout, terminal numbering, actual wire colors, exact power-distribution circuit, fuse, BEC, or protective-earth arrangement. The 5 V source and Arduino supply method are not established. The dashed lines indicate that the supply topology is not verified. Do not treat this drawing as a validated installation schematic.

## Firmware interface

| Signal | Interface |
| --- | --- |
| Encoder channel A | Arduino D3, falling-edge interrupt |
| Encoder channel B | Arduino D7, direction sensing |
| Encoder Vcc | 5 V used; source unverified |
| Encoder GND | Compatible reference ground required for a direct non-isolated interface |
| ESC command | Arduino D9 |
| ESC DC supply | 12 V DC; current rating and exact connections to verify |
| ESC motor output | Three motor phases; phase order not documented |
| Encoder counts/revolution | 1024 in the archived firmware |
| PID update interval | 15 ms nominal; actual timing not measured |

The nominal angle increment for the implemented x1 counting method is 360/1024 = 0.3515625 degrees/count, assuming direct 1:1 shaft coupling. This is theoretical resolution, not measured accuracy. Channel A falling edges are counted and channel B determines the direction; full x4 quadrature decoding is not implemented in the archived sketches.

## Verification and safety

The installed OPKON encoder is not the S48-series encoder in the earlier reference sheet. Use documentation for the actual OPKON part, not S48 wire colors or pin assignments. Verify the actual push-pull output levels at 5 V, the encoder current demand, and the logic supply capacity. The Arduino Uno is a 5 V logic board ([official specifications](https://store.arduino.cc/products/arduino-uno-rev3)). Never connect 12 V to its I/O or 5 V rail. Check shared signal reference, ESC/BEC arrangement, current rating, suitable protection, and motor/ESC/propeller compatibility before power-up. Avoid paralleling independent 5 V sources unless specifically designed for it. Disconnect the propeller for initial checks and use mechanical guarding during powered tests.

The original report documents an earlier MPU6050 measurement approach. Its third-party wiring illustration is not the final encoder circuit and is not included here.
