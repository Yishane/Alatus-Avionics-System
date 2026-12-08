# nRF24L01 Testing: Getting Two Arduinos to Talk Wirelessly

These two programs check that the radios can talk to each other. One Arduino (the **transmitter**) sends a number once a second, switching between 90 and 0. The other one (the **receiver**) gets the number and moves a servo to that angle.

The transmitter's output looks like this:

```
Sent angle = 90 (ack received)
Sent angle = 0 (ack received)
Sent angle = 90 (ack received)
```

And the receiver's looks like this:

```
Received: 90
Received: 0
Received: 90
```

If you see both of those and the rudder servo is flicking back and forth, your radios work.

---

## 1. The big idea

Think of the radios like walkie-talkies. To hear each other, both people have to be on the same channel, and you have to know who you're talking to. The nRF24L01 is the same:

- **Channel:** which frequency they talk on. Both have to match.
- **Address:** a 5 character "name" for the connection, so the receiver only listens to messages meant for it. Both have to match.
- **Data rate:** how fast they talk. Both have to match.

There's also something walkie-talkies don't do: the **ack** (short for acknowledgement). When the receiver gets a message, its radio automatically fires back a tiny "got it!". That's how the transmitter knows if the message arrived, and you don't have to write any code for it on the receiving end.

---

## 2. Settings (both radios have to match)

| Item | Value | What it means |
|---|---|---|
| CE / CSN pins | 9 / 10 | The two control wires going to the radio |
| Address | `"00001"` | The name of the connection |
| Channel | `0x2F` (47) | The frequency |
| Data rate | 2 Mbps | How fast the data goes |
| Power | `RF24_PA_LOW` | How hard it "shouts". Low is plenty on a desk |

---

## 3. Wiring

The radio wiring is the same on both Arduinos.

| nRF24L01 | Arduino Nano |
|---|---|
| VCC | **3.3V** |
| GND | GND |
| CE | D9 |
| CSN | D10 |
| SCK | D13 |
| MOSI | D11 |
| MISO | D12 |
| IRQ | Not connected |

**The radio's VCC goes to 3.3V, not 5V.** 5V on VCC can fry it. The only exception is if you're using one of those adapter boards with its own voltage regulator, which is made to take 5V.

SCK, MOSI and MISO are the wires for **SPI**, which is how the Arduino talks to the radio (like I2C for the MPU-6050, but faster and with more wires).

The receiver also has servos:

| Servo | Arduino Nano |
|---|---|
| Rudder | D3 |
| Left aileron | D4 |
| Right aileron | D5 |
| Elevator | D6 |

Only the **rudder** moves in this test. The other three just get set to 90° and stay there.

---

## 4. What the programs do, in order

### Transmitter

**Once, when it turns on (`setup()`):**

1. Start the Serial Monitor connection.
2. Start the radio. If it can't be found, print an error and stop there.
3. Set the power, data rate and channel.
4. Open a "writing pipe" to the address, and switch to **talking mode** (`stopListening()`).

**Indefinitely after that (`loop()`):**

1. Send 90, and print whether the receiver got it.
2. Wait 1 second.
3. Send 0, and print whether the receiver got it.
4. Wait 1 second, then repeat.

The code does this with a `for` loop and `i % 2`. The `%` gives the remainder after dividing, so `i % 2 == 0` is true for even numbers (send 90) and false for odd ones (send 0).

### Receiver

**Once, when it turns on (`setup()`):**

1. Start the Serial Monitor connection.
2. Attach the 4 servos and set them all to 90°.
3. Start the radio. If it can't be found, print an error and stop there.
4. Set the power, data rate and channel.
5. Open a "reading pipe" on the address, and switch to **listening mode** (`startListening()`).

**Indefinitely after that (`loop()`):**

1. Check if a message is waiting.
2. If there is one, read it, print it, and move the rudder.
3. Wait 1 second.

**Why set the servos to 90° first?** 90 is the middle of a servo's range. They need to be at 90 when you screw the arms on and install them on the plane, so they can move equally both ways.

---

## 5. Sending and receiving a number

The transmitter sends like this:

```cpp
radio.write(&servo_angle, sizeof(servo_angle))
```

And the receiver reads like this:

```cpp
radio.read(&angle, sizeof(angle));
```

The radio doesn't know what a "number" is. It just moves bytes, so we have to tell it two things:

| Part | What it means |
|---|---|
| `&servo_angle` | **Where** the data is. The `&` means "the memory address of" |
| `sizeof(servo_angle)` | **How many bytes** there are. An `int` on the Nano is 2 bytes |

Both sides have to agree on what's being sent. Here they both use an `int`.

### Why the address is `[6]` when it's 5 characters

```cpp
const byte address[6] = "00001";
```

In C, text in quotes always has a hidden extra byte on the end (a **null byte**) that marks where it stops. So `"00001"` takes up 6 spots. The radio only uses the first 5.

---

## 6. Running it

| Program | PlatformIO environment | Port |
|---|---|---|
| `transmitter/transmitter.cpp` | `nRF_Test_Transmitter` | COM8 |
| `Receiver/Receiver.cpp` | `nRF_Test_Receiver` | COM12 |

1. Wire up both Nanos (section 3).
2. Upload each program to its own Nano. The port numbers are set in `platformio.ini`, so change them there if your computer gives your boards different ones.
3. Open the Serial Monitor and set it to **115200 baud**.
4. Watch for `(ack received)` on the transmitter, and the rudder moving on the receiver.

### If it doesn't work

| What you see | What it means |
|---|---|
| `The radio could not be detected...` | The Arduino can't talk to its own radio. Check the wiring and power |
| `(no ack)` or `0 (no ack` | The radio sent it, but nothing replied. Check that the receiver is on, and that both have the same channel, address and data rate |
| Works sometimes, drops out other times | Often a power problem. A capacitor (around 10 µF) across the radio's VCC and GND usually helps |

---

## 7. Known limitations

- **It only sends a single number.** The flight code expects a `Packet` with a few values in it, so this transmitter can't be used to control the plane as is.
- **The receiver is slow on purpose.** It only checks for a message once a second because of the `delay(1000)`. That's fine for a test, but way too slow for flying.

---

## 8. Function cheat sheet

### RF24 functions

All of these come from `#include <RF24.h>` and get called on the `radio` object. They're listed in the order you'd use them.

| Function | What it does | Parameters | Returns | Used in |
|---|---|---|---|---|
| `RF24 radio(ce, csn)` | Creates the radio object. | `ce`, `csn`: the pins they're wired to (9, 10) | The radio object | Both |
| `radio.begin()` | Starts up the radio. | None | `true` if the radio was found | Both |
| `radio.setPALevel(level)` | Sets the transmit power. | `level`: `RF24_PA_MIN`, `RF24_PA_LOW`, `RF24_PA_HIGH` or `RF24_PA_MAX` | Nothing | Both |
| `radio.setDataRate(speed)` | Sets how fast data is sent. | `speed`: `RF24_250KBPS`, `RF24_1MBPS` or `RF24_2MBPS` | `true` if it worked | Both |
| `radio.setChannel(channel)` | Picks the frequency. | `channel`: 0 to 125 | Nothing | Both |
| `radio.openWritingPipe(address)` | Sets who we're sending to. | `address`: the 5 byte name | Nothing | Transmitter |
| `radio.openReadingPipe(number, address)` | Sets who we're listening for. | `number`: which pipe, 0 to 5 (we use 1). `address`: the 5 byte name | Nothing | Receiver |
| `radio.stopListening()` | Switches to talking mode. | None | Nothing | Transmitter |
| `radio.startListening()` | Switches to listening mode. | None | Nothing | Receiver |
| `radio.write(&data, size)` | Sends data and waits for the ack. | `&data`: where the data is. `size`: how many bytes | `true` if the ack came back | Transmitter |
| `radio.available()` | Checks if a message is waiting. | None | `true` if there is one | Receiver |
| `radio.read(&data, size)` | Copies the message into a variable. | `&data`: where to put it. `size`: how many bytes | Nothing | Receiver |

### Servo.h functions

| Function | What it does | Parameters | Returns | Used in |
|---|---|---|---|---|
| `servo.attach(pin)` | Tells the Arduino which pin the servo is on. | `pin`: the pin number | A channel number (we ignore it) | Receiver |
| `servo.write(angle)` | Moves the servo. | `angle`: 0 to 180 degrees | Nothing | Receiver |

### Everything else

| Function | What it does | Parameters | Returns | Used in |
|---|---|---|---|---|
| `Serial.begin(baud)` | Starts the connection to the computer. | `baud`: speed, we use 115200 | Nothing | Both |
| `Serial.print(thing)` | Sends text or a number to the Serial Monitor. | `thing`: what to print | How many bytes were sent | Both |
| `Serial.println(thing)` | Same, then starts a new line. | `thing`: what to print | How many bytes were sent | Both |
| `delay(ms)` | Pauses the program. | `ms`: how long, in milliseconds | Nothing | Both |

---

## 9. Quick reference

| Name in code | Value | What it means | Used in |
|---|---|---|---|
| `radio` | pins 9, 10 | The radio object | Both |
| `address` | `"00001"` | Name of the connection | Both |
| `servo_angle` | `90` | First angle sent | Transmitter |
| `servo_angle2` | `0` | Second angle sent | Transmitter |
| `angle` | | The number that was received | Receiver |
| `rudder_pin` | `3` | Rudder servo pin | Receiver |
| `left_aileron_pin` | `4` | Left aileron servo pin | Receiver |
| `right_aileron_pin` | `5` | Right aileron servo pin | Receiver |
| `elevator_pin` | `6` | Elevator servo pin | Receiver |

These programs don't have any functions of their own, everything happens in `setup()` and `loop()`.
