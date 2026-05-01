# Thermostat---Arduino
Thermostat using Arduino tooling

Overview
Thermostat that controls an HVAC unit based on ambient temperature and temperature set point.
Buttons are used to turn to control the temperature set point and the modes of opperation.
This is using LEDs as stand-ins for the actual HVAC unit (blue signals cooling, red signals heating, green signals fan/blower).

Components Used:
* 1x LafVIN Uno R3 Board (Arduino)
* 1x 830 Tie-points Breadboard
* 1x 5mm red LED
* 1x 5mm green LED
* 1x 5mm blue LED
* 3x 220 ohm Resistor
* 1x 10k ohm Resistor
* 1x Thermistor
* 5x push-button switches
* 17x M-M wires (Male to Male jumper wires)
* 4x M-FM wires (Male to Female jumper wires)
* 1x LCD 1602 Module

Pinout:
- Uno R3
*   0 - Unused
*   1 - Unused
*   2 - Button ('+')
*   3 - Unused
*   4 - Button ('-')
*   5 - Unused
*   6 - Button ('mode')
*   7 - Button ('fan/blower')
*   8 - Button ('menu')
*   9 - Unused
*  10 - LED Red   and 220 ohm resistor
*  11 - LED Blue  and 220 ohm resistor
*  12 - LED Green and 220 ohm resistor
*  13 - Unused
*  A0 - Thermistor and 10k ohm resistor
*  A1 - Unused
*  A2 - Unused
*  A3 - Unused
*  A4 - LCD Display (SDA pin)
*  A5 - LCD Display (SCL pin)
*  5V - Bread Board Positive ('+') Rail
* GND - Bread Board Negative ('-') Rail

- LCD Display
* GND - Bread Board Negative ('-') Rail
* VCC - Bread Board Positive ('+') Rail
* SDA - Uno R3 A4 pin
* SCL - Uno R3 A5 pin


Functionality:
- Display
Backlight turns on when any one of the buttons is pressed and stays on for 10 seconds after the last button press.
Top row of display shows temperature as calculated (currently in Farenheit) and bottom row shows the reading from the thermistor.
TODO: Display settings (set temperature, mode, fan) when changing settings.

- Buttons
* All buttons turn the LCD backlight on for 10 seconds from the last press.
* '+' button increases the set temperature (cool to/heat to temperature).
* '-' button dencreases the set temperature (cool to/heat to temperature).
* Mode button changes system operation by cycling through the three modes: off, heat, cool.
* Fan/Blower button changes the mode of fan operation by cycling through the three modes: auto, circulate, on.
** Auto - fan/blower turns on only while the system calls for heating/cooling.
** Circulate - turns the fan/blower on and off for a set amount of time.
** On - turns the fan/blower on indefinitely.
* Menu button - Non-functional currently.
TODO: develop the menu (scheduling, time/date, etc.).

- LEDs
* Blue LED - Shows thermostat's call for cooling.
* Red LED - Shows thermostat's call for heating.
* Green LED - Shows thermostat's call for fan/blower.