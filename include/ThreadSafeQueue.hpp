#pragma once

#include <queue>
#include <mutex>
#include <condition_variable>
#include <vector>
#include <cstdint>

struct RawPacket {
    std::vector<uint8_t> data;
    size_t length = 0;
};

class ThreadSafeQueue {
public:
    ThreadSafeQueue() {
        is_stopped_ = false;
    }

    void push(RawPacket packet) {
        std::lock_guard<std::mutex> lock(mtx_);
        queue_.push(packet);
        cv_.notify_one();
    }

    bool pop(RawPacket& out_packet) {
        std::unique_lock<std::mutex> lock(mtx_);

        while (queue_.empty()) {
            if (is_stopped_) {
                return false;
            }
            cv_.wait(lock);
        }

        out_packet = queue_.front();
        queue_.pop();
        return true;
    }

    void stop() {
        {
            std::lock_guard<std::mutex> lock(mtx_);
            is_stopped_ = true;
        }
        cv_.notify_all();
    }

private:
    std::queue<RawPacket> queue_;
    std::mutex mtx_;
    std::condition_variable cv_;
    bool is_stopped_;
};
