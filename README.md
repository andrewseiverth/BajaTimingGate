# Baja Timing Gate

A low-latency, wireless start/finish timing gate system built for **Baja SAE** acceleration and dynamic testing. Powered by dual-core **ESP32-S3-N8R2** microcontrollers communicating over **ESP-NOW**, and through-beam photoelectric sensor.

> **Project Status:** Working Prototype

## Why I Built This

Manual stopwatches introduce human reaction-time variance. Commercial off-the-shelf motorsport timing gates *are expensive* and harder to customize for team data logging. This system aims to give the team repeatable, automated split timing while serving as a new member project to learn embedded systems, CAD, and PCB design.

## Hardware

### Prototype

The prototype uses a dual gate system with two sets of lasers. When the first beam is broken the start time is saved in a variable on the ESP32 (receiver). Then, when the second gate is triggered, the ESP32 (transmitter) sends a packet wirelessly to the first microcontroller over ESP32-NOW that causes the elapsed time to be calculated and displayed on a 3 segment display.

Multiple different laser types were considered before creating a prototype. Retroreflective photoelectric sensor sensors were highly considered because they would eliminate the need for two separate battery packs while offering consistent timing, but a through-beam photoelectric sensor was ultimately chosen due to it's low cost and easy access.

Some of the code associated with the prototype is in the dev branch.

#### Receiver Wiring

- ESP32 connected to laptop for power and for serial output used for debugging
- Laser connected to 12V from battery pack
- Laser connected to ESP32 by optocoupler used to step down higher voltage signal output from laser to 3.3V logic (frying ESP32 not good)
- 3 segment Display (not pictured) to display last time in centiseconds (two decimal places of precision)

![Wiring of Prototype](Docs/images/PrototypeWiring.jpeg)

### Transmitter Wiring

Wiring for laser and ESP32 mirrors receiver, without display

### Other Lasers

The other side of each laser pair are connected to positive and negative terminals of battery pack.

## Next Steps

The end goal of the project is to create a custom PCB in a 3D printed enclosure created in CAD for durability with documentation, so that the project can be used for real testing by other team members.

Further testing may be done with the prototype to optimize the code (task pinning to certain cores for more accurate timing).

A method of viewing the results needs to be determined. Possible options include:

- 3 Segment Display
- microSD card
- webserver on ESP32
