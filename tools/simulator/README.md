# Panda simulator

Use the build commands in the repository README. Panda.exe is a Windows player that pauses when the window loses focus. The portable scene_sim exporter renders the same scene in 160 steps of 50 ms.

Run ./tools/simulator/make_images.ps1 from the repository root with CMake, a C++17 toolchain and ImageMagick 7 on PATH. The script writes temporary PPM frames to tools/simulator/frames. It generates two looping GIFs and four PNG previews under docs/images.

Hardware brightness, frame rate and tilt response may differ from the desktop preview.
