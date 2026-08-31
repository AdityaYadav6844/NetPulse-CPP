#include "StatsTracker.hpp"
#include <iostream>
#include <iomanip>

StatsTracker::StatsTracker()
    : start_time_(std::chrono::steady_clock::now()),
      total_bytes_(0),
      total_packets_(0),
      tcp_packets_(0),
      udp_packets_(0),
      icmp_packets_(0) {}

void StatsTracker::update(const ParsedPacket& pkt) {
    if (!pkt.is_valid) return;

    total_packets_++;
    total_bytes_ += pkt.total_len;

    if (pkt.protocol == "TCP") {
        tcp_packets_++;
    } else if (pkt.protocol == "UDP") {
        udp_packets_++;
    } else if (pkt.protocol == "ICMP") {
        icmp_packets_++;
    }
}

double StatsTracker::get_elapsed_seconds() const {
    auto now = std::chrono::steady_clock::now();
    std::chrono::duration<double> duration = now - start_time_;
    return duration.count();
}

double StatsTracker::get_throughput_kbps() const {
    double seconds = get_elapsed_seconds();
    if (seconds <= 0.0) return 0.0;
    return (total_bytes_ * 8.0) / (seconds * 1000.0);
}

uint64_t StatsTracker::get_total_bytes() const    { return total_bytes_; }
uint64_t StatsTracker::get_total_packets() const  { return total_packets_; }
uint64_t StatsTracker::get_tcp_packets() const    { return tcp_packets_; }
uint64_t StatsTracker::get_udp_packets() const    { return udp_packets_; }
uint64_t StatsTracker::get_icmp_packets() const   { return icmp_packets_; }

void StatsTracker::print_summary() const {
    double elapsed = get_elapsed_seconds();
    double throughput = get_throughput_kbps();

    std::cout << "\n====================================================================================\n";
    std::cout << "  SESSION TRAFFIC SUMMARY (StatsTracker Engine)\n";
    std::cout << "====================================================================================\n";
    std::cout << "* Total Packets Captured: " << total_packets_ << "\n";
    std::cout << "* Total Data Volume     : " << total_bytes_ << " bytes (" << (total_bytes_ / 1024.0) << " KB)\n";
    std::cout << "* Active Duration       : " << std::fixed << std::setprecision(2) << elapsed << " seconds\n";
    std::cout << "* Average Throughput    : " << std::fixed << std::setprecision(2) << throughput << " Kbps\n";
    std::cout << "* Protocol Distribution : TCP=" << tcp_packets_ 
              << " | UDP=" << udp_packets_ 
              << " | ICMP=" << icmp_packets_ << "\n";
    std::cout << "====================================================================================\n";
}