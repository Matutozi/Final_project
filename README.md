# ESP32 Power Monitor

An ESP32-based AC voltage and current monitoring system using LEM 
transducers, built for a power electronics test bench.

## Overview

This project reads AC voltage and current from a laboratory power bench 
using LEM current transducers (LA 25-P) configured as both voltage and 
current sensors. The ESP32 samples the sensor outputs via its ADC, 
applies calibration constants, and outputs measured values over serial.

## Hardware

- ESP32 dev board
- 2x LEM LA 25-P current transducers (one used for voltage sensing with 
  a series primary resistor, one for direct current sensing)
- Mean Well +/-15 V power supplies
- Custom PCB with burden resistors and signal conditioning
- Variac (AC voltage source)
- Rheostat (variable load)
- Calibrated multimeter (reference for calibration)

## Repository Structure

- `calibration/` : Arduino sketches used to collect calibration data 
  from the voltage and current sensors.
- (more folders to be added as the project grows)

## Calibration Procedure

1. Wire the sensor board according to the hardware setup.
2. Flash `calibration/voltage-calibration.ino` (or the current one).
3. Sweep the variac (for voltage) or rheostat (for current) across a 
   range of values.
4. At each step, record the multimeter reading and the ESP32 output.
5. Fit a line to the data to obtain slope and intercept.
6. Use these constants in the final operational firmware.

## Status

Work in progress. Currently focused on calibration.
