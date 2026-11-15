# projector_screen_driver
Driver for the projector screen

# Docs
- https://www.st.com/resource/en/user_manual/um1956-stm32-nucleo32-boards-mb1180-stmicroelectronics.pdf
- https://lastminuteengineers.com/drv8825-stepper-motor-driver-arduino-tutorial/
-

# To build:

1. Activate the virtual environment: 
```bash
source ~/zephyrproject/.venv/bin/activate
```

2. Build:
```bash
west build -p always -b rpi_pico2/rp2350a/m33 .
```

3. Flash:

```bash
west flash --runner uf2
```

4. Monitor: 
```bash
minicom -D /dev/ttyACM0
```