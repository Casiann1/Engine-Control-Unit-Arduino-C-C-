# Simulator ECU pe Arduino Mega 2560 (Boost, DTC & Limp Mode)

## Schema de pini / Conexiuni hardware
| Componenta | Pin Mega 2560 | Rol / Note |
| :--- | :--- | :--- |
| Joystick `VCC` | `5V` | Alimentare 5V |
| Joystick `GND` | `GND` | Masa comuna |
| Joystick `VRy` | `A0` | Pedala acceleratie (0-100%) |
| Joystick `SW` | `2` | Buton injectare fault (`INPUT_PULLUP` spre `GND`) |
| LED Verde | `8` (prin rezistor) | Stare sistem / OK (`GND` la catod) |
| LED Rosu | `9` (prin rezistor) | DTC activ (`P0234`) / `LIMP` mode (`GND` la catod) |

