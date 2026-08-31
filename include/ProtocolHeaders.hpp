#pragma once

#include <cstdint>
#include <string>
#include <arpa/inet.h>

#pragma pack(push, 1)

// Layer 2: Ethernet Header
struct EthernetHeader {
    uint8_t  dest_mac[6];
    uint8_t  src_mac[6];
    uint16_t ether_type;
};

// Layer 3: IPv4 Header
struct IPv4Header {
    uint8_t  ver_ihl;
    uint8_t  tos;
    uint16_t total_length;
    uint16_t id;
    uint16_t flags_fo;
    uint8_t  ttl;
    uint8_t  protocol;     // 6 = TCP, 17 = UDP, 1 = ICMP
    uint16_t checksum;
    uint32_t src_ip;
    uint32_t dest_ip;
};

// Layer 4: TCP Header
struct TCPHeader {
    uint16_t src_port;
    uint16_t dest_port;
    uint32_t seq_num;
    uint32_t ack_num;
    uint8_t  data_offset_reserved; // Upper 4 bits = Data Offset
    uint8_t  flags;                // TCP Flags
    uint16_t window_size;
    uint16_t checksum;
    uint16_t urgent_ptr;
};

// Layer 4: UDP Header
struct UDPHeader {
    uint16_t src_port;
    uint16_t dest_port;
    uint16_t length;
    uint16_t checksum;
};

#pragma pack(pop)

// TCP Control Flag Bitmasks
namespace TCPFlags {
    constexpr uint8_t FIN = 0x01;
    constexpr uint8_t SYN = 0x02;
    constexpr uint8_t RST = 0x04;
    constexpr uint8_t PSH = 0x08;
    constexpr uint8_t ACK = 0x10;
    constexpr uint8_t URG = 0x20;
}

