#pragma once

#include "ProtocolHeaders.hpp"
#include <string>
#include <cstdint>

struct ParsedPacket {
    bool        is_valid = false;
    std::string protocol;       // "TCP", "UDP", "ICMP", or "OTHER"
    std::string src_ip;
    std::string dest_ip;
    uint16_t    src_port = 0;
    uint16_t    dest_port = 0;
    std::string flags_summary;  // "[SYN ACK]", etc.
    int         payload_len = 0;
    uint16_t    total_len = 0;
};

class PacketParser {
public:
    // Core decoding method
    static ParsedPacket parse(const uint8_t* buffer, size_t length);

private:
    // Internal helper routines
    static std::string ip_to_string(uint32_t ip_bytes);
    static std::string parse_tcp_flags(uint8_t flags);
};