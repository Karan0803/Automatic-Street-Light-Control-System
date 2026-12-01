# Automatic Street Light Control System

An Arduino-based smart street light that switches on automatically at night and off during
the day. At night it stays **dimmed** to save energy and goes to **full brightness** when a
person or vehicle passes by.

## Features

- **Automatic day/night switching** using an LDR (light sensor)
- **Hysteresis:** separate ON and OFF light thresholds, so the lamp doesn't flicker at dusk and dawn
- **Motion-based brightness:** a PIR sensor raises the lamp from 20% to 100% when motion is detected
- **Hold timer:** stays bright for 15 seconds after the last motion
- **Smooth fading** with PWM instead of sudden on/off switching
- **Serial monitor log** of light level, mode, motion and lamp brightness

## Energy Saving

A normal street light runs at 100% all night. This system runs at about 20% when the road is
empty and goes to full brightness only when needed. On quiet roads that can cut lamp
energy use by more than half.

## Block Diagram

```
  LDR (light)  ──┐
                 ├──►  Arduino Uno  ──PWM──►  MOSFET  ──►  12 V LED lamp
  PIR (motion) ──┘
```

## Components

| Component | Qty | Purpose |
|---|---|---|
| Arduino Uno | 1 | Controller |
| LDR (photoresistor) | 1 | Day/night detection |
| 10 kΩ resistor | 1 | LDR voltage divider |
| HC-SR501 PIR sensor | 1 | Motion detection |
| IRLZ44N logic-level MOSFET | 1 | Switches / dims the lamp |
| 12 V LED lamp or LED strip | 1 | Street light |
| 220 Ω gate resistor, 100 kΩ pull-down | 1 each | MOSFET gate |
| 12 V DC adapter | 1 | Lamp supply |

## Circuit Connections

| Part | Connection |
|---|---|
| LDR | One leg to 5 V, other leg to **A0** |
| 10 kΩ resistor | From **A0** to GND |
| PIR sensor | VCC → 5 V, GND → GND, OUT → **D2** |
| MOSFET gate | **D9** through 220 Ω, with 100 kΩ to GND |
| MOSFET drain | Lamp negative (−) |
| MOSFET source | GND (common with Arduino GND) |
| Lamp positive (+) | 12 V supply + |

> For a 230 V AC lamp, replace the MOSFET with a relay module or an SSR. Dimming then won't be available, only ON/OFF.

## How It Works

| Condition | Lamp |
|---|---|
| Daytime (LDR reading > 400) | OFF |
| Night (LDR reading < 300), no motion | Dim (≈ 20%) |
| Night, motion detected | Full (100%) for 15 s after last motion |

The numbers between 300 and 400 form a "dead band", so the lamp doesn't keep switching
when the light level hovers around the threshold.

## Setup

1. Open `firmware/street_light/street_light.ino` in the Arduino IDE.
2. Select **Arduino Uno** and the correct COM port, then upload.
3. Open the Serial Monitor at **9600 baud**.
4. Cover the LDR with your hand to simulate night and wave in front of the PIR to test motion.
5. If needed, adjust `DARK_THRESHOLD` / `LIGHT_THRESHOLD` to suit your LDR and location.

No extra libraries are needed.

## Project Structure

```
Automatic-Street-Light-Control-System/
├── firmware/
│   └── street_light/
│       └── street_light.ino
└── README.md
```

## Future Improvements

- RTC module to turn lights fully off late at night on low-traffic roads
- Lamp-fault detection with a current sensor
- IoT dashboard (ESP8266/ESP32) to monitor many street lights from one place
- Solar panel + battery for off-grid poles

## Author

**Karan K**, B.E. Electronics and Communication Engineering, Hindusthan College of Engineering and Technology, Coimbatore
