// Copyright (C) 2026 Alex (OpenSimWheel)
// SPDX-License-Identifier: GPL-3.0-or-later

#include "osw_telemetry.hpp"
#include <chrono>
#include <iostream>
#include <thread>

int main() {
    osw::TelemetryUdpReceiver rx(20778);
    osw::TelemetryFrame frame;
    std::cout << "OpenSimWheel C++ Telemetry Monitor listening on UDP 20778...\n";
    std::cout << "Detected Linux Simulator: " << osw::detect_running_linux_sim() << "\n";

    while (true) {
        if (rx.poll(frame)) {
            std::cout << "\r[" << frame.sim << "] Gear: " << frame.gear
                      << " | RPM: " << frame.rpm << "/" << frame.max_rpm
                      << " | Speed: " << frame.speed << " km/h"
                      << " | Fuel: " << frame.fuel << "L   " << std::flush;
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(16));
    }
    return 0;
}
