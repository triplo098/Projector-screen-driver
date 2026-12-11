# projector_screen_driver
Driver for the projector screen. Background and build story: [blog post](https://triplo098.github.io/posts/projector-screen-driver/).

# Create workspace (optional)

1. Create the workspace and clone the repo into it
```bash
mkdir ~/ws && cd ~/ws
git clone https://github.com/triplo098/projector_screen_driver
```

2. Create a venv and install west
```bash
python3 -m venv .venv
source .venv/bin/activate
pip install west
```

# To build

Run from the workspace folder (`~/ws`) with the venv active.

1. Initialize the workspace (`projector_screen_driver` is the manifest repo)
```bash
west init -l projector_screen_driver
```

2. Fetch Zephyr and the modules (shallow)
```bash
west update --narrow --fetch-opt=--depth=1
```

3. Install Python dependencies
```bash
west packages pip --install
```

4. Build
```bash
cd projector_screen_driver

# Raspberry Pi Pico 2
west build -p always -b rpi_pico2/rp2350a/m33

# or STM32 Nucleo L432KC
west build -p always -b nucleo_l432kc
```

# Flash

Pico 2: hold BOOTSEL while plugging it in, then:
```bash
west flash --runner uf2
```

Nucleo L432KC:
```bash
west flash
```

# Monitor

```bash
minicom -D /dev/ttyACM0
```

---

## Hardware

- MCU board 
- IR receiver (e.g. DFRobot Gravity IR 38 KHz [receiver](https://www.dfrobot.com/product-351.html))
- [DRV8825](https://lastminuteengineers.com/drv8825-stepper-motor-driver-arduino-tutorial/) stepper driver + NEMA 17 stepper
- Step-down regulator for the MCU
- Custom 3D printed mount

## Pin mapping (Raspberry Pi Pico 2, `rpi_pico2/rp2350a/m33`)

Defined in `boards/rpi_pico2_rp2350a_m33.overlay`.
| Function | GPIO | Pico pin | Connects to |
|---|---|---|---|
| IR receiver data | GP12 | 16 | VS1838B `OUT` |
| Stepper STEP | GP7 | 10 | DRV8825 `STEP` |
| Stepper DIR | GP6 | 9 | DRV8825 `DIR` |
| Stepper SLEEP | GP2 | 4 | DRV8825 `SLEEP` |
| Stepper RESET | GP3 | 5 | DRV8825 `RESET` |

# Docs
- https://www.st.com/resource/en/user_manual/um1956-stm32-nucleo32-boards-mb1180-stmicroelectronics.pdf
- https://lastminuteengineers.com/drv8825-stepper-motor-driver-arduino-tutorial/
- https://pip-assets.raspberrypi.com/categories/1088-raspberry-pi-pico-2-w/documents/RP-008305-DS-1-pico-2-w-pinout.pdf


<video src="https://github.com/triplo098/triplo098.github.io/tree/main/content/posts/projector-screen-driver/projector_screen_demo.mp4" width="720" controls></video>   

The demo shows the screen mounted on its frame with the stepper and 3D-printed gear assembly attached. Pressing the remote's buttons rolls the screen down, rolls it up, or stops it. The video is sped up 4x.