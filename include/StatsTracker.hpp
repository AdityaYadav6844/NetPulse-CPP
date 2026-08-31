#pragma once

#include "PacketParser.hpp"
#include <chrono>
#include <cstdint>

class StatsTracker {
public:
    StatsTracker();

    // Ingest a newly parsed packet to update internal counters
    void update(const ParsedPacket& pkt);

    // Bandwidth calculation (Kbps)
    double get_throughput_kbps() const;

    // Elapsed time in seconds
    double get_elapsed_seconds() const;

    // Getters for telemetry metrics
    uint64_t get_total_bytes() const;
    uint64_t get_total_packets() const;
    uint64_t get_tcp_packets() const;
    uint64_t get_udp_packets() const;
    uint64_t get_icmp_packets() const;

    // Print a clean summary report to terminal
    void print_summary() const;

private:
    std::chrono::steady_clock::time_point start_time_;
    uint64_t total_bytes_;
    uint64_t total_packets_;
    uint64_t tcp_packets_;
    uint64_t udp_packets_;
    uint64_t icmp_packets_;
};  