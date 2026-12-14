# c-bsp-core

[![License: MIT](https://img.shields.io/badge/License-MIT-blue.svg)](LICENSE)
[![C99](https://img.shields.io/badge/Standard-C99-555555.svg)](CMakeLists.txt)

Zero-allocation, portable **C99** embedded Board Support Package (BSP) core primitives designed for microcontrollers (STM32, GD32, TI C2000, NXP, RISC-V) and bare-metal firmware.

零动态内存分配、可移植的 **C99** 嵌入式 BSP 基础核心库，适用于工业控制、变频驱动和单片机裸机固件开发。

## Included Primitives / 包含模块

- **`bsp_ringbuf`**: Lock-free single-producer/single-consumer byte ring buffer (power-of-two capacity).
- **`bsp_crc16`**: Standard table-free CRC-16/MODBUS (`0xA001`, init `0xFFFF`).
- **`bsp_pid`**: Discrete-time PID controller with conditional integration anti-windup and filtered derivative.
- **`bsp_filter`**: First-order EMA low-pass filter and median-of-3 ADC spike rejection filter.
- **`bsp_timer`**: 32-bit tick wrap-around-safe one-shot and periodic software timers.

## Build & Test / 构建与测试

```bash
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

Or with `make`:

```bash
make test
```

## Related Projects

Part of the [Frank-amber/bsp](https://github.com/Frank-amber/bsp) open-source engineering suite.

## License

MIT License — see [LICENSE](LICENSE).
