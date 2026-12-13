# `osw-telemetry-cpp` — Single-Header C++17/20 Sim-Racing Telemetry SDK for Linux

Zero-dependency, single-header (`include/osw_telemetry.hpp`) C++17/20 library for Linux sim-racing developers who want to read live telemetry (**RPM, Speed, Gear, Pedals, Fuel, Tyre/Brake Temps, Lap Times, Flags, Spotter**) from **OpenSimWheel Hub** or detect running Wine/Proton simulators via `/proc`.

---

## Quick Usage / Utilizzo Rapido

Copy `include/osw_telemetry.hpp` into your C++ project:

```cpp
#include "osw_telemetry.hpp"

int main() {
    osw::TelemetryUdpReceiver rx(20778);
    osw::TelemetryFrame frame;
    if (rx.poll(frame)) {
        // frame.rpm, frame.speed, frame.gear, frame.fuel, frame.tyre_fl ...
    }
}
```

### Build the Example
```bash
cmake -S . -B build && cmake --build build
./build/osw_live_monitor
```

---

## Support the Project / Supporta il Progetto

[![Ko-fi](https://img.shields.io/badge/Support%20on-Ko--fi-FF5E5B?style=for-the-badge&logo=ko-fi&logoColor=white)](https://ko-fi.com/alturs)
[![PayPal](https://img.shields.io/badge/Donate-PayPal-00457C?style=for-the-badge&logo=paypal&logoColor=white)](https://www.paypal.me/Alturs329)
