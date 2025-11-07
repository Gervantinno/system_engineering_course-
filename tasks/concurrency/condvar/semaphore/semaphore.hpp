#pragma once

#include <condition_variable>
#include <cstdint>
#include <mutex>

namespace solutions {

// A Counting semaphore

// Semaphores are often used to restrict the number of threads
// than can access some (physical or logical) resource

class Semaphore {
 public: 
  explicit Semaphore(size_t initial) : permits_(initial) {
  }

  // Acquires a permit from this semaphore,
  // blocking until one is available
  void Acquire() {
    std::unique_lock<std::mutex> lk(m_);
    cv_.wait(lk, [this] { return permits_ > 0; });
    --permits_;
  }

  // Releases a permit, returning it to the semaphore
  void Release() {
    {
      std::lock_guard<std::mutex> lg(m_);
      ++permits_;
    }
    cv_.notify_one();
  }

 private:
  std::mutex m_;
  std::condition_variable cv_;
  size_t permits_{0};
};

}  // namespace solutions
