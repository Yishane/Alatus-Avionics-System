# nRF24L01 Testing

Two sketches to check that the radios can talk to each other. The transmitter alternates between sending 90 and 0 once a second, and the receiver moves the rudder servo to whatever it gets.

| Sketch | Environment | Port |
|---|---|---|
| `transmitter/transmitter.cpp` | `nRF_Test_Transmitter` | COM8 |
| `Receiver/Receiver.cpp` | `nRF_Test_Receiver` | COM12 |

## Settings (both radios have to match)

| Item | Value |
|---|---|
| CE / CSN pins | 9 / 10 |
| Address | `"00001"` |
| Channel | `0x2F` (47) |
| Data rate | 2 Mbps |
| Power | `RF24_PA_LOW` (bench testing) |

The receiver's servos are on pins 3 (rudder), 4 (left aileron), 5 (right aileron) and 6 (elevator).

## Running it

1. Upload each sketch to its own Nano.
2. Open the Serial Monitor at **115200 baud**.
3. The transmitter prints `(ack received)` when the receiver got the value.

If it says the radio could not be detected, check your wiring and power.

## Note

This transmitter only sends a single number. The flight code expects a `Packet` (`roll_angle`, `pitch_angle`, `throttle`), so it can't be used to control the plane as is.
