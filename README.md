<div align="center">

# 📡 NFC Arduino

**Read and write NFC tags with an Arduino and a PN532 module — over SPI or I²C, with optional 16×2 LCD feedback.**

![Platform](https://img.shields.io/badge/platform-Arduino-00979D?logo=arduino&logoColor=white)
![Module](https://img.shields.io/badge/module-PN532-blue)
![Protocol](https://img.shields.io/badge/interface-SPI%20%7C%20I²C-orange)
![Format](https://img.shields.io/badge/data-NDEF-success)

[العربية](README.ar.md) · English

</div>

---

## Overview

A collection of ready-to-upload Arduino sketches for working with **NFC / RFID tags (NDEF)** using the **PN532** NFC controller. The sketches cover the full cycle — detecting a tag, reading its UID and NDEF records, writing text data to it, and showing results on an LCD — and are available in both **SPI** and **I²C** variants so you can use whichever bus your module is wired for.

A typical use case is a lightweight **ID / attendance card**: write a person's details (name, specialty, level, code, section) to a tag, then read it back and display it on the LCD.

## Features

- Detect NFC tags and read their **UID** and **tag type**
- Parse and print **NDEF messages** (TNF, record type, payload in HEX and as text)
- **Write NDEF text records** to writable tags
- Structured card data (comma-separated fields) with Unicode / Arabic text support
- **16×2 LCD** status messages with scrolling text
- Both **SPI** and **I²C** examples for every main task

## Sketches

| Folder | Bus | Purpose |
|---|---|---|
| [`sketch_may22a`](sketch_may22a/sketch_may22a.ino) | I²C | Minimal tag reader — prints tag info to the Serial Monitor. **Best starting point.** |
| [`write_1`](write_1/write_1.ino) | SPI | Tag reader — prints tag info to the Serial Monitor (`tag.print()`). |
| [`ReadTagExtended`](ReadTagExtended/ReadTagExtended.ino) | SPI | Detailed reader: tag type, UID, and per-record TNF, type, HEX payload and text payload. |
| [`read_1`](read_1/read_1.ino) | SPI | **Writes** a fixed NDEF text record to the tag. |
| [`write_2`](write_2/write_2.ino) | I²C | **Writes** structured card data (name, specialty, level, code, section) as an NDEF text record. |
| [`read_2`](read_2/read_2.ino) | I²C + LCD | Reads the card data and shows status messages on a 16×2 LCD. |

> ⚠️ **Naming note:** the folders `read_1` and `write_1` are named the opposite way round — `read_1` *writes* a tag and `write_1` *reads* one. The table above describes what each sketch actually does. Renaming them is recommended (see [Roadmap](#roadmap)).

Also included: [`nfc.xlsx`](nfc.xlsx) — a spreadsheet reserved for tag / card records (currently empty).

## Hardware

| Component | Notes |
|---|---|
| Arduino board | Arduino Uno / Nano (pin mapping below assumes an Uno-style board) |
| PN532 NFC module | e.g. the Elechouse / DFRobot-style PN532 breakout |
| NFC tags | NTAG213/215/216 or MIFARE Classic / Ultralight |
| 16×2 LCD (HD44780) | *Only for `read_2`* |
| Jumper wires, breadboard | |

### Wiring

**SPI** (`read_1`, `write_1`, `ReadTagExtended`)

| PN532 | Arduino |
|---|---|
| SCK | D13 |
| MISO | D12 |
| MOSI | D11 |
| SS / SSEL | D10 |
| VCC | 5V |
| GND | GND |

**I²C** (`sketch_may22a`, `write_2`, `read_2`)

| PN532 | Arduino Uno / Nano |
|---|---|
| SDA | A4 |
| SCL | A5 |
| VCC | 5V |
| GND | GND |

**16×2 LCD** (`read_2`, 4-bit mode)

| LCD | Arduino |
|---|---|
| RS | D7 |
| EN | D6 |
| D4 | D5 |
| D5 | D4 |
| D6 | D3 |
| D7 | D2 |

Remember the usual LCD power, ground, contrast (V0 potentiometer) and backlight connections.

> 🔧 **Select the interface on the module.** Most PN532 boards have two DIP switches / jumpers (`SEL0`, `SEL1`) that choose SPI, I²C or HSU. Set them to match the sketch you upload — check the markings on your board.

## Software requirements

- [Arduino IDE](https://www.arduino.cc/en/software) 1.8+ or 2.x
- These libraries (install manually from their repositories or via *Sketch → Include Library → Add .ZIP Library*):
  - [`PN532`](https://github.com/Seeed-Studio/PN532) — provides `PN532`, `PN532_SPI` and `PN532_I2C`
  - [`NDEF`](https://github.com/don/NDEF) — provides `NfcAdapter`, `NdefMessage`, `NdefRecord`
- Built-in libraries: `SPI`, `Wire`, `LiquidCrystal`

## Getting started

```bash
git clone https://github.com/ahmed4k4/nfc_arduino.git
```

1. Wire the PN532 (and LCD, if used) as described above.
2. Open a sketch from its folder in the Arduino IDE.
3. Select your board and port under **Tools**.
4. Upload, then open the **Serial Monitor** at **115200 baud**.
5. Hold an NFC tag close to the antenna.

### Typical workflow

1. **Write** — upload `write_2` (or `read_1`) and tap a blank tag. Wait for *"Data written successfully."*
2. **Read back** — upload `ReadTagExtended` (or `sketch_may22a`) and tap the same tag to inspect the UID and records.
3. **Display** — upload `read_2` to show read status on the LCD.

### Example output (`ReadTagExtended`)

```
NDEF Reader

Scan a NFC tag

NFC Forum Type 2
UID: 04 A2 3B 1A 5C 61 80

This NFC Tag contains an NDEF Message with 1 NDEF Record.

NDEF Record 1
  TNF: 1
  Type: T
  Payload (HEX): ...
  Payload (as String): ...
```

*(Values shown are illustrative.)*

## Card data format

`write_2` stores a single NDEF **text record** with comma-separated, labelled fields:

```
Name: <name>, spezalice: <specialty>, level: <level>, Code: <code>, section: <section>
```

Edit the `name`, `spezalice`, `level`, `code` and `section` variables in `write_2.ino` before uploading. Arabic text is stored as UTF-8 and appears correctly on phones and NFC apps; the Serial Monitor and the basic HD44780 LCD may not render it.

## Project structure

```
nfc_arduino/
├── ReadTagExtended/   # detailed NDEF reader (SPI)
├── read_1/            # NDEF text writer (SPI)
├── read_2/            # reader + 16x2 LCD (I2C)
├── sketch_may22a/     # basic reader (I2C)
├── write_1/           # basic reader (SPI)
├── write_2/           # card data writer (I2C)
└── nfc.xlsx           # tag records (empty)
```

## Known limitations

- `read_2` splits the payload by commas but does not yet use the parsed fields (it only shows *"Read successful!"*), and it assumes every field is present.
- The NDEF text payload begins with a status byte and language code (e.g. `en`), which appears at the start of the raw payload string.
- LCD scrolling in `read_2` is blocking (uses busy-wait loops), so tag polling pauses while text scrolls.
- Folder names `read_1` / `write_1` are swapped (see above).
- Only NDEF text records are used; no password protection or locking of tags.

## Roadmap

- [ ] Rename `read_1` ↔ `write_1` to match behaviour
- [ ] Display the parsed name / code on the LCD in `read_2`
- [ ] Non-blocking LCD scrolling
- [ ] Skip the language-code prefix when decoding text records
- [ ] Log scanned UIDs (attendance sheet via `nfc.xlsx` / SD card)
- [ ] Add wiring diagrams

## Contributing

Issues and pull requests are welcome. For larger changes, please open an issue first to discuss what you'd like to change.

## Author

**Ahmed** — [@ahmed4k4](https://github.com/ahmed4k4)

## Acknowledgements

- [don/NDEF](https://github.com/don/NDEF) — NDEF library for Arduino
- [Seeed-Studio/PN532](https://github.com/Seeed-Studio/PN532) — PN532 driver

## License

No license has been specified yet. Add a `LICENSE` file (e.g. MIT) to let others use and extend the project.
