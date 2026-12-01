# st7735: the baby-warmer TFT display

`input/` is the display driver for the baby warmer. Its consumer is
`../plan2040/apps/babywarmer/`, which keeps `tft/` as an **unmodified
1:1 copy** of `input/`. It uses only `display.h`
(`display_init()`/`display_update()`) and exposes it as `/dev/tft/*`.
Don't edit plan2040 from here.

The workflow: the babywarmer side writes its wishes in
`../plan2040/apps/babywarmer/TFT-CHANGES-WANTED.md`. They get
implemented in `input/`, and the reply (changed fields and files, what
was tested) goes in `input/HANDOFF.md`. Then commit, because the
babywarmer side records the commit it copies.

The top level (`main.c`, `emojis.h`, ...) is the original emoji demo,
mostly history.

## Build (firmware)

The ARM compiler is not on `$PATH`; it lives inside the SDK. This is the
same setup as `../plan2040/README.md`, "Building":

```sh
export PICO_SDK_PATH=/home/leon/pico/pico-sdk
export PICO_TOOLCHAIN_PATH=/home/leon/pico/pico-sdk/toolchain/gcc-arm-none-eabi-10.3-2021.10
export CMAKE_FIND_ROOT_PATH=$PICO_TOOLCHAIN_PATH
export CMAKE_FIND_ROOT_PATH_MODE_PROGRAM=NEVER
export CMAKE_FIND_ROOT_PATH_MODE_LIBRARY=ONLY
export CMAKE_FIND_ROOT_PATH_MODE_INCLUDE=ONLY
cd input && mkdir -p build && cd build && cmake .. && make -j$(nproc)
```

This produces `input/build/warmer_display_demo.uf2`. `APGAR_FAST_DEMO`
is ON in this bench build only (it turns checkpoints into seconds).
Plan2040 builds without it.

## Test (host, no board)

```sh
make -C tests/host check
```

This runs `input/display.c` against `tests/host/fake_st7735.c` (a
framebuffer) and checks pixels. Extend `tests/host/test_display.c` for
every change to `input/`. Do both, the firmware build and the host
test, before handing off.
