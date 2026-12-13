# ESP32-Panda

A panda munches bamboo in a sunlit grove. Watch its paw slide along the stalk as it takes a bite, with butterflies fluttering overhead. The eight-second scene starts automatically.

<p align="center"><img src="docs/images/demo.gif" width="432" alt="Panda on a simulated M5StickC Plus"></p>

[Watch the animation without the bezel](docs/images/panda.gif)

## Controls

| Action | ESP32 | Windows |
|---|---|---|
| Attract extra butterflies | Tap A | Z |
| Change the palette | Tap B | X |
| Pause or resume | Hold A | Space |
| Guide the butterflies | Tilt the device | Arrow keys |

![Three colour palettes](docs/images/themes.png)

## Hardware

Install the M5Stack board package, [M5Unified](https://github.com/m5stack/M5Unified) and [M5GFX](https://github.com/m5stack/M5GFX). The build targets m5stack:esp32 2.0.8 with both libraries at 0.3.1. Open [Panda.ino](Panda/Panda.ino) in Arduino IDE, choose M5StickC Plus or Core2, select the serial port and upload.

The M5StickC Plus uses its native 240 × 135 display. Core2 centres a 320 × 180 image. [Config.h](Panda/Config.h) sets brightness, tilt sensitivity and the minimum frame interval. Monitor frame timing at 115200 baud.

## Animation

[Scene.cpp](Panda/Scene.cpp) draws each frame in RGB565. The stalk and paw move together while the jaw opens and closes. Each butterfly follows its own path and changes wing width as it flaps. The simulation advances in 25 ms steps. The sketch transfers the image in alternating DMA strips.

![Panda animation frame](docs/images/action.png)

## Desktop simulator

Build with CMake 3.16 or later and a C++17 compiler.

~~~powershell
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
~~~

Open Panda.exe in build/tools/simulator or its Release subdirectory. Press Escape to close. See [simulator notes](tools/simulator/README.md) to regenerate the previews.

## License

[Apache License 2.0](LICENSE). Original artwork drawn in C++. The sketch and simulator build on ESP32-Valentine and ESP32-DrStrangePortal by Luis Llamas.
