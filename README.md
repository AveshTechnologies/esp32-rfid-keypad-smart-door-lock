# ESP32 Wi-Fi Smart Door Lock (RC522 RFID + 4x4 Matrix Keypad + 12V Solenoid)

Starter firmware, SPI/I2C pinout table, and 12V inductive flyback wiring guide for a **two-factor Wi-Fi smart door lock** combining **13.56 MHz MFRC522 RFID tags**, a **4×4 PIN matrix keypad**, **16×2 I2C LCD prompts**, and a **12V heavy-duty solenoid deadbolt**.

- **Full Hardware Kit & Viva Pack:** https://aveshtech.in/projects/wifi-smart-door-lock-rfid-keypad/
- **Kit Options:** Complete DIY Kit (₹4,999) or Fully Assembled & Bench-Tested (+₹899 → ₹5,898)

---

## Verified Bill of Materials (BOM)

| Qty | Component | Specification |
| :---: | :--- | :--- |
| 1 | ESP32 DevKit v1 | Wi-Fi + BLE dual-core controller |
| 1 | MFRC522 RFID Module + 2 Cards + 2 Keyfobs | 13.56 MHz SPI contactless reader |
| 1 | 4×4 Membrane Matrix Keypad | 8-pin row/column PIN entry pad |
| 1 | 16×2 I2C LCD Display | Live status prompts (`SCAN CARD`, `ENTER PIN`, `UNLOCKED`) |
| 1 | 12V Solenoid Deadbolt + Opto Relay + 1N4007 | Electric strike lock + inductive spike protection |
| 1 | 12V 2A Adapter + LM2596 5V Buck + Active Buzzer | Dual-rail power + audible tamper/access tones |

## Pinout Map

| Module | Signal | ESP32 Pin | Notes |
| :--- | :--- | :---: | :--- |
| MFRC522 RFID | `SDA (SS)` / `RST` | `GPIO 5` / `GPIO 27` | Power RC522 from **3.3V ONLY** |
| MFRC522 RFID | `SCK` / `MOSI` / `MISO` | `18` / `23` / `19` | Hardware VSPI |
| 16×2 I2C LCD | `SDA` / `SCL` | `GPIO 21` / `GPIO 22` | Address `0x27` (or `0x3F`) |
| 12V Lock Relay | `IN` | `GPIO 26` | Active-LOW relay + `1N4007` across solenoid |
| Active Buzzer | `+` | `GPIO 25` | Short beep = valid, 3 beeps = denied |
| 4×4 Keypad | Rows `R1–R4` / Cols `C1–C4` | `13,12,14,32` / `33,4,16,17` | Avoid holding `GPIO 12` HIGH on boot |

> **Hardware Tip:** Always install a **1N4007 diode reverse-biased across the 12V solenoid terminals** to absorb back-EMF spikes that otherwise corrupt the I2C LCD text or reset the ESP32.

---

## About Avesh Technologies

Engineered and bench-tested at **Avesh Technologies** (Mohali / Chandigarh, India) — maker workshop & R&D electronics lab crafting optical 3D shadow projection lamps, custom 3D printed functional enclosures & decor, and 173+ ESP32, Arduino, ESP8266 & Raspberry Pi IoT project kits.

- **Official Store:** https://aveshtech.in
- **173+ IoT & AIoT Projects Hub:** https://aveshtech.in/projects/
- **Custom 3D Printing Quote Engine:** https://aveshtech.in/custom-3d-printing
- **YouTube Bench Tests & Lamp Demos:** https://www.youtube.com/@AveshTechnologies
- **LinkedIn:** https://www.linkedin.com/company/aveshtech-in/
- **Instagram:** https://www.instagram.com/aveshtech.in_/
- **Engineering Support:** support@aveshtech.in | WhatsApp: https://wa.me/917988456595
