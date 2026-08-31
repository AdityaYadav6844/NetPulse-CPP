# NetPulse-CPP

A multi-threaded network packet sniffer and protocol analyzer built in C++17 using Linux raw sockets (`AF_PACKET`).

---

## Architecture

NetPulse-CPP uses a **Producer-Consumer multi-threaded model** to decouple capture from packet processing:

* **Producer Thread:** Ingests raw Ethernet frames from the data link layer via `recvfrom()` and pushes them to a thread-safe queue.
* **ThreadSafeQueue:** Synchronized queue using `std::mutex` and `std::condition_variable` with zero busy-waiting.
* **Consumer Thread:** Parses Layer 2/3/4 headers, computes live bandwidth throughput, and renders traffic statistics.

---

## Features

- **Layer 2–4 Protocol Parsing:** Decodes Ethernet, IPv4, TCP (SYN, ACK, FIN, RST, PSH, URG), UDP, and ICMP.
- **Traffic Telemetry:** Live throughput tracking (Kbps) and protocol distribution.
- **Thread Safety:** Synchronization using RAII lock guards and condition variables.

---

## Build & Run

### Compilation
```bash
g++ -std=c++17 -pthread -Iinclude src/PacketParser.cpp src/StatsTracker.cpp src/main.cpp -o netpulse

