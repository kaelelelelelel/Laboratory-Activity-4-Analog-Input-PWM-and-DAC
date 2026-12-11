# ESP32 Lab 4: Analog Input, PWM, and DAC

## 1. Measurement Tables

### Table 1: Analog Input & PWM Duty Cycle (Examples 3 & 4)

| Position | Raw ADC Input (`GPIO 34`) | Predicted PWM Duty (`0–255`) | Observed PWM Duty (`GPIO 19`) | Duty Cycle (%) | Observed LED Behavior |
| :--- | :---: | :---: | :---: | :---: | :--- |
| **1 (0%)** | `0` | `0` | `0` | `0.0%` | Completely off |
| **2 (25%)** | `1136` | `70` | `70` | `27.5%` | Dim glow |
| **3 (50%)** | `2020` | `125` | `125` | `49.0%` | Medium brightness |
| **4 (75%)** | `3015` | `187` | `187` | `73.3%` | Bright |
| **5 (100%)** | `4095` | `255` | `255` | `100.0%` | Full brightness |

### Table 2: True Hardware DAC Output (Example 5 — `GPIO 25`)
*Theoretical voltage is calculated as `(DAC Code / 255) * 3.30 V`.*

| Setting | DAC Code (`0–255`) | Theoretical DAC Voltage (`V`) | Measured Multimeter Voltage (`V`) | Difference (`V`) |
| :--- | :---: | :---: | :---: | :---: |
| **1 (0%)** | `0` | `0.00 V` | `0.08 V` | `+0.08 V` |
| **2 (25%)** | `64` | `0.83 V` | `0.86 V` | `+0.03 V` |
| **3 (50%)** | `128` | `1.66 V` | `1.64 V` | `-0.02 V` |
| **4 (75%)** | `192` | `2.48 V` | `2.42 V` | `-0.06 V` |
| **5 (100%)** | `255` | `3.30 V` | `3.16 V` | `-0.14 V` |

---

## 2. Comparison & Analysis

**Comparison of Predicted vs. Observed Results**
Across all five potentiometer positions, the observed PWM duty values (`0`, `70`, `125`, `187`, `255`) matched the integer-truncated values predicted by `map(rawValue, 0, 4095, 0, 255)`, producing a smooth, proportional increase in LED brightness. For the Example 5 DAC output on `GPIO 25`, the measured multimeter voltages (`0.08 V`, `0.86 V`, `1.64 V`, `2.42 V`, `3.16 V`) closely followed the linear progression of the theoretical values (`0.00 V` to `3.30 V`). Minor deviations at the endpoints—`0.08 V` instead of `0.00 V` at code `0` and `3.16 V` instead of `3.30 V` at code `255`—are expected due to internal resistor-ladder headroom limits in the ESP32's 8-bit DAC buffer and slight USB `3.3 V` regulator tolerance under load.

**Why PWM Is Not the Same Signal as DAC Output**
A Pulse-Width Modulation (PWM) signal on `GPIO 19` is purely a digital square wave that switches rapidly between `0 V` (LOW) and `3.3 V` (HIGH). Changing the duty cycle alters the fraction of time the pin spends HIGH per period—which changes the *average* power delivered to a load like an LED—but the instantaneous voltage is never an intermediate analog level without an external low-pass filter. By contrast, the hardware Digital-to-Analog Converter (DAC) on `GPIO 25` uses an internal resistor network to output a true, continuous DC analog voltage (e.g., an actual steady `1.64 V` at code `128`) without switching.

**Why an ADC Endpoint May Saturate**
An ESP32 ADC input can saturate at its floor (`0`) or ceiling (`4095`) before the potentiometer reaches its physical mechanical stop for two main reasons. First, the ESP32's 12-bit SAR ADC exhibits non-linear dead zones near the bottom (`0 V` to `~0.1 V`) and top (`~3.1 V` to `3.3 V`) of its input range, clamping voltages near the rails to `0` or `4095`. Second, small voltage drops across breadboard jumpers, contact resistance, or a `3.3 V` supply rail slightly below the ADC's internal reference voltage can cause the wiper voltage to reach the ADC's maximum threshold early.

---
