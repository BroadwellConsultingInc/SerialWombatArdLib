\file SerialWombat.h
\mainpage Serial Wombat Arduino Library

The Serial Wombat Arduino library lets an Arduino, ESP32 or other Arduino-compatible
host configure a Serial Wombat chip and read or write its pins. The chip can count
encoder steps, debounce buttons or generate servo pulses while your sketch does
other work.

This guide covers the **Serial Wombat 4B (SW4B), 8B (SW8B), 8C (SW8C) and
18AB (SW18AB)**. Check the chip model, pin number and installed firmware image
before choosing a class. Two chips running the same firmware version can support
different pin modes.

The [Python and C# libraries](https://www.serialwombat.com/docs-links) use similar
pin mode concepts. The examples and signatures here are for Arduino.
See the [SW8B, SW8C and SW18AB User Guide](https://docs.google.com/document/d/1HALZSg9vSa9lSMbJIulVIn3Gp7B18Gb1brAKQQVE670/edit?usp=sharing)
or the [SW4B guide and other downloads](https://www.serialwombat.com/docs-links).

Choose a chip and connection
=============================

| Model | Host interface | Serial Wombat pin numbers | Typical supply | I2C address (7-bit) |
|:------|:---------------|:--------------------------|:---------------|:--------------------|
| SW4B | I2C | 0–3, pin 0 is input only | 3.3 V or 5 V | 0x6C–0x6F, preprogrammed |
| SW8B (CH32V003) | I2C | 0–7 | 3.3 V or 5 V on PCB0029 | 0x60 by default, 0x60–0x6F via jumpers on PCB0029 |
| SW8C (CH32V006) | I2C | 0–7 | Board dependent, e.g. 3.3 V on YELLOW | Base address 0x60, check board settings |
| SW18AB | I2C or UART | 0–19, with two pins reserved for the host | 3.3 V at the chip | 0x6B by default, selected by ADDR resistor |

Use the board's wiring guide for the supply and logic levels. An onboard regulator
can make the board input voltage different from the chip supply. On the SW18AB,
the ADDR connection selects the interface. Reserve pins 3 and 4 for I2C or
7 and 9 for UART. The other 18 pins are available for application use.

Read an analog input on the SW8B
=================================

Install **SerialWombat** from the Arduino IDE Library Manager. Connect SDA, SCL
and ground to the host, power the board and provide I2C pull-ups if needed.
For this example, connect a potentiometer across the SW8B supply and ground
with its wiper on SW8B pin 0. Use the **Default** firmware image.

\code{.cpp}
#include <Wire.h>
#include <SerialWombat.h>

SerialWombatChip sw;
SerialWombatAnalogInput knob(sw);
bool ready = false;

void setup()
{
    Serial.begin(115200);
    Wire.begin();
    if (sw.begin(Wire, 0x60) < 0 || !sw.queryVersion() || sw.inBoot)
    {
        Serial.println("Check power, wiring, I2C address and application firmware.");
        return;
    }
    if (!sw.isPinModeSupported(PIN_MODE_ANALOGINPUT))
    {
        Serial.println("Select an SW8B image with Analog Input.");
        return;
    }
    sw.registerErrorHandler(SerialWombatSerialErrorHandlerBrief);
    ready = knob.begin(0) >= 0;
}

void loop()
{
    if (ready)
    {
        Serial.println(sw.readPublicData(0));
    }
    delay(100);
}
\endcode

Open the Serial Monitor at 115200 baud. Turning the knob should move the reading
between approximately 0 and 65535. This is the normalized 16-bit range, even
when the physical ADC has fewer bits of resolution.

Create one SerialWombatChip per device and pass it to each pin object.
SerialWombatChip::begin() resets the device by default. To connect to an
already configured device without requesting a reset, use
`sw.begin(Wire, 0x60, false)`. For an SW18AB wired for UART, use
`sw.begin(Serial1)` on a host with a spare hardware serial port.
Keep debug output on a separate port.

[Arduino example sketches](https://github.com/BroadwellConsultingInc/SerialWombatArdLib/tree/main/examples)
include configurations for additional boards and pin modes.

Select a firmware image
========================

SerialWombatChip::queryVersion() updates the model, firmware revision and
bootloader flag. A bootloader can answer a version request. Check `sw.inBoot`
before configuring pins. Use the board markings to distinguish SW8B from SW8C.
SerialWombatChip::isPinModeSupported() checks a mode where supported by the
firmware. It cannot tell you whether a particular pin or optional feature is suitable.

SW8B firmware choices
----------------------

Each SW8B firmware image contains a different set of pin modes. Choose one image
that includes **all** the modes your application needs. For example, the
SW8B 2.2.6 Default image includes Servo and Analog Input but omits Debounced
Input. Front Panel includes Debounced Input but omits Servo.

| SW8B image (2.2.6) | Selected uses |
|:-------------------|:--------------|
| Default | Analog input, servo, PWM, H-bridge and quadrature encoder |
| Front Panel | Buttons, encoders, PWM and Random Blink |
| TM1637 | Seven-segment display, analog input and buttons |
| Keypad | Matrix keypad and buttons |
| Communications | Hardware UART, software UART, SPI and queued pulses |
| Ultrasonic Distance | Distance sensor, servo and pulse timing |
| Brushed Motor | H-bridge, feedback input, encoder and pulse timing |
| IR | Infrared receive and transmit, servo and PWM |

See the [SW8B release catalog](https://github.com/BroadwellConsultingInc/SerialWombat/tree/main/SerialWombat8B/releases/latest)
for the full lists. If no image includes the combination you need, consider a
[custom SW8B build](https://youtu.be/cxfktizCmNE) or another chip.

SW8C firmware choices
----------------------

The SW8C has more room for pin modes and user data than the SW8B. Its
[application build settings](https://github.com/BroadwellConsultingInc/SerialWombat/blob/main/SerialWombat8C/SerialWombat8CApp/User/swFeatureEnable.h)
include analog input, servo, PWM, debounced input, TM1637 and WS2812 support.
Check the firmware supplied with your board. In the
[SW8C release catalog](https://github.com/BroadwellConsultingInc/SerialWombat/tree/main/SerialWombat8C/releases/latest),
only entries under `images` represent downloadable applications. An empty list
means no prebuilt application is available there.

SW18AB firmware and updates
----------------------------

The [SW18AB Standard image](https://github.com/BroadwellConsultingInc/SerialWombat/tree/main/SerialWombat18A_18B/releases/latest)
combines many modes in one application. Pin restrictions still apply.

In **WombatPanel**, connect to the device and choose **Download New Firmware**
to review the images available for that chip. Check the model and required modes
before programming. Use an application image intended for that model.
See the [Arduino firmware update examples](https://github.com/BroadwellConsultingInc/SerialWombatArdLib/tree/main/examples/FirmwareUpdate)
for an alternative update method.

Choose a pin mode
==================

A pin mode defines the work the chip performs on a pin. Configure the mode in
`setup()`, usually with `begin()`. SerialWombatServo uses `attach()`.
Pin numbers refer to the Serial Wombat chip, not the Arduino header.
Some modes need several pins or shared hardware resources.

SW4B pin selection
-------------------

- Pins 0–3 support digital input, button debouncing, pulse timing, quadrature
  encoder inputs and UART receive.
- Pins 1–3 also support digital output, analog input, protected output, PWM,
  servo, UART transmit and watchdog. Pin 0 cannot drive an output.

SW18AB pin selection
---------------------

- General-purpose pins support digital I/O, buttons, pulse timing, encoders,
  servo and PWM. Reserve the two host communication pins first.
- Analog input, capacitive touch and resistance input use pins 0–4 and 16–19.
  Pins 3 and 4 are unavailable for analog use when I2C is the host interface.
- Enhanced digital functions such as high-frequency servo, hardware UART,
  WS2812 and enhanced PWM require enhanced pins. Exclude pins 5, 6 and 8
  as well as the host communication pins.

Arduino class reference by task
--------------------------------

The following directory spans the family. Check the model and image above
before using a class. Some extended classes retain the suffix `_18AB`.
For example, SerialWombatServo_18AB adds scaled output controls that can also
be used on an SW8B build with Servo and the corresponding scaling features.
The suffix alone does not establish support for a particular operation.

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

\warning Changing a pin from one mode to another can leave hardware peripherals configured. Reset the chip before testing a different configuration.

Connect inputs to outputs
==========================

Each pin has a 16-bit **public data** value. Its meaning depends on the mode.
An analog input normally reports 0–65535 across the ADC range. A PWM output
uses 0–65535 for 0–100% duty cycle. A pulse timer can report time in
microseconds. Check units before connecting two modes.

Use SerialWombatChip::readPublicData() to read a value and
SerialWombatChip::writePublicData() to set a writable value. SerialWombatDataSource
also identifies internal values such as the supply voltage in millivolts
and the number of packets received.

For example, to control LED brightness with a potentiometer on an SW8B
Default build or SW18AB:

1. Configure an analog-capable pin as an analog input.
2. Configure a second pin as a PWM output.
3. Set the PWM scaled output source to the analog input pin. With the full
   input and output ranges, half supply gives approximately 50% duty cycle.

The chip updates the output without the host reading and rewriting each sample.

- **Processed Input** (SerialWombatAbstractProcessedInput) can average, filter,
  invert or transform measurements before publishing them.
- **Scaled Output** (SerialWombatAbstractScaledOutput) can map a source value
  to an output range. Depending on the build, options include inversion,
  rate limiting, hysteresis, PID control, timeout and endstop handling.
- **Pulse on Change** (SerialWombatPulseOnChange) watches a public data value
  and generates a pulse when the configured change occurs.

Save a configuration for startup
=================================

On firmware supporting **Self Configuration**, the chip can replay stored
commands at power-up. In WombatPanel, test the pin settings, capture the
configuration commands in initialization order, then store the sequence.
Power-cycle the board with the host sketch stopped and verify the result.
WombatPanel can also generate Arduino configuration code for use in a sketch.

The SW8B can store up to 24 eight-byte command packets and the SW18AB up to
170. A single pin can require several packets.
SerialWombatChip::isConfiguredWithStartupCommands() checks the SW8B startup
area. The current SW18AB implementation returns false unconditionally, so
verify SW18AB startup behavior by power-cycling the board.

User Buffer
============

The User Buffer is shared RAM for features such as queues, display data and
WS2812 patterns. It is separate from nonvolatile startup commands.
The application firmware defines these sizes in `deviceSpecific.h`:

| Chip | User Buffer size |
|:-----|-----------------:|
| SW8B | 128 bytes |
| SW8C | 4092 bytes |
| SW18AB | 8192 bytes |

Check your build before assigning offsets. Allocate a distinct region for
each user of the buffer, including any queue headers or other overhead.
For example, a region starting at byte 0 with length 32 occupies bytes 0–31.
The next region can start at byte 32.

Troubleshooting and diagnostics
================================

- **No response:** Check power, common ground, SDA, SCL, pull-ups and the
  7-bit address. For UART, verify the SW18AB ADDR selection and cross TX and RX.
- **A sketch compiles but a pin does not work:** Check the installed image,
  pin capabilities and reserved pins. Check configuration calls for errors.
  The example above sends protocol errors to the Serial Monitor using
  SerialWombatChip::registerErrorHandler(). Error reporting varies by firmware.
- **Unexpected analog readings:** Check the reference supply using
  SerialWombatChip::readSupplyVoltage_mV() and verify the selected public data
  source and filter settings.
- **Device identification:** SerialWombatChip::readUniqueIdentifier() fills
  `uniqueIdentifier` and `uniqueIdentifierLength` on supported devices.
- **Other device functions:** See SerialWombatChip::sleep4B(),
  SerialWombatChip::sleep8B(), SerialWombatChip::wake() and the SW18AB
  die temperature estimate from SerialWombatChip::readTemperature_100thsDegC().

Video tutorials and resources
==============================

- [SW4B getting started with I2C](https://www.youtube.com/watch?v=UZOnq2FdrvU)
- [SW8B PCB0029 getting started with Arduino and firmware selection](https://www.youtube.com/watch?v=M_dcgEdSnF8)
- [SW18AB getting started with I2C or UART](https://www.youtube.com/watch?v=mYTGZtJX6po)
- [Double-click detection, toggle and endstops in firmware 2.2.6](https://www.youtube.com/watch?v=fjP10aMeMXI)
- [Unique device identification](https://youtu.be/IHTcKyXT_2Q)
- [Debugging packets with the Saleae protocol analyzer](https://youtu.be/cL7kUm9qjvU)
- [Serial Wombat firmware source](https://github.com/BroadwellConsultingInc/SerialWombat)
- [User guides, WombatPanel and library downloads](https://www.serialwombat.com/docs-links)

\htmlonly
<iframe width="560" height="315" loading="lazy" title="SW4B I2C tutorial" src="https://www.youtube.com/embed/UZOnq2FdrvU" allowfullscreen></iframe>
<iframe width="560" height="315" loading="lazy" title="SW8B Arduino tutorial" src="https://www.youtube.com/embed/M_dcgEdSnF8" allowfullscreen></iframe>
<iframe width="560" height="315" loading="lazy" title="SW18AB I2C and UART tutorial" src="https://www.youtube.com/embed/mYTGZtJX6po" allowfullscreen></iframe>
\endhtmlonly

Serial Wombat is a registered trademark of Broadwell Consulting Inc. in the USA.
See [trademark usage](https://www.serialwombat.com/copyright-tm).
