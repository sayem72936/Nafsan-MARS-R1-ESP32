# NAFSAN MARS R1 – 3D-printed 6-wheel rocker-bogie Mars rover

![NAFSAN MARS R1](Images/rover_iso.png)

A small Mars rover in the style of NASA's Curiosity and Perseverance. It has **6 driven wheels**, a real
**rocker-bogie suspension with a differential bar**, **4 steering corners** (curves and turning on the
spot) and a **camera mast** that turns and tilts the HC-SR04P "eyes". In auto mode it explores on its own: it scans with the mast, stops for rocks and walls, looks left and right and picks the clearer way.

- **Brain:** an ESP32 NodeMCU-32S (USB-C) with a PCA9685 servo board and 2 small DRV8833 motor drivers.
- **Drive:** 6 cheap TT gear motors and 6 small servos.
- **Phone control:**
  - Android: an App Inventor app over Bluetooth.
  - iPhone, iPad, or anything with a browser: the rover makes its own Wi-Fi hotspot and serves its controller page at **http://192.168.4.1**.

This is the third brain for the same rover, next to the Arduino and BBC micro:bit editions. The suspension, wheels, mast and decorations are unchanged. What's different in the ESP32 edition:

- **The ESP32 deck.** A small printed plate carries the ESP32 (lying pins-up in a cradle, so Dupont wires plug straight onto it) and the PCA9685. It's screwed onto the 4 stand-offs at the back of the body.
- **2 × DRV8833 motor drivers** on the body floor run the 6 motors from the PCA9685's spare outputs.
- **A USB-C hole in the rear wall** replaces the micro:bit window. You can reprogram the rover without lifting the deck, or upload **over Wi-Fi**.
- **A passive buzzer** plays the horn and the beeps.

![The rover crossing rocks (from the animation)](Images/mars_rover_animation_preview.gif)

**▶ Watch the 3D animation:** [Images/mars_rover_animation.mp4](Images/mars_rover_animation.mp4) (43 s). It shows the steering, driving over rocks with the suspension at work, a curve, a spin on the spot, a camera panorama and auto-explore stopping in front of a boulder. The motion comes from the same suspension solver as `check_fit.py` and copies the rover program, so the real rover moves the same way.

| Folder | What's inside |
|---|---|
| `STL/` | **The print files: 6 beds for a 200 × 200 mm printer**, already laid out in print orientation, plus previews. `STL/single_parts/` has each part alone, for reprints. |
| `CAD/` | Parametric source (Python). `rover_generator.py` = the parts, `check_fit.py` = fit, motion and collision tests, `bed_layouts.py` = print beds. `check_fit_report.txt` = the latest test result. |
| `Firmware/` | The ESP32 program: the Arduino sketch **`NafsanMars_ESP32/`**, plus ready-made **`NafsanMars_ESP32_full.bin`** (first flash, no Arduino IDE needed) and **`NafsanMars_ESP32.bin`** (Wi-Fi updates). |
| `PhoneApp/` | **`NafsanMars_Android.aia`** (MIT App Inventor project, Bluetooth) and **`NafsanMars_WiFi_iPhone.html`** (the Wi-Fi page; the rover serves it itself). `build_app.py` regenerates both. |
| `Images/` | Rendered views, bed previews, the 2D design sheet (`mars_2D_design_sheet.png` / `.svg`), the wiring diagram (`mars_wiring_diagram.png` / `.svg`), the step-by-step assembly pictures (`guide/`) and the 3D animation (`mars_rover_animation.mp4`). |
| `NAFSAN MARS R1 (ESP32) - Build Guide.pdf` | **This guide as a printable PDF**, with all the pictures. `CAD/build_guide_pdf.py` rebuilds it after you edit this README. |

---

## 1. How it works

**Rocker-bogie.** Each side has a long **rocker** (pivoting on the body) carrying the front wheel and a
shorter **bogie** (pivoting on the rocker) carrying the middle and rear wheels. There are no springs:
when one wheel climbs a rock the rocker and bogie tilt, and the other wheels stay on the ground.

**Differential bar.** The two rockers are joined through the bar on the deck. When the left rocker
tilts up, the bar makes the right one tilt down by the same angle, and the body stays at the average,
so it tilts only half as much as the wheels move.

**Driving.** All 6 wheels are driven by 4 motor channels (M1–M4, on 2 DRV8833 boards): on each side the front and
middle motors share one output (in parallel) and the rear motor has its own, and the program drives
both outputs of a side together. The 4 corner wheels steer with servos so that all wheels roll around the same centre
(Ackermann geometry, as on the real rover). For a **spin on the spot** the corners turn to 43.5° and the
two sides run in opposite directions.

**Camera mast.** One servo turns the mast (pan), one tilts the head. The HC-SR04 is in the head, so the
rover measures distance wherever it looks.

**Electronics.** The ESP32 deck sits on 4 stand-offs at the back of the body, with the ESP32's USB-C socket at the hole in the rear wall. The 2 DRV8833 boards are on the floor in front of it. The 2 × 18650 holder lies at the front left, the buck converter at the front right.

| Turning on the spot | Climbing a 30 mm rock |
|---|---|
| ![spin steering](Images/rover_spin_steering.png) | ![on a rock](Images/rover_on_rock.png) |

| Side | Inside (deck removed) |
|---|---|
| ![side](Images/rover_side.png) | ![inside](Images/rover_inside.png) |

Main sizes: 262 × 230 mm, 273 mm tall to the top of the mast head. Wheels Ø72 × 30 mm, track 200 mm,
wheelbase 190 mm. The body is **88 mm above the ground**. The suspension is tested for rocker ±12° and
bogie ±18°, which covers **rocks 30 mm high** under any wheel with all 6 wheels touching.

### Studs that fit LEGO® bricks: 2 × 4 on top, 2 × 4 underneath

- **On top: 8 studs** (2 × 4), standard 4.8 mm studs on the standard 8 mm brick grid, on the deck, between the high-gain antenna and the differential bar. Click on a 2 × 4 LEGO® brick or plate, or any bigger plate, and build on it.
- **Underneath: 8 sockets** (2 × 4), under the middle of the body floor. They take the studs of a 2 × 4 brick or plate from below. (Studs pointing down can't print, because the floor lies on the print bed.)
- Eight points hold far better than two, so the mount carries bigger builds: a rider, a sensor holder, a flag, a cargo box, a trailer hitch or your own add-on.
- Too tight or too loose with your bricks? Change `STUD_D` (studs) or `SOCKET_D` (sockets) in `CAD/lego.py` and re-run the generator; the notes at the top of that file say which way to go. `check_fit.py` checks that both spots are flat and solid and that a 2 × 4 brick on them stays clear of everything that moves.

### 2D design sheet

All views to scale with the main dimensions, and every part numbered (`Images/mars_2D_design_sheet.png`, or the `.svg` to zoom or print sharp):

![2D design sheet](Images/mars_2D_design_sheet.png)

## 2. Parts list

**Electronics**

| Qty | Part | Notes |
|---|---|---|
| 1 | **ESP32 NodeMCU-32S, USB-C** (38 pins, ESP-32S / WROOM-32 module) | 25.5 × 51.5 mm, pin rows 22.9 mm (0.9") apart. The cradle has 0.4 mm play; check that yours matches before printing. |
| 1 | **PCA9685** 16-channel 12-bit PWM / servo board (Adafruit-style, 62.5 × 25.4 mm) | The servo outputs. Address 0x40: leave the address pads open. |
| 1 | Passive buzzer (module or bare) | The horn and the beeps, on GPIO 25 |
| 2 | M2.5 × 6 self-tapping screws | PCA9685 onto the deck's 2 inner posts |
| — | Dupont jumper wires **female–female** (about 15) and a USB-C **data** cable | |
| 2 | **DRV8833** dual motor driver modules (small red 2 × 6-pin boards) | 2 motor channels each |
| 6 | TT gear motor, 1:48, **double shaft** (yellow, 3–6 V) | The common "smart car" motor. Single-shaft works too. |
| 4 | MG90S micro servo (metal gears), with the double-arm horn and screws | Steering. SG90 works, but MG90S hold the wheels straighter. |
| 2 | SG90 micro servo, with the single-arm horn and screws | Mast pan + tilt |
| 1 | **HC-SR04P** ultrasonic sensor (3.3 V version, or RCWL-1601) | The eyes, in the mast head. The plain 5 V HC-SR04 is not safe on ESP32 pins. |
| 1 | 2 × 18650 battery holder + 2 × **protected** 18650 cells | 7.4 V. The rover does not measure the battery: use cells with a protection circuit. |
| 1 | 5 V buck converter, **5 A** (XL4015 5 A module or a 5 V 5 A UBEC) | Powers everything: 6 motors + 6 servos + the ESP32. Never wire the 7.4 V battery straight to a board. |
| 1 | KCD1 mini rocker switch (cut-out 19 × 13 mm) | In the deck |
| 1 | 1000 µF / 10 V capacitor | Across the 5 V output, stops resets |
| 4 | Dupont F-F jumper wires, 30 cm | HC-SR04P up the mast to the P-header |
| — | Thin hook-up wire, heat-shrink, foam tape, velcro | |

**Screws and nuts** (all M3 bolts with nyloc or plain nuts as listed)

| Qty | Size | Where |
|---|---|---|
| 12 + 12 | M3 × 30 + nut | 2 per TT motor, through the wheel leg |
| 8 + 8 | M3 × 25 + nut | Steering brackets to the rocker / bogie feet |
| 4 | M3 × 12 | Middle wheel legs to the bogies (self-tapping into the bogie pads) |
| 2 + 2 | M3 × 20 + nut | Rocker pivots on the body (bolt from inside, nut in the hex trap of the rocker) |
| 2 + 2 | M3 × 25 pan or button head + nyloc nut | Bogie pivots: the head goes on the body side (only 4 mm room there), nyloc outside |
| 1 + 1 | M3 × 25 + nyloc nut | Differential bar pivot on the deck |
| 4 + 4 | M3 × 20 + nyloc nut | Differential links, both ends |
| 4 | M3 × 10 | Deck into the body corner posts (self-tapping into the printed posts) |
| 4 | M3 × 8 countersunk | ESP32 deck on the body stand-offs |
| 2 | M3 × 10 | Robot arm to the front wall |
| 6 | M2 × 8 (or the motor kit's long screw) | Wheel onto the motor shaft end |
| — | Servo screws | Included with the servos: flange screws (M2 self-tapping) and horn screws |

Snug every **pivot** nut only until the part still swings freely: the suspension must move by its own weight.

## 3. Printing

Six jobs. All files are in `STL/`, laid out for a **200 × 200 mm bed** (each layout fits inside 190 × 190 mm), every part in its print orientation:

| File | On the bed | Layout | Supports |
|---|---|---|---|
| `NAFSAN_MARS_BED_1_body_esp32deck.stl` | Body (open top up) + **ESP32 deck** | 150 × 178 × 60 mm | none |
| `NAFSAN_MARS_BED_2_deck_2rockers.stl` | Deck + 2 rockers | 166 × 179 × 22 mm | none |
| `NAFSAN_MARS_BED_3_4wheels.stl` | 4 wheels | 151 × 151 × 30 mm | none |
| `NAFSAN_MARS_BED_4_6legs_4brackets.stl` | 6 wheel legs + 4 steering brackets | 186 × 172 × 55 mm | none |
| `NAFSAN_MARS_BED_5_2wheels_bogies_bar_links.stl` | 2 wheels, 2 bogies, differential bar, 2 links | 151 × 188 × 30 mm | none |
| `NAFSAN_MARS_BED_6_mast_head_rtg_antenna_arm.stl` | Mast, head, RTG, antenna, robot arm | 152 × 98 × 73 mm | none |

| Bed 1 | Bed 2 | Bed 3 |
|---|---|---|
| ![bed 1](Images/bed_1_layout.png) | ![bed 2](Images/bed_2_layout.png) | ![bed 3](Images/bed_3_layout.png) |

| Bed 4 | Bed 5 | Bed 6 |
|---|---|---|
| ![bed 4](Images/bed_4_layout.png) | ![bed 5](Images/bed_5_layout.png) | ![bed 6](Images/bed_6_layout.png) |

**Settings:** PLA or PETG, 0.2 mm layers, 3 walls, 20 % infill (use 40 % for the rockers, bogies and
wheel legs if your slicer allows per-object settings). No supports, no brim needed.

**Colours like the real rover:** body, deck and mast in white or light grey, rockers and bogies in
silver, legs and brackets in dark grey, wheels in silver or grey, the antenna in gold, the RTG in
black or dark grey.

- The wheels print inner face down; their grousers (the chevron treads) need no support.
- The motor and pivot holes are sized for 0.2 mm clearance. Turn on elephant-foot compensation so the
  first-layer holes keep their size.

## 4. Measure first (2 minutes with calipers)

TT motors and servos differ slightly between makers. The defaults are typical. If yours differ, change
the number at the top of `CAD/rover_generator.py`, then run the scripts again (section 10).

| Parameter | Default | What it is |
|---|---|---|
| `MOTOR_THICK`, `MOTOR_W` | 18.8, 22.5 | TT motor gearbox thickness (along the shaft) and width |
| `MOTOR_HOLE_D`, `MOTOR_HOLE_DX` | 20.0, 8.75 | Shaft to the 2 long mounting holes, and their half-spacing across (17.5 mm apart) |
| `SHAFT_OUT` | 9.0 | How far the shaft sticks out of the gearbox face |
| `FL_HOLE` | 27.8 | Servo: distance between the 2 flange screw holes |
| `HORN_TOP` | 32.4 | Servo: case bottom to the outer face of the fitted horn |
| `HORN_HOLE` | 11.5 | Horn hub to the horn hole used for the fixing screws |

Quick test: print one wheel leg and one wheel first. Bolt a motor into the leg and push the wheel on.
If both fit, print everything.

## 5. Wiring

![Wiring diagram](Images/mars_wiring_diagram.png)

For a sharp version you can zoom or print, open `Images/mars_wiring_diagram.svg` (regenerated by
`CAD/rover_wiring.py`). The ESP32 is drawn as you see it in the robot: from below, pins up, with each pin's name next to it.

**Power**

```
 BATTERY + ──► deck SWITCH ──► BUCK IN+        BUCK OUT+ (5.0 V) ──► PCA9685 V+ terminal
 BATTERY – ──────────────────► BUCK IN–        BUCK OUT– ──────────► PCA9685 – terminal
                                               + 1000 µF capacitor across OUT+ / OUT–
 PCA9685 left header V+ ──► ESP32 5V        PCA9685 right header V+ / GND ──► both DRV8833 VCC / GND
```

- **Set the buck to 5.0 V with a multimeter BEFORE you connect it.**
- The V+ terminal feeds the servo headers. The header jumpers feed the ESP32 and the motor drivers.

**Signals**

| From | To | Note |
|---|---|---|
| ESP32 **GPIO 21 / GPIO 22** | PCA9685 **SDA / SCL** (right header) | I²C |
| ESP32 **3V3 / GND** | PCA9685 **VCC / GND** | Logic power for the PCA9685 |
| PCA9685 **0 / 1 / 2 / 3** (= S1–S4) | Steering servos **FL / FR / RL / RR** | Servo plugs: brown on GND (board edge), red on V+, orange on PWM |
| PCA9685 **4** (S5) | Mast **pan** servo | |
| PCA9685 **5** (S6) | Mast **tilt** servo | |
| PCA9685 **8 / 9** → DRV8833 #1 **IN1 / IN2** | **M1:** left front + left middle motor, in parallel, on OUT1 / OUT2 | All red motor wires on the odd OUT, black on the even |
| PCA9685 **10 / 11** → DRV8833 #1 **IN3 / IN4** | **M2:** right front + right middle motor, in parallel, on OUT3 / OUT4 | |
| PCA9685 **12 / 13** → DRV8833 #2 **IN1 / IN2** | **M3:** left rear motor, on OUT1 / OUT2 | |
| PCA9685 **14 / 15** → DRV8833 #2 **IN3 / IN4** | **M4:** right rear motor, on OUT3 / OUT4 | |
| HC-SR04P **TRIG / ECHO** | **GPIO 26 / GPIO 27** | |
| HC-SR04P **VCC / GND** | PCA9685 left header **VCC** (3.3 V) / GND | 3.3 V only |
| Buzzer **+ / −** | **GPIO 25** / GND | Horn and beeps |

Label each cable (FL, FR, RL, RR, PAN, TILT, M1–M4) before you close the body. It saves a lot of guessing.

## 6. Assembly

**Tools:** small Phillips screwdriver, 2.5 mm Allen key, 5.5 mm spanner or pliers for the M3 nuts,
soldering iron, side cutters, multimeter.

### Which part goes where

| Part | Where it goes | Fixed with |
|---|---|---|
| Body (printed) | The centre box. Electronics inside, rockers on its sides, a USB-C hole in the rear wall. | — |
| Deck (printed) | The lid. Carries the switch, mast, differential bar and decorations. | 4 × M3 × 10 into the corner posts |
| 6 wheel legs (printed) | One per wheel. The TT motor bolts inside, the wheel goes on its shaft. | 2 × M3 × 30 + nuts per motor |
| 6 wheels (printed) | On the motor D-shafts | Press fit + M2 × 8 into the shaft end |
| 4 steering brackets (printed) | Under the ends of the rockers and bogies. The steering servo hangs in them, shaft down. | 2 × M3 × 25 + nuts to the beam, servo flange screws |
| 2 rockers (printed) | Long beams, pivot on the body sides. Front steering corner at the front end. | M3 × 20 + nut in the hex trap |
| 2 bogies (printed) | Pivot under the rear of the rockers. Middle wheel + rear steering corner. | M3 × 25 + nyloc |
| Differential bar + 2 links (printed) | On top of the deck, links down to the front of each rocker | M3 × 25 pivot, 4 × M3 × 20, all with nyloc |
| Mast + head (printed) | Mast on the pan servo, head on the tilt servo, HC-SR04 in the head | Servo horn screws |
| RTG, antenna, robot arm (printed) | Decorations at the rear, on the deck and on the front wall | Pegs / 2 × M3 × 10 |

### Step 1: Print the parts

![Step 1: printed parts](Images/guide/guide_01_printed_parts.png)

Print the 6 beds (section 3). Clean the holes with a 3 mm drill by hand if a bolt is tight, especially
the pivot holes: they must turn freely.

### Step 2: Wheel modules (make 6)

![Step 2: wheel module](Images/guide/guide_02_wheel_module.png)

Put a TT motor inside each wheel leg with its wires pointing up and the shaft through the big hole.
Fix it with 2 × M3 × 30 and nuts through the long motor holes. Push a wheel onto the D-shaft and fix it
with an M2 × 8 screw into the shaft end. Solder 2 wires (about 30 cm) to each motor and mark the red
(+) one.

### Step 3: Steering corners (make 4)

![Step 3: steering corner](Images/guide/guide_03_steering_corner.png)

Hang an MG90S in each steering bracket, **shaft down**, and fix it with its 2 flange screws. Screw the
double-arm horn onto the top plate of a wheel leg (front and rear legs only). Do **not** push the horn
onto the servo yet: that happens in step 10 in calibrate pose.

### Step 4: Rocker-bogie sides (make a left and a right)

![Step 4: rocker-bogie side](Images/guide/guide_04_rocker_bogie.png)

Bolt a steering bracket under the front end of each rocker and under the rear end of each bogie
(2 × M3 × 25 + nuts each). Screw the middle wheel leg straight under the bogie with 2 × M3 × 12 (no
steering). Join the bogie to the rocker with an M3 × 25 bolt, **head on the rocker's inner (body)
side** and the nyloc nut outside on the bogie: tighten only until the bogie still swings freely. The
two sides are mirror images.

### Step 5: Electronics into the body

![Step 5: electronics](Images/guide/guide_05_electronics.png)

1. Put a strip of foam tape on each of the deck cradle's 2 ledges. Press the **ESP32** in **pins up** (its metal module facing down), with the USB-C socket at the cradle's open end. Screw the **PCA9685** onto its posts with 2 × M2.5 self-tapping screws in the inner posts.
2. Screw the deck onto the 4 stand-offs at the back of the body with 4 × M3 × 8 countersunk screws, with the ESP32's **USB-C socket at the hole in the rear wall**.
3. Stick the 2 **DRV8833** boards (pins up) on the floor in front of the deck, the battery holder (front left) and the buck converter (front right, **set it to 5.0 V first!**) down with foam tape or velcro. Put the buzzer beside them.
4. Wire the power as in section 5. Leave the motor and servo plugs free for now.

### Step 6: Mount both sides on the body

![Step 6: sides on the body](Images/guide/guide_06_sides_on_body.png)

Push an M3 × 20 bolt from inside the body through the pivot hole, put the rocker on it and screw an
M3 nut into the hex trap on the outer face of the rocker. Snug, not tight: the rocker must swing. Lead the motor and
servo cables through the body slots and connect them (motors to the DRV8833 outputs, steering servos to PCA9685 0–3,
see section 5).

### Step 7: Deck and differential bar

![Step 7: deck and differential](Images/guide/guide_07_deck_differential.png)

Snap the rocker switch into the deck and wire it. Bolt the differential bar to the deck with the
M3 × 25 pivot bolt and a nyloc nut. Connect each end of the bar to the front of its rocker with a link
(M3 × 20 + nyloc at both ends). Put the deck on and fix it with 4 × M3 × 10. Now push one side of the
rover down: the other side must rise. If it binds, loosen the pivot nuts a little.

### Step 8: Camera mast

![Step 8: camera mast](Images/guide/guide_08_mast.png)

Fix the pan SG90 under the deck (shaft up through the deck), the tilt SG90 in the top of the mast, and
clip the HC-SR04P into the front of the head. Run the 4 sensor wires and the tilt servo cable down
through the mast (pan on PCA9685 4, tilt on 5, sensor TRIG / ECHO on GPIO 26 / 27, VCC on 3.3 V, GND). Leave the mast and head off their horns until step 10.

### Step 9: Mars look: RTG, antenna and robot arm

![Step 9: decorations](Images/guide/guide_09_decorations.png)

Push the RTG into the cradle at the rear, the high-gain antenna into its deck hole, and screw the
robot arm onto the front wall with 2 × M3 × 10.

### Step 10: Flash, calibrate and fit the horns

![Step 10: finished](Images/guide/guide_10_finished.png)

1. **Flash the program** (section 7) and switch on. It plays rising beeps and the ESP32's blue LED blinks every 2 s.
2. Send `C` (or tap **CALIBRATE** in the app). Every servo goes to its centre.
3. Now push on the horns: each corner wheel **pointing straight ahead**, the mast with the **head
   facing forward**, the head **level**. Turn a horn one spline tooth at a time until it is as close as
   possible, then fix it with the horn screw.
4. **Trim** the last few degrees (section 8), connect the phone (section 9) and drive.

## 7. The ESP32 program

**Option A – flash the ready-made file (no Arduino IDE needed):**

1. Plug the ESP32 into the computer with a USB-C **data** cable. If no serial port appears, install the CP210x or CH340 USB driver (whichever chip your board has).
2. Open the Espressif web flasher **https://espressif.github.io/esptool-js/** in Chrome or Edge. Set the baud rate to 460800, click **Connect** and pick the port.
3. Add **`Firmware/NafsanMars_ESP32_full.bin`** at flash address **0x0**, then click **Program**. If it can't connect, hold the board's **BOOT** button while it starts.
4. Press **EN** (reset). The blue LED on the ESP32 blinks briefly every 2 seconds: the robot is waiting for a phone.

**Option B – Arduino IDE (to change the program):**

1. Install the **esp32 by Espressif Systems** board package (version 3.x) in the Boards Manager.
2. Open `Firmware/NafsanMars_ESP32/NafsanMars_ESP32.ino`. `nafsan_esp32.h` comes with it.
3. Choose these settings, then **Upload**. No extra libraries are needed.
   - Board: **ESP32 Dev Module**
   - Partition Scheme: **Minimal SPIFFS (1.9MB APP with OTA/190KB SPIFFS)**
4. The settings are at the top of the sketch: `STEER_TRIM`, `PAN_TRIM`, `TILT_TRIM` (section 8), `STEER_DIR`, `PAN_DIR`, `TILT_DIR`, `INVERT_LEFT`, `INVERT_RIGHT`.

**Updates over Wi-Fi (no cable):**

1. Join the robot's Wi-Fi (phone apps section) and open **http://192.168.4.1/update**.
2. Pick **`NafsanMars_ESP32.bin`** (the small file, not `_full`).
3. To make your own, use Arduino IDE **Sketch → Export Compiled Binary**.

**Names:** the robot calls itself **NAFSAN-MARS-xxxx** on Bluetooth and on Wi-Fi. xxxx comes from the ESP32's own chip number, so a class full of robots never mixes them up. The Wi-Fi password is **nafsan123**. The serial monitor (115200 baud) prints both names at start-up and accepts the same commands.

**Blue LED on the ESP32:**

- Short blink every 2 s: waiting.
- Steady: a phone is connected.
- Double blink: auto mode.
- Fast blink: a show is running.

**Behaviour**

- **Manual:** hold a direction in the app. The rover drives while you hold and stops when you let go.
  The wheels steer first and the motors start only once the wheels point the right way.
- **Soft start:** the motor speed ramps up and down, which is easier on the gearboxes.
- **Wall stop:** in manual mode it refuses to drive forward into something closer than 15 cm in front of the eyes.
- **Auto explore:** it drives forward while the mast looks around. If something is closer than 30 cm it
  stops, looks left, looks right, and turns towards the clearer side (or backs off if both are blocked).
- **Panorama:** the mast makes a slow look around and comes back to the front.
- **Failsafe:** the apps repeat the held button every 200 ms. If the phone goes silent or disconnects, the rover stops.
- **Telemetry:** the app shows the distance the eyes see.
- **Ranges:** steering ±45°, pan ±80°, tilt –30° … +35°. `check_fit.py` tests all of them for collisions.

**Commands** (one letter per line, the same over Bluetooth, Wi-Fi and USB serial).

| Key | Action | Key | Action |
|---|---|---|---|
| F B S | forward, back, stop | G I H J | curves: fwd-left, fwd-right, back-left, back-right |
| L R | turn left / right on the spot | 0–9, q | speed slow … fast, q = maximum |
| P O | mast: look left / right | U u | mast: look up / down |
| N | mast: look straight ahead | K | panorama (look around) |
| V v | horn on / off | C | calibrate: every servo to its centre |
| A M | auto explore / manual | D | stop everything |
| # | app hello: turns on the failsafe and the telemetry | | |

## 8. Calibration (after assembly)

Send `C` (or tap **CALIBRATE**). Every servo goes to its centre. Look at the rover:

- All 4 corner wheels should point straight ahead.
- The head should face forward and be level.

A spline tooth is about 17°, so some will be a few degrees off. Correct them at the top of the
sketch: `STEER_TRIM` (degrees, order FL, FR, RL, RR), `PAN_TRIM` and `TILT_TRIM`. Upload again (USB or Wi-Fi).

**Directions.** Send `G` (forward + curve left): the **front** wheels must point **left** and the rear
wheels right. If a wheel turns the wrong way, flip its value in `STEER_DIR` from `-1` to `1`. The same
for the mast: `P` must turn the head left (`PAN_DIR`), `U` must look up (`TILT_DIR`).

**Motors.** Send `F`. If one side drives backwards, set `INVERT_LEFT` / `INVERT_RIGHT` to `true`. If one
single wheel turns the wrong way, swap that motor's two wires at its DRV8833 OUT pins: all 3 wheels of a side
must turn the same way.

## 9. Phone apps

![Phone app](Images/phone_app.png)

**Android – App Inventor app over Bluetooth (`PhoneApp/NafsanMars_Android.aia`)**

1. Open **https://ai2.appinventor.mit.edu**, sign in and choose **Projects → Import project (.aia) from my computer**.
2. Then **Build → Android App (.apk)** and install it on the phone. To try it straight away instead, use the **MIT AI2 Companion** app with **Connect → AI Companion**.
3. Pair the phone with **NAFSAN-MARS-xxxx** once, in the phone's Bluetooth settings.
4. Open the app, tap **CONNECT** and pick the robot. Allow "Nearby devices" when asked.

**iPhone / iPad (and any phone, tablet or laptop) – Wi-Fi**

iPhones can't use the ESP32's Bluetooth Classic, so the robot also makes its own Wi-Fi hotspot.

1. Switch the robot on. In the phone's Wi-Fi settings, join **NAFSAN-MARS-xxxx** (password **nafsan123**). Stay connected even if the phone says "No internet".
2. Open **http://192.168.4.1** in Safari or Chrome. The controller page loads from the robot itself, so nothing needs installing.
3. **Share → Add to Home Screen** makes it open like an app.

`PhoneApp/NafsanMars_WiFi_iPhone.html` is a copy of that page.

Both apps have:

- **D-pad:** forward, back, spin left/right and 4 curves. Hold to drive, let go to stop. ■ stops.
- **Speed slider** (1–10) and **MAX SPEED**.
- **Mast camera head:** look left / right / up / down, CENTRE, and PANORAMA.
- **HORN** (hold) and **ALL STOP**.
- **Mode buttons:** MANUAL, AUTO EXPLORE, CALIBRATE.
- **Live readout:** the sonar distance in cm.

## 10. Changing the design

```
cd CAD
pip install manifold3d numpy pillow
python rover_generator.py      # parts + pictures (CAD/build, Images)
python check_fit.py            # must end with "ALL CHECKS PASSED"
python bed_layouts.py          # print beds -> STL/
python design_sheet.py         # 2D design sheet -> Images/
python rover_wiring.py         # wiring diagram -> Images/
python assembly_guide.py       # step-by-step pictures -> Images/guide/
python animate.py              # 3D animation -> Images/mars_rover_animation.mp4 (about 45 minutes, needs ffmpeg)
python build_guide_pdf.py      # this README -> "NAFSAN MARS R1 (ESP32) - Build Guide.pdf" (needs Chrome or Edge)
cd ../PhoneApp
python build_app.py            # phone apps -> NafsanMars_Android.aia + NafsanMars_WiFi_iPhone.html
cd ../../Common
python build_firmware.py "Nafsan MARS R1 (ESP32)"   # sketch -> .bin files (needs arduino-cli + the esp32 core)
```

**What `check_fit.py` tests (57 checks, all passing, see `CAD/check_fit_report.txt`):**

- **Parts:** every printed part is one solid piece.
- **Assembly:** the 57 parts of the assembled rover (printed parts, motors, servos, electronics, nuts) do not overlap.
- **ESP32 deck:** the deck with its Dupont plugs stays under the lid and clear of the body walls, and a USB-C plug reaches the ESP32 through the rear-wall hole.
- **Steering:** each corner turns −45° … +45° without hitting anything, also in the curve and spin poses.
- **Suspension:** every combination of rocker ±12° and bogies ±18°, with the wheels turning, is collision-free.
- **Camera mast:** pan −80° … +80° and tilt −30° … +35° are free.
- **Ground:** all 6 wheels touch flat ground, the body is 88 mm up, and with a 30 mm rock under any wheel all 6 still touch and the suspension stays in its tested range.
- **Differential bar:** it clears the deck over the whole rocker range.

## 11. Troubleshooting

| Problem | Fix |
|---|---|
| Nothing happens at power-on | Check that the buck converter gives 5.0 V and is wired to the PCA9685's V+ terminal the right way round. Then check the jumper from the PCA9685 left header V+ to the ESP32 5V pin. The ESP32's red power LED must be on. |
| The serial monitor says "PCA9685 not found" | Check the 4 I²C jumpers: SDA → 21, SCL → 22, VCC → 3V3, GND → GND. Leave the PCA9685's address pads open (0x40). |
| The computer doesn't see the ESP32 | Use a USB-C **data** cable (not charge-only) and install the CP210x / CH340 driver. To upload, hold **BOOT** while the upload starts. |
| Android can't find the robot | Pair it first in the phone's Bluetooth settings (NAFSAN-MARS-xxxx). Turn the robot off and on, and make sure no other phone is connected to it. |
| iPhone: the page doesn't load | Check that the phone is still on the NAFSAN-MARS Wi-Fi (it may jump back to your home Wi-Fi). Type **http://** in front of 192.168.4.1. Turn off mobile data, or iOS's "Private Relay", if it keeps trying the internet. |
| The ESP32 resets when the servos or motors move | The buck converter is too weak or set too low. Use the size in the parts list, set to 5.0 V, and charge the cells. Don't run it from USB power alone. |
| Servos twitch when the rover starts | The buck must give 5 V at 5 A, with the capacitor. Charge the cells. Lower the speed. |
| Motors hum but the rover does not move | Speed too low for the load: use speed 6–9 or MAX. Check the motor wires on the DRV8833 OUT pins and the jumpers PCA9685 8–15 → IN1–IN4. If your DRV8833 has no pull-up on EEP, link EEP to VCC. |
| Drives in a curve when it should go straight | Check the steering trims (section 8). One motor of a side may be wired backwards. |
| The rover stops by itself when driving forward | The wall stop: something is closer than 15 cm in front of the eyes (or the mast is looking at the deck: centre it with `N`). |
| The distance always shows "--" | HC-SR04P: VCC on 3.3 V, TRIG on GPIO 26, ECHO on GPIO 27. The 5 V HC-SR04 does not work at 3.3 V. |
| The body leans or the suspension is stiff | The pivot nuts are too tight. Loosen them until the rockers and bogies swing by their own weight. |
| Slows down after a while | The cells are getting empty. Recharge when it gets slow. |

## Licence

© 2026 NAFSAN ROBOTICS. Everything here (3D designs, pictures, video, this guide and all the code) is
licensed **CC BY-NC-SA 4.0: non-commercial use only**. You may build, change and share it for personal,
school and club use if you credit NAFSAN ROBOTICS and share your changes the same way. Selling parts, kits,
robots or files, or using the code or designs commercially, needs written permission. See [LICENSE](LICENSE).

"NASA", "Curiosity" and "Perseverance" are named only to describe the style of the design. This is an
independent hobby project and is not affiliated with or endorsed by NASA.

ESP32 is a trademark of Espressif Systems (Shanghai) Co., Ltd. NAFSAN ROBOTICS is not connected with or endorsed by Espressif. App Inventor is a project of MIT. LEGO® is a trademark of the LEGO Group, which does not sponsor or endorse this project.
