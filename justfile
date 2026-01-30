build-init:


build:
    cmake -B build -S . -G Ninja
    ninja -C build

run:
    ./build/MyGame
