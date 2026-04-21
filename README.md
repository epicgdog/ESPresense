# ESPresense

![GitHub release (latest by date)](https://img.shields.io/github/v/release/ESPresense/ESPresense)
![GitHub all releases](https://img.shields.io/github/downloads/ESPresense/ESPresense/total)
[![.github/workflows/main.yml](https://github.com/ESPresense/ESPresense/actions/workflows/build.yml/badge.svg)](https://github.com/ESPresense/ESPresense/actions/workflows/build.yml)


An ESP32 based presence detection node for use with the [Home Assistant](https://www.home-assistant.io/) [`mqtt_room` component](https://www.home-assistant.io/components/sensor.mqtt_room/) or [ESPresense-companion](https://github.com/ESPresense/ESPresense-companion) for indoor positioning

**Documentation:** https://espresense.com/

**Building:** [building](./BUILDING.md).

**Release Notes:** [changelog](./CHANGELOG.md).

---

## Waveshare ESP32-S3-ETH (W5500 SPI Ethernet)

This fork adds support for the [Waveshare ESP32-S3-ETH](https://www.waveshare.com/esp32-s3-eth.htm) board, which uses a W5500 SPI Ethernet controller instead of the RMII PHY found on classic ESP32 Ethernet boards.

### Setup

**1. Create and activate the Python venv:**
```bash
python3 -m venv venv
source venv/bin/activate
pip install -r requirements.txt
```

**2. Build and flash:**
```bash
pio run -e esp32s3-eth -t upload --upload-port /dev/ttyACM0
```

**3. On first boot**, the device will start a WiFi access point (`ESPresense-XXXXXX`). Connect to it and open `http://192.168.4.1` to configure:
- WiFi credentials (optional fallback)
- MQTT broker settings
- **Ethernet Type → "Waveshare ESP32-S3-ETH (W5500)"**

After saving, the device reboots and connects via Ethernet. Find it at the IP shown in your router's DHCP table (hostname: `espresense-<mac>`), or monitor serial output for the IP address:
```bash
python3 find_ip.py
# then press the reset button on the board
```

### W5500 Pin Mapping

| Signal | GPIO |
|--------|------|
| MOSI   | 11   |
| MISO   | 12   |
| SCLK   | 13   |
| CS     | 14   |
| INT    | 10   |
| RST    | 9    |

### Platform Notes

**macOS**

No drivers or extra tools needed. The board appears natively as a serial port:
```bash
ls /dev/cu.*
# look for /dev/cu.usbmodem101 or similar
```
Install PlatformIO via pip or Homebrew (`brew install platformio`), then flash:
```bash
pio run -e esp32s3-eth -t upload --upload-port /dev/cu.usbmodem101
```
Update `PORT` in `find_ip.py` to match your `/dev/cu.*` path before running it.

**Windows (WSL2)**

Attach the board's USB to WSL via [usbipd-win](https://github.com/dorssel/usbipd-win):
```powershell
# In Windows PowerShell (admin)
usbipd attach --wsl --busid <ID>
```
Then grant serial port access in WSL (one-time):
```bash
sudo usermod -aG dialout $USER
```
The port will appear as `/dev/ttyACM0` or `/dev/ttyACM1` — use whichever shows up after attaching.
