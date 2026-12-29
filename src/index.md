\file SerialWombat.h
\mainpage Serial Wombat API Reference

This reference documents the APIs for accessing Serial Wombat functionality.
Use SerialWombatChip for general chip functions such as reading the firmware
version, jumping to the bootloader and measuring the system supply voltage.
Use the individual pin mode classes to configure and interact with the state
machines that run on the Serial Wombat chip.

The APIs are designed to be congruent across Arduino/C++, C#, Python,
MicroPython and CircuitPython. This reference shows the Arduino/C++ signatures.
The same classes and operations generally carry over to the other languages,
although syntax and parameter types can differ.

Serial Wombat user guides
==========================

For an overview of how Serial Wombat works, how to build and wire circuits,
and how to update firmware, see the guide for your chip.

- [Serial Wombat 4B User Guide](https://docs.google.com/document/d/17Yo9BP47AQKurbhdC4LvdbfjzZIcXwcul_e3rlrDXAE/edit?usp=sharing)
- [Serial Wombat 8B, 8C and 18AB User Guide](https://docs.google.com/document/d/1HALZSg9vSa9lSMbJIulVIn3Gp7B18Gb1brAKQQVE670/edit?usp=sharing)

General chip functions
======================

| Task | SerialWombatChip method |
|:-----|:------------------------|
| Initialize communication over I2C or UART | SerialWombatChip::begin() |
| Read the firmware version | SerialWombatChip::readVersion() |
| Check for a response and update the model, version and bootloader status | SerialWombatChip::queryVersion() |
| Jump to the bootloader | SerialWombatChip::jumpToBoot() |
| Read the system supply voltage in millivolts | SerialWombatChip::readSupplyVoltage_mV() |
| Check whether the firmware supports a pin mode | SerialWombatChip::isPinModeSupported() |
| Read or write a pin's 16-bit public data value | SerialWombatChip::readPublicData(), SerialWombatChip::writePublicData() |
| Register an error handler | SerialWombatChip::registerErrorHandler() |

Pin mode state machines
=======================

Each pin mode class provides access to a state machine on the chip. For example,
SerialWombatQuadEnc configures a quadrature encoder and reads its position
while the chip counts transitions independently of the host.

Available functions depend on the chip, pin and firmware image. Some extended
classes retain the `_18AB` suffix even when other chips support the same features.

Pin mode APIs and firmware availability
----------------------------------------

Follow a class or method link to see its Arduino/C++ API. **Yes** indicates that
the mode is included. A dash means the mode is absent from the listed builds.
Support for a mode does not guarantee every option on every pin.

- [SW4B](https://github.com/BroadwellConsultingInc/SerialWombat/blob/main/SerialWombat4A_4B/Wombat16F15214.X/protocol.c) follows the firmware's pin mode handlers.
- [SW8B 2.2.6](https://github.com/BroadwellConsultingInc/SerialWombat/blob/main/SerialWombat8B/releases/latest/firmware-catalog.json) lists the image names. **All** means all eight released images. Charlieplex requires a custom build.
- [SW8C](https://github.com/BroadwellConsultingInc/SerialWombat/blob/main/SerialWombat8C/SerialWombat8CApp/User/swFeatureEnable.h) shows features enabled in the application source. The [SW8C catalog](https://github.com/BroadwellConsultingInc/SerialWombat/tree/main/SerialWombat8C/releases/latest) has no prebuilt application images listed.
- [SW18AB Standard 2.2.6](https://github.com/BroadwellConsultingInc/SerialWombat/blob/main/SerialWombat18A_18B/releases/latest/firmware-catalog.json) follows the release catalog. Two differences from the source are explained below the table.

| Pin mode | Arduino API | SW4B | SW8B images | SW8C source | SW18AB Standard |
|:---------|:------------|:----:|:------------|:-----------:|:---------------:|
| Analog Input | \ref SerialWombatAnalogInput, \ref SerialWombatAnalogInput_18AB | Yes | Default, Front Panel, TM1637, Ultrasonic Distance, Brushed Motor, IR | Yes | Yes |
| Blink | \ref SerialWombatBlink | — | All | Yes | Yes |
| Capacitive Touch | \ref SerialWombat18CapTouch | — | — | — | Yes |
| Character LCD | \ref SerialWombatLiquidCrystal | — | — | — | Yes |
| Charlieplex | \ref SerialWombatCharlieplex | — | Custom only | — | Yes |
| Counter | Unverified | — | — | — | Catalog only |
| Debounced Input | \ref SerialWombatDebouncedInput | Yes | Front Panel, TM1637, Keypad, Brushed Motor | Yes | Yes |
| Digital I/O | SerialWombatChip::digitalRead(), SerialWombatChip::digitalWrite(), \ref SerialWombatDigitalInput_18AB, \ref SerialWombatDigitalOutput_18AB | Yes | All | Yes | Yes |
| Frame Timer | SerialWombatChip::writeFrameTimerPin() | — | — | — | Source only |
| Frequency Output | \ref SerialWombatFrequencyOutput, \ref SerialWombatFrequencyOutput_18AB | — | Default, Front Panel | Yes | Yes |
| H Bridge | \ref SerialWombatHBridge, \ref SerialWombatHBridge_18AB | — | Default, Brushed Motor | Yes | Yes |
| Hardware UART | \ref SerialWombatUART | Yes | Communications | Yes | Yes |
| Hardware UART 2 | \ref SerialWombatUART | — | — | Yes | Yes |
| High Frequency Servo | \ref SerialWombatHighFrequencyServo | — | — | — | Yes |
| High Speed Clock | \ref SerialWombatHSClock | — | — | — | Yes |
| High Speed Counter | \ref SerialWombatHSCounter | — | — | — | Yes |
| I2C Controller | SerialWombatChip::sendPacket() (raw packets) | — | — | — | Yes |
| Input Processor | \ref SerialWombatProcessedInputPin | — | Default, Front Panel, Ultrasonic Distance, Brushed Motor | Yes | Yes |
| IR Receive | \ref SerialWombatIRRx | — | IR | Yes | Yes |
| IR Transmit | \ref SerialWombatIRTx | — | IR | Yes | Yes |
| Matrix Keypad | \ref SerialWombatMatrixKeypad | — | Keypad | Yes | Yes |
| MAX7219 Matrix | SerialWombatChip::sendPacket() (raw packets) | — | — | — | Yes |
| Protected Output | \ref SerialWombatProtectedOutput | Yes | — | — | Yes |
| PS/2 Keyboard | \ref SerialWombatPS2Keyboard | — | — | — | Yes |
| Pulse On Change | \ref SerialWombatPulseOnChange | — | Front Panel, TM1637 | Yes | Yes |
| Pulse Timer | \ref SerialWombatPulseTimer, \ref SerialWombatPulseTimer_18AB | Yes | Ultrasonic Distance, Brushed Motor | Yes | Yes |
| PWM Output | \ref SerialWombatPWM, \ref SerialWombatPWM_4AB, \ref SerialWombatPWM_18AB | Yes | Default, Front Panel, Ultrasonic Distance, Brushed Motor, IR | Yes | Yes |
| Quadrature Encoder | \ref SerialWombatQuadEnc, \ref SerialWombatQuadEnc_18AB | Yes | Default, Front Panel, TM1637, Brushed Motor | Yes | Yes |
| Queued Pulse Output | \ref SerialWombatQueuedPulseOutput | — | Communications | Yes | Yes |
| Random Blink | \ref SerialWombatRandomBlink | — | Front Panel | Yes | Yes |
| Resistance Input | \ref SerialWombatResistanceInput | — | — | — | Yes |
| Servo Output | \ref SerialWombatServo, \ref SerialWombatServo_18AB | Yes | Default, Ultrasonic Distance, IR | Yes | Yes |
| Software UART | \ref SerialWombatSWUART | — | Communications | Yes | Yes |
| SPI | \ref SerialWombatSPI | — | Communications | Yes | Yes |
| Throughput Consumer | \ref SerialWombatThroughputConsumer | — | Communications | Yes | Yes |
| TM1637 Display | \ref SerialWombatTM1637 | — | TM1637 | Yes | Yes |
| Ultrasonic Distance | \ref SerialWombatUltrasonicDistanceSensor | — | Ultrasonic Distance | Yes | Yes |
| VGA Output | \ref SerialWombat18ABVGA | — | — | — | Yes |
| Watchdog | \ref SerialWombatWatchdog | Yes | — | — | Yes |
| WS2812 LED Driver | \ref SerialWombatWS2812 | — | — | Yes | Yes |

The SW18AB catalog lists **Counter** (mode 9), but the
[shared firmware dispatcher](https://github.com/BroadwellConsultingInc/SerialWombat/blob/main/SerialWombatPinModes/protocolCommon.c)
has no corresponding handler. For **High Speed Counter** (mode 30), use
SerialWombatHSCounter. **Frame Timer** (mode 21) is enabled in the
[SW18AB source](https://github.com/BroadwellConsultingInc/SerialWombat/blob/main/SerialWombat18A_18B/SerialWombat18A_18B.X/swFeatureEnable.h)
but absent from the catalog. Neither discrepancy has been verified on the released binary.

For modes marked **raw packets**, SerialWombatChip::sendPacket() provides
protocol access without a dedicated Arduino class.

Related APIs
------------

- Use SerialWombatAbstractProcessedInput and SerialWombatAbstractScaledOutput for input processing and output scaling.
- Use SerialWombat18ABDataLogger and SerialWombatQueue for data capture and buffering.

Serial Wombat is a registered trademark of Broadwell Consulting Inc. in the USA.
See [trademark usage](https://www.serialwombat.com/copyright-tm).
