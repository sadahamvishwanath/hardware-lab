# ESP32 Bluetooth Media Remote

A custom, pocket-sized Bluetooth remote to control laptop media (VLC, YouTube) using an ESP32. 


## 📖 Overview
I built this remote to control my laptop's media playback from across the room without using a phone app or a bulky keyboard. It uses an ESP32 programmed as a Bluetooth HID (Human Interface Device) keyboard.

## ⚙️ Hardware Design
- **Microcontroller:** ESP32
- **Input:** 4x Tactile Push Buttons (Forward, Backward, Play/Pause, Mute)
- **Power:** 3.7V Li-Po Battery + TP4056 Charging Module
- **PCB:** Custom designed board to mount the modules and buttons cleanly.

**Pinout Configuration:**
| Button | ESP32 Pin | Function |
| :--- | :--- | :--- |
| Mute | GPIO 5 | `KEY_MEDIA_MUTE` |
| Back | GPIO 4 | `Alt + Left Arrow` |
| Play/Pause | GPIO 3 | `KEY_MEDIA_PLAY_PAUSE` |
| Forward | GPIO 2 | `Alt + Right Arrow` |

*Note: The Forward/Back buttons use `Alt + Arrow Keys` because this is the default shortcut for seeking in VLC Media Player.*

## 💻 Firmware Details
- **Language:** C++ (Arduino IDE)
- **Library:** [BleKeyboard](https://github.com/T-vK/ESP32-BLE-Keyboard)
- **Features:** 
  - Built-in software debounce (50ms) to prevent double presses.
  - Checks `isConnected()` before sending commands to save power.

### How to Flash
1. Open `firmware/Bluetooth_remote.ino` in the Arduino IDE.
2. Install the ESP32 board manager via the Arduino Boards Manager.
3. Install the `BleKeyboard` library via the Library Manager.
4. Select "ESP32 Dev Module", connect via USB, and upload.

🖼️ Build Journey

Here is the transition from the initial breadboard prototype to the final custom PCB design:

| Breadboard Prototype | Final Custom PCB |
| :---: | :---: |
| ![Breadboard Prototype](images/breadbord_ver.jpeg) | ![Final Custom PCB](images/PCB_ver.jpeg) |

## 🚀 Usage
1. Turn on the remote.
2. On your laptop, go to Bluetooth settings and pair with **"VLC Remote 2"**.
3. Open VLC or YouTube and press the buttons to control playback!
