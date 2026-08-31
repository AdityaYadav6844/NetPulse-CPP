#include "PacketParser.hpp"
#include <arpa/inet.h>

std::string PacketParser::ip_to_string(uint32_t ip_bytes) {
    char str[INET_ADDRSTRLEN];
    inet_ntop(AF_INET, &ip_bytes, str, INET_ADDRSTRLEN);
    return std::string(str);
}

std::string PacketParser::parse_tcp_flags(uint8_t flags) {
    std::string result = "[";
    if (flags & TCPFlags::SYN) result += "SYN ";
    if (flags & TCPFlags::ACK) result += "ACK ";
    if (flags & TCPFlags::FIN) result += "FIN ";
    if (flags & TCPFlags::RST) result += "RST ";
    if (flags & TCPFlags::PSH) result += "PSH ";
    if (flags & TCPFlags::URG) result += "URG ";
    if (result.length() > 1) result.pop_back();
    result += "]";
    return result;
}

ParsedPacket PacketParser::parse(const uint8_t* buffer, size_t length) {
    ParsedPacket pkt;

    // 1. Basic length check (Ethernet Header 14B + Min IPv4 Header 20B)
    if (length < 14 + 20) {
        return pkt;
    }

    // 2. Parse Layer 2 (Ethernet)
    const auto* eth = reinterpret_cast<const EthernetHeader*>(buffer);
    if (ntohs(eth->ether_type) != 0x0800) { // Check for IPv4 EtherType
        return pkt;
    }

    // 3. Parse Layer 3 (IPv4)
    const auto* ip = reinterpret_cast<const IPv4Header*>(buffer + 14);
    int ip_header_len = (ip->ver_ihl & 0x0F) * 4;
    pkt.total_len = ntohs(ip->total_length);
    pkt.src_ip = ip_to_string(ip->src_ip);
    pkt.dest_ip = ip_to_string(ip->dest_ip);

    const uint8_t* l4_buffer = buffer + 14 + ip_header_len;

    // 4. Parse Layer 4 (TCP / UDP / ICMP)
    if (ip->protocol == 6) { // TCP
        pkt.protocol = "TCP";
        const auto* tcp = reinterpret_cast<const TCPHeader*>(l4_buffer);
        pkt.src_port = ntohs(tcp->src_port);
        pkt.dest_port = ntohs(tcp->dest_port);

        int tcp_header_len = ((tcp->data_offset_reserved >> 4) & 0x0F) * 4;
        int payload = pkt.total_len - (ip_header_len + tcp_header_len);
        pkt.payload_len = (payload > 0) ? payload : 0;
        pkt.flags_summary = parse_tcp_flags(tcp->flags);
        pkt.is_valid = true;

    } else if (ip->protocol == 17) { // UDP
        pkt.protocol = "UDP";
        const auto* udp = reinterpret_cast<const UDPHeader*>(l4_buffer);
        pkt.src_port = ntohs(udp->src_port);
        pkt.dest_port = ntohs(udp->dest_port);

        int payload = pkt.total_len - (ip_header_len + 8);
        pkt.payload_len = (payload > 0) ? payload : 0;
        pkt.flags_summary = "[-]";
        pkt.is_valid = true;

    } else if (ip->protocol == 1) { // ICMP
        pkt.protocol = "ICMP";
        pkt.flags_summary = "[-]";
        pkt.payload_len = 0;
        pkt.is_valid = true;
    }

    return pkt;
}