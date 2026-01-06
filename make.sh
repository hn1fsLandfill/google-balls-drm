#!/bin/sh
gcc -o googleballs-drm src/*.c -Iinclude $(pkg-config --cflags --libs libdrm) $(pkg-config --cflags --libs libinput) $(pkg-config --cflags --libs libudev) -lm
#stop pq-2-2 vendor.hwcomposer-2-1
