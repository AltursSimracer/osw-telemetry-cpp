// Copyright (C) 2026 Alex (OpenSimWheel)
// SPDX-License-Identifier: GPL-3.0-or-later
// Single-header zero-dependency C++17/20 Sim-Racing Telemetry SDK for Linux

#pragma once

#include <algorithm>
#include <array>
#include <cctype>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <string>

#ifndef _WIN32
#include <arpa/inet.h>
#include <fcntl.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>
#endif

namespace osw {

struct TelemetryFrame {
    std::string sim{"Waiting..."};
    std::string track{"default_track"};
    std::string car{"default_car"};
    int rpm{0};
    int max_rpm{8500};
    int speed{0};
    std::string gear{"N"};
    int led_pct{0};

    double throttle{0.0};
    double brake{0.0};
    double clutch{0.0};
    double fuel{0.0};
    double fuel_laps{0.0};
    double delta_t{0.0};

    int tc{0};
    int abs{0};
    double brake_bias{58.0};
    int drs{0};
    double ers{0.0};
    std::string flag{"none"};

    double tyre_fl{0.0}, tyre_fr{0.0}, tyre_rl{0.0}, tyre_rr{0.0};
    double brake_fl{0.0}, brake_fr{0.0}, brake_rl{0.0}, brake_rr{0.0};

    double cur_lap{0.0};
    double best_lap{0.0};
    double last_lap{0.0};
    int lap{1};
    int pos{1};
    bool in_pit{false};
    int spotter_left{0};
    int spotter_right{0};
    uint64_t packets{0};
};

class JsonExtractor {
public:
    static std::string str(const std::string& json, const char* key, const std::string& def = "") {
        std::string needle = std::string("\"") + key + "\"";
        size_t pos = json.find(needle);
        if (pos == std::string::npos) return def;
        pos = json.find(':', pos + needle.size());
        if (pos == std::string::npos) return def;
        pos = json.find('"', pos + 1);
        if (pos == std::string::npos) return def;
        size_t end = json.find('"', pos + 1);
        if (end == std::string::npos) return def;
        return json.substr(pos + 1, end - pos - 1);
    }

    static double num(const std::string& json, const char* key, double def = 0.0) {
        std::string needle = std::string("\"") + key + "\"";
        size_t pos = json.find(needle);
        if (pos == std::string::npos) return def;
        pos = json.find(':', pos + needle.size());
        if (pos == std::string::npos) return def;
        pos++;
        while (pos < json.size() && (json[pos] == ' ' || json[pos] == '\t')) pos++;
        char* endptr = nullptr;
        double v = std::strtod(json.c_str() + pos, &endptr);
        return (endptr != json.c_str() + pos) ? v : def;
    }

    static bool flag_bool(const std::string& json, const char* key, bool def = false) {
        std::string needle = std::string("\"") + key + "\"";
        size_t pos = json.find(needle);
        if (pos == std::string::npos) return def;
        pos = json.find(':', pos + needle.size());
        if (pos == std::string::npos) return def;
        if (json.compare(pos + 1, 5, " true") == 0 || json.compare(pos + 1, 4, "true") == 0) return true;
        if (json.compare(pos + 1, 6, " false") == 0 || json.compare(pos + 1, 5, "false") == 0) return false;
        return def;
    }
};

inline void parse_telemetry_json(const std::string& json, TelemetryFrame& out) {
    out.sim          = JsonExtractor::str(json, "sim", out.sim);
    out.track        = JsonExtractor::str(json, "track", out.track);
    out.car          = JsonExtractor::str(json, "car", out.car);
    out.rpm          = static_cast<int>(JsonExtractor::num(json, "rpm", out.rpm));
    out.max_rpm      = static_cast<int>(JsonExtractor::num(json, "max_rpm", out.max_rpm));
    out.speed        = static_cast<int>(JsonExtractor::num(json, "speed", out.speed));
    out.gear         = JsonExtractor::str(json, "gear", out.gear);
    out.led_pct      = static_cast<int>(JsonExtractor::num(json, "led_pct", out.led_pct));
    out.throttle     = JsonExtractor::num(json, "throttle", out.throttle);
    out.brake        = JsonExtractor::num(json, "brake", out.brake);
    out.clutch       = JsonExtractor::num(json, "clutch", out.clutch);
    out.fuel         = JsonExtractor::num(json, "fuel", out.fuel);
    out.fuel_laps    = JsonExtractor::num(json, "fuel_laps", out.fuel_laps);
    out.delta_t      = JsonExtractor::num(json, "delta_t", out.delta_t);
    out.tc           = static_cast<int>(JsonExtractor::num(json, "tc", out.tc));
    out.abs          = static_cast<int>(JsonExtractor::num(json, "abs", out.abs));
    out.brake_bias   = JsonExtractor::num(json, "brake_bias", out.brake_bias);
    out.drs          = static_cast<int>(JsonExtractor::num(json, "drs", out.drs));
    out.ers          = JsonExtractor::num(json, "ers", out.ers);
    out.flag         = JsonExtractor::str(json, "flag", out.flag);
    out.tyre_fl      = JsonExtractor::num(json, "tyre_fl", out.tyre_fl);
    out.tyre_fr      = JsonExtractor::num(json, "tyre_fr", out.tyre_fr);
    out.tyre_rl      = JsonExtractor::num(json, "tyre_rl", out.tyre_rl);
    out.tyre_rr      = JsonExtractor::num(json, "tyre_rr", out.tyre_rr);
    out.brake_fl     = JsonExtractor::num(json, "brake_fl", out.brake_fl);
    out.brake_fr     = JsonExtractor::num(json, "brake_fr", out.brake_fr);
    out.brake_rl     = JsonExtractor::num(json, "brake_rl", out.brake_rl);
    out.brake_rr     = JsonExtractor::num(json, "brake_rr", out.brake_rr);
    out.cur_lap      = JsonExtractor::num(json, "cur_lap", out.cur_lap);
    out.best_lap     = JsonExtractor::num(json, "best_lap", out.best_lap);
    out.last_lap     = JsonExtractor::num(json, "last_lap", out.last_lap);
    out.lap          = static_cast<int>(JsonExtractor::num(json, "lap", out.lap));
    out.pos          = static_cast<int>(JsonExtractor::num(json, "pos", out.pos));
    out.in_pit       = JsonExtractor::flag_bool(json, "in_pit", out.in_pit);
    out.spotter_left = static_cast<int>(JsonExtractor::num(json, "spotter_left", out.spotter_left));
    out.spotter_right= static_cast<int>(JsonExtractor::num(json, "spotter_right", out.spotter_right));
    out.packets++;
}

#ifndef _WIN32
class TelemetryUdpReceiver {
public:
    explicit TelemetryUdpReceiver(uint16_t port = 20778) {
        fd_ = ::socket(AF_INET, SOCK_DGRAM, 0);
        if (fd_ >= 0) {
            int opt = 1;
            ::setsockopt(fd_, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));
            ::fcntl(fd_, F_SETFL, O_NONBLOCK);
            sockaddr_in addr{};
            addr.sin_family = AF_INET;
            addr.sin_addr.s_addr = INADDR_ANY;
            addr.sin_port = htons(port);
            if (::bind(fd_, reinterpret_cast<sockaddr*>(&addr), sizeof(addr)) < 0) {
                ::close(fd_);
                fd_ = -1;
            }
        }
    }

    ~TelemetryUdpReceiver() {
        if (fd_ >= 0) ::close(fd_);
    }

    bool poll(TelemetryFrame& frame) {
        if (fd_ < 0) return false;
        bool updated = false;
        char buf[8192];
        while (true) {
            ssize_t n = ::recv(fd_, buf, sizeof(buf) - 1, 0);
            if (n <= 0) break;
            buf[n] = '\0';
            parse_telemetry_json(std::string(buf, static_cast<size_t>(n)), frame);
            updated = true;
        }
        return updated;
    }

private:
    int fd_{-1};
};

inline std::string detect_running_linux_sim() {
    namespace fs = std::filesystem;
    std::error_code ec;
    for (const auto& entry : fs::directory_iterator("/proc", ec)) {
        std::string pid = entry.path().filename().string();
        if (pid.empty() || !std::isdigit(static_cast<unsigned char>(pid[0]))) continue;
        std::ifstream f(entry.path() / "cmdline", std::ios::binary);
        if (!f.is_open()) continue;
        std::string cmd((std::istreambuf_iterator<char>(f)), std::istreambuf_iterator<char>());
        for (char& c : cmd) if (c == '\0') c = ' ';
        std::transform(cmd.begin(), cmd.end(), cmd.begin(), [](unsigned char c) { return static_cast<char>(std::toupper(c)); });
        if (cmd.find("LE MANS ULTIMATE") != std::string::npos) return "LMU";
        if (cmd.find("AC2-WIN64-SHIPPING") != std::string::npos) return "ACC";
        if (cmd.find("ASSETTOCORSAEVO") != std::string::npos || cmd.find("ACS.EXE") != std::string::npos) return "AC";
        if (cmd.find("RFACTOR2.EXE") != std::string::npos) return "RF2";
        if (cmd.find("AMS2AVX.EXE") != std::string::npos || cmd.find("AMS2.EXE") != std::string::npos) return "AMS2";
        if (cmd.find("RRRE64.EXE") != std::string::npos || cmd.find("RRRE.EXE") != std::string::npos) return "RRRE";
    }
    return "NONE";
}
#endif

} // namespace osw
