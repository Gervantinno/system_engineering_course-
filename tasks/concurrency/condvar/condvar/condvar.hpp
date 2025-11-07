#pragma once

#include <atomic>
#include <cstdint>

namespace stdlike {

class CondVar {
 public:
  // Mutex - BasicLockable
  // https://en.cppreference.com/w/cpp/named_req/BasicLockable
  template <class Mutex>
  void Wait(Mutex& mutex) {
    uint64_t cur = seq_.load(std::memory_order_relaxed);

    mutex.unlock();
    std::atomic_wait(&seq_, cur);
    mutex.lock();
  }

  void NotifyOne() {
    seq_.fetch_add(1, std::memory_order_release);
    std::atomic_notify_one(&seq_);
  }

  void NotifyAll() {
    seq_.fetch_add(1, std::memory_order_release);
    std::atomic_notify_all(&seq_);
  }

 private:
  std::atomic<uint64_t> seq_{0};
};

}  // namespace stdlike
