# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

Read AGENTS.md

## Commands

### Firmware (PlatformIO)
- `pio-on && pio run` — build firmware (default env: `esp32`)
- `pio run -e <env>` — build a specific environment (e.g. `esp32c3`, `esp32s3-cdc`, `m5stickc`)
- `pio run -e esp32 -t upload` — build and flash to device
- `pio-on && pio` — shorthand used in AGENTS.md to run PlatformIO

Available environments: `esp32`, `esp32c3`, `esp32c3-cdc`, `esp32s6`, `esp32s3-cdc`, `esp32c6`, `esp32c6-cdc`, `esp32-verbose`, `m5stickc`, `m5stickc-plus`, `m5atom`, `macchina-a0`

### UI (in `ui/` directory)
- `npm run build` — build UI and regenerate C++ headers in `src/`
- `npm run build:watch` — watch mode for iterative UI development
- `npm run check` — TypeScript + Svelte type checking
- `npm run test` — run Playwright e2e tests
- `npm run test:ui` — run Playwright tests with interactive UI

### Native C++ tests
- Tests in `test/test_native_improv/` run via PlatformIO's native test runner

## TypeScript
Do not fix TypeScript errors without permission.

## Architecture

ESPresense is an ESP32 BLE presence-detection firmware with an embedded web UI. Two main layers:

### Firmware (`src/`, C++ / Arduino / PlatformIO)
- `main.cpp` — device init, BLE scan loop, MQTT publishing, FreeRTOS task management
- `BleFingerprint.cpp/h` — per-device BLE fingerprint: RSSI tracking, distance conversion, adaptive percentile filtering
- `BleFingerprintCollection.cpp/h` — manages all fingerprints, inclusion/exclusion rules, adaptive reporting
- `mqtt.cpp/h` — Home Assistant MQTT Discovery, telemetry publishing, config subscriptions
- `HttpWebServer.cpp/h` — serves the embedded web UI via the generated `src/ui_*.h` headers
- `lib/filtering/` — signal processing (AdaptivePercentileRSSI)
- `lib/multi_network/` — multi-WiFi network support
- Sensor support files (`AHTX0`, `BME280`, `BH1750`, etc.) are conditionally compiled via `#ifdef SENSORS`

Build flags disable exceptions and RTTI (`-fno-exceptions`, `-fno-rtti`) — memory is tight on ESP32.

### UI (`ui/`, SvelteKit + Svelte 5 + Tailwind + Skeleton UI)
SvelteKit with static adapter (fully prerendered). Pages: dashboard, settings, hardware, devices, fingerprints, network.

**Critical build integration**: `ui/plugins/cpp.ts` is a custom Vite plugin that runs after every UI build. It:
1. Takes all bundled UI assets
2. Compresses them with Zopfli
3. Writes C++ header files (`src/ui_html.h`, `src/ui_app_immutable_*.h`, `src/ui_routes.h`, etc.)

These headers are `#include`d into `HttpWebServer.cpp` so the firmware serves the UI from flash without a filesystem. **After any change to `ui/`, run `npm run build` in `ui/` to regenerate these headers before building firmware.**

### Communication
- MQTT for Home Assistant integration and telemetry
- WebSocket for real-time UI updates
- HTTP for the web configuration interface (served from embedded headers)
