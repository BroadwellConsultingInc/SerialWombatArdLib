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

| Task | Arduino classes and methods |
|:-----|:----------------------------|
| Read or drive a digital pin | SerialWombatChip::digitalRead(), SerialWombatChip::digitalWrite(), SerialWombatDigitalInput_18AB, SerialWombatDigitalOutput_18AB |
| Read a button, keypad or encoder | SerialWombatDebouncedInput, SerialWombatMatrixKeypad, SerialWombatQuadEnc, SerialWombatQuadEnc_18AB |
| Measure voltage, touch or resistance | SerialWombatAnalogInput, SerialWombatAnalogInput_18AB, SerialWombat18CapTouch, SerialWombatResistanceInput |
| Measure pulses or distance | SerialWombatPulseTimer, SerialWombatPulseTimer_18AB, SerialWombatUltrasonicDistanceSensor |
| Generate PWM or frequency | SerialWombatPWM, SerialWombatPWM_4AB, SerialWombatPWM_18AB, SerialWombatFrequencyOutput |
| Drive a hobby servo | SerialWombatServo, SerialWombatServo_18AB, SerialWombatHighFrequencyServo |
| Control a motor driver | SerialWombatHBridge, SerialWombatHBridge_18AB |
| Respond to changes or timeouts | SerialWombatPulseOnChange, SerialWombatProtectedOutput, SerialWombatWatchdog |
| Control LEDs | SerialWombatBlink, SerialWombatRandomBlink, SerialWombatCharlieplex, SerialWombatWS2812 |
| Drive a display | SerialWombatTM1637, SerialWombatLiquidCrystal, SerialWombat18ABVGA |
| Communicate with peripherals | SerialWombatUART, SerialWombatSWUART, SerialWombatSPI, SerialWombatPS2Keyboard |
| Receive or transmit infrared | SerialWombatIRRx, SerialWombatIRTx |
| Generate or count fast signals | SerialWombatHSClock, SerialWombatHSCounter, SerialWombatQueuedPulseOutput |
| Process or record data | SerialWombatProcessedInputPin, SerialWombat18ABDataLogger, SerialWombatQueue |
| Process input values or scale outputs | SerialWombatAbstractProcessedInput, SerialWombatAbstractScaledOutput |

Serial Wombat is a registered trademark of Broadwell Consulting Inc. in the USA.
See [trademark usage](https://www.serialwombat.com/copyright-tm).
