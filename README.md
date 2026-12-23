# Mechanical Wrist - Web-Controlled Stepper

An ESP32 drives a single bipolar stepper motor through a SparkFun Easy Driver (STEP / DIR / ENABLE, 1/8 microstep default). The motor turns the wrist mechanism through a two-stage planetary gearbox. Move and adjust it from any browser on your network.

- `CAD/`: source CAD files
- `Software/`: ESP32 firmware (PlatformIO project)

## Files

In `Software/`:

```
platformio.ini          PlatformIO project (ESP32)
src/config.h            Wi-Fi settings, pins, speeds  <-- edit this
src/main.cpp            setup()/loop()
src/StepperBase.*       non-blocking run/stop/direction/speed logic
src/EasyDriverStepper.* STEP/DIR/ENABLE driver
src/WebApp.*            Wi-Fi, HTTP server, JSON API
src/WebUI.h             the browser page (HTML/JS in flash)
```

## Wiring (pin map)

| Function | ESP32 GPIO | Connects to |
|----------|-----------|-------------|
| Easy Driver STEP | 14 | STEP |
| Easy Driver DIR | 27 | DIR |
| Easy Driver ENABLE | 33 | ENABLE (active low) |
| Ground | GND | **common ground to everything** |

Change any pin in `Software/src/config.h`.

### Power - read before powering up

- **ESP32**: powered over USB.
- **Easy Driver**: motor supply on `M+` / `GND` (6-12 V is typical; match your motor's ratings). Add a 100 uF capacitor across M+ and GND. Set the current pot for your motor before running it for long periods.
- **Common ground**: the ESP32 GND, the Easy Driver GND and the negative of the motor supply must be tied together. A missing ground is the #1 cause of an erratic motor.
- Never connect or disconnect the motor while the Easy Driver is powered.
- **Logic level**: the ESP32 outputs 3.3 V. Easy Driver boards generally respond to this, but some revisions have a 3.3 V/5 V logic solder jumper; check yours if steps are missed.

### Bipolar motor coils

A bipolar motor has two windings (4 wires). Find each pair with a multimeter (continuity between two wires = one winding). Connect one pair to the Easy Driver's two `A` pins and the other to the two `B` pins. If the motor just vibrates, swap the wires of one pair. Swapping a pair also reverses its direction.

## Build and flash

### PlatformIO (recommended)
1. Install VS Code + PlatformIO.
2. Open the `Software` folder, copy `src/secrets.example.h` to `src/secrets.h` and put your Wi-Fi name/password in it (`secrets.h` is git-ignored).
3. Click **Upload**, then open the **Serial Monitor** at 115200 baud.

### Arduino IDE
1. Install the ESP32 board package. No extra libraries are needed.
2. Create a sketch folder named `Mechanical_Wrist`; copy everything from `Software/src/` into it.
3. Rename `main.cpp` to `Mechanical_Wrist.ino`.
4. Select your ESP32 board and upload.

## Usage

1. Power the ESP32. The serial monitor prints the address, e.g. `Open http://192.168.1.50/`.
2. On a phone or computer on the same Wi-Fi, open that address (or `http://esp32-robot.local`).
3. **If the router can't be reached** within 15 s, the ESP32 starts its own Wi-Fi network (`ESP32-Robot`, password `robot12345`, both changeable in `config.h`) and the page is at `http://192.168.4.1/`.

On the page:

- **Counterclockwise / Clockwise**: the motor turns only while you press and hold one of these buttons. Let go and it stops. The driver stays enabled, so the motor holds its position.
- **Free-wheeling**: the button under them shows the current state. Tap it to switch between *HOLDING POSITION* (driver enabled, the shaft resists turning) and *FREE-WHEELING* (driver disabled, the shaft turns freely). This button is the only control that disables the driver. Pressing a direction button enables it again.
- **Speed**: drag the slider (steps/s). It is 1000 after a reset (`EASY_DEFAULT_SPS` in `config.h`).

Holding keeps full current in the coils, so the A3967 chip and motor get warm. Set the current pot no higher than you need, and tap to free-wheel when you are done.

If the page closes or Wi-Fi drops while a button is held, the ESP32 stops the motor within about 0.7 s (`RUN_TIMEOUT_MS` in `config.h`) and holds position.

After a reset the motor is always **stopped and free-wheeling**.

## HTTP API

All are `GET` and return the current status as JSON.

| URL | Effect |
|-----|--------|
| `/api/status` | read status |
| `/api/stepper?run=1` | enable the driver and run; repeat it at least every 0.5 s or the motor stops (`run=0` stops at once and holds position) |
| `/api/stepper?dir=ccw` | direction `cw` / `ccw` |
| `/api/stepper?hold=1` | enable the driver and hold position (`hold=0` stops the motor and free-wheels) |
| `/api/stepper?speed=300` | steps per second (clamped to `EASY_MAX_SPS`) |

Parameters can be combined, e.g. `/api/stepper?dir=cw&speed=400&run=1`.

## Tuning and troubleshooting

| Symptom | Try |
|---------|-----|
| Motor vibrates only | swap one coil pair; check coil pairing with a multimeter |
| Motor skips steps | lower speed, raise current pot slightly, check 3.3 V logic jumper |
| Page won't load | confirm same network; use the IP from the serial monitor; try AP mode |
| Motor runs unevenly while using the page | can happen at very high speeds; lower the speed |

Steps per revolution: a 200-step motor at 1/8 microstepping takes 1600 steps per *motor* revolution. Multiply by the overall gearbox ratio to get steps per revolution at the wrist.
