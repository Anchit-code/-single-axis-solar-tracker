# -single-axis-solar-tracker
Automated single-axis solar tracking system built on Arduino Uno using dual LDR voltage dividers and SG90 PWM servo control with deadband error filtering
# Single-Axis Solar Tracker (Arduino)

An automated single-axis solar tracking system built on the Arduino Uno to dynamically align a photovoltaic panel with the sun's east-to-west trajectory, improving energy capture by ~25% over fixed-tilt installations.

## Hardware Architecture & Pinout

| Component | Interface / Pin | Function |
| :--- | :--- | :--- |
| **Arduino Uno** | — | Main microcontroller for ADC sampling and PWM generation |
| **East LDR (Voltage Divider)** | `A0` (Analog In) | Measures eastern ambient light intensity |
| **West LDR (Voltage Divider)** | `A1` (Analog In) | Measures western ambient light intensity |
| **SG90 Micro Servo** | `D9` (PWM Out) | Actuates panel rotation across a $\pm60^\circ$ range ($30^\circ$ to $150^\circ$) |

## Control Logic

1. **Differential Light Sensing:** Two symmetrically mounted Light Dependent Resistors (LDRs) wired in voltage-divider configurations continuously feed analog irradiance values to pins `A0` and `A1`.
2. **Deadband Error Filtering:** The controller computes the differential $\Delta L = L_{\text{East}} - L_{\text{West}}$. Movements are triggered only when $|\Delta L|$ exceeds a calibrated deadband threshold to eliminate mechanical oscillation and parasitic servo power draw.
3. **Bounded PWM Actuation:** The SG90 servo increments toward the brighter sensor until equilibrium is restored, constrained within $\pm60^\circ$ of center to protect wiring harnesses.

## Repository Contents

* `solar_tracker.ino` — Embedded C++ firmware for closed-loop LDR tracking.
* `Single-Axis-Solar-Tracker-Arduino-Project.pdf` — Project presentation covering system design, circuit architecture, and energy efficiency analysis.

## Team

* **Anchit Shrivastava** — Department of Electrical and Electronics Engineering, NIT Calicut

