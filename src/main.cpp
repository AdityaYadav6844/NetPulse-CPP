#include "PacketParser.hpp"
#include "StatsTracker.hpp"
#include "ThreadSafeQueue.hpp"

#include <iostream>
#include <iomanip>
#include <thread>
#include <unistd.h>
#include <sys/socket.h>
#include <netpacket/packet.h>
#include <net/ethernet.h>
#include <arpa/inet.h>

ThreadSafeQueue packet_queue;

void capture_worker(int sock_fd, int max_packets) {
    uint8_t buffer[65536];
    int packet_count = 0;

    while (packet_count < max_packets) {
        ssize_t data_size = recvfrom(sock_fd, buffer, sizeof(buffer), 0, nullptr, nullptr);

        if (data_size < 0) {
            continue;
        } else {
            RawPacket raw_pkt;
            raw_pkt.data.assign(buffer, buffer + data_size);
            raw_pkt.length = static_cast<size_t>(data_size);

            packet_queue.push(raw_pkt);
            packet_count++;
        }
    }

    packet_queue.stop();
}

void processing_worker(StatsTracker& tracker) {
    RawPacket raw_pkt;

    while (true) {
        bool has_packet = packet_queue.pop(raw_pkt);

        if (!has_packet) {
            break;
        } else {
            ParsedPacket pkt = PacketParser::parse(raw_pkt.data.data(), raw_pkt.length);

            if (!pkt.is_valid) {
                continue;
            } else {
                tracker.update(pkt);

                std::string src_endpoint = pkt.src_ip;
                if (pkt.src_port != 0) {
                    src_endpoint = src_endpoint + ":" + std::to_string(pkt.src_port);
                }

                std::string dest_endpoint = pkt.dest_ip;
                if (pkt.dest_port != 0) {
                    dest_endpoint = dest_endpoint + ":" + std::to_string(pkt.dest_port);
                }

                std::cout << std::left << std::setw(6)  << pkt.protocol
                          << std::setw(26) << src_endpoint
                          << " -> "
                          << std::setw(26) << dest_endpoint
                          << std::setw(12) << pkt.flags_summary
                          << std::setw(10) << (std::to_string(pkt.payload_len) + " B")
                          << pkt.total_len << " B\n";
            }
        }
    }
}

int main() {
    int sock_fd = socket(AF_PACKET, SOCK_RAW, htons(ETH_P_ALL));

    if (sock_fd < 0) {
        std::cerr << "[ERROR] Could not open raw socket. Please run with 'sudo'.\n";
        return 1;
    }

    std::cout << "====================================================================================\n";
    std::cout << "  NetPulse-CPP | Multi-Threaded Producer-Consumer Architecture\n";
    std::cout << "====================================================================================\n";
    std::cout << std::left << std::setw(6)  << "PROTO"
              << std::setw(26) << "SOURCE"
              << " -> "
              << std::setw(26) << "DESTINATION"
              << std::setw(12) << "FLAGS"
              << std::setw(10) << "PAYLOAD"
              << "TOTAL\n";
    std::cout << "------------------------------------------------------------------------------------\n";

    StatsTracker tracker;
    const int PACKETS_TO_CAPTURE = 25;

    std::thread producer(capture_worker, sock_fd, PACKETS_TO_CAPTURE);
    std::thread consumer(processing_worker, std::ref(tracker));

    producer.join();
    consumer.join();

    tracker.print_summary();

    close(sock_fd);
    return 0;
}
