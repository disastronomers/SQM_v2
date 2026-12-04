==============================================================================
  SQM_v2 - DIY Sky Quality Meter
  Disastronomers - https://www.disastronomers.org
==============================================================================

CONTENTS OF THIS ARCHIVE
=========================

  SQM_v2/
    SQM_v2.ino          Main Arduino sketch

  SQM_TSL2591/
    SQM_TSL2591.h        Modified TSL2591 library (header)
    SQM_TSL2591.cpp      Modified TSL2591 library (implementation)

  README.txt             This file


HARDWARE REQUIREMENTS
=====================

  - Arduino UNO (or Nano)
  - Adafruit TSL2591 light sensor (I2C address 0x29)
  - BMP085 or BMP180 temperature/pressure sensor (I2C address 0x77)
  - 10-degree plastic lens
  - 3D-printed enclosure


WIRING (I2C bus)
================

  Arduino UNO        TSL2591        BMP085/180
  -----------        -------        ----------
  5V  ──────────────  VIN  ─────────  VIN
  GND ──────────────  GND  ─────────  GND
  A4 (SDA) ─────────  SDA  ─────────  SDA
  A5 (SCL) ─────────  SCL  ─────────  SCL

  Both sensors share the same I2C bus. No pull-up resistors needed
  (the breakout boards include them).


INSTALLATION
============

  1. Install required libraries via the Arduino Library Manager:
     - Adafruit Unified Sensor
     - Adafruit BMP085 Unified

  2. Copy the SQM_TSL2591/ folder into your Arduino libraries directory:
     - Windows: Documents\Arduino\libraries\SQM_TSL2591\
     - macOS:   ~/Documents/Arduino/libraries/SQM_TSL2591/
     - Linux:   ~/Arduino/libraries/SQM_TSL2591/

  3. Open SQM_v2/SQM_v2.ino in the Arduino IDE

  4. Select Board: "Arduino UNO" and the correct COM port

  5. Upload


SERIAL PROTOCOL (9600 baud, 8N1)
=================================

  Commands (send one character):

    'i'  ->  Device info
             Response: i,00000002,00000003,00000001,00000000

    'r'  ->  Take a sky reading
             Response: r, 21.84m,0000005915Hz,0000000000c,0000000.000s,  23.6C

  Output format:
    r, <mpsas>m, <freq>, <counts>, <period>, <temp>C

  This protocol is compatible with Unihedron SQM-LU devices and works
  with INDI-based astronomy software (KStars/Ekos, etc.).


WHAT WAS MODIFIED FROM THE ORIGINAL CODE
==========================================

  The original library is from: https://github.com/gshau/SQM_TSL2591

  Six bugs were fixed in SQM_TSL2591.cpp:

  1. RECURSION: The original takeReading() called itself recursively
     when adjusting gain/integration, risking stack overflow on AVR.
     -> Replaced with an iterative loop (max 4 attempts).

  2. AVERAGING: The sample accumulation loop was disabled (niter <= 0).
     -> Fixed to properly average up to 3 samples in very faint light.

  3. I2C TIMEOUT: No timeout on Wire operations, causing hangs.
     -> Added 25ms I2C timeout (on supported platforms).

  4. WATCHDOG: Incomplete watchdog resets during long integrations.
     -> Added wdt_reset() in every waiting loop.

  5. VALIDATION: Overly strict full < IR check rejected valid readings.
     -> Relaxed to allow readings where IR slightly exceeds full spectrum.

  6. FAINT LIGHT: Logarithm calculation blocked for very faint signals.
     -> Enabled calculation down to the sensor's noise floor (~22+ mag).


CONFIGURATION
=============

  In SQM_v2.ino (setup function), you can adjust:

    sqm.config.gain = TSL2591_GAIN_LOW;
      Options: TSL2591_GAIN_LOW (1x), TSL2591_GAIN_MED (25x),
               TSL2591_GAIN_HIGH (428x), TSL2591_GAIN_MAX (9876x)

    sqm.config.time = TSL2591_INTEGRATIONTIME_200MS;
      Options: 100MS, 200MS, 300MS, 400MS, 500MS, 600MS

    sqm.setCalibrationOffset(0.0F);
      Adjust if readings diverge from a reference SQM.

  The sensor auto-adjusts gain and integration time based on light level.
  The initial values set here are just the starting point.


MEASUREMENT RANGE
==================

  City center:      13-15 mag/arcsec2
  Suburban:         16-18 mag/arcsec2
  Rural dark site:  19-21 mag/arcsec2
  Very dark sky:    22+   mag/arcsec2


LICENSE
=======

  Based on Adafruit TSL2591 library (BSD License).
  SQM adaptation by gshau. Modifications by Disastronomers.
