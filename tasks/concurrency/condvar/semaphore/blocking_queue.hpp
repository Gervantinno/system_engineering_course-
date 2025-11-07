#pragma once

#include "tagged_semaphore.hpp"

#include <deque>
#include <utility>

namespace solutions {

// Bounded Blocking Multi-Producer/Multi-Consumer (MPMC) Queue

template <typename T>
class BlockingQueue {
 public:
  explicit BlockingQueue(size_t capacity)
      : slots_((size_t)capacity), items_(0), mutex_(1) {
  }

  // Inserts the specified element into this queue,
  // waiting if necessary for space to become available.
  void Put(T value) {
    auto slot_token = slots_.Acquire();

    auto guard = mutex_.Acquire();

    buffer_.push_back(std::move(value));

    mutex_.Release(std::move(guard));

    items_.Release(std::move(slot_token));
  }

  // Retrieves and removes the head of this queue,
  // waiting if necessary until an element becomes available
  T Take() {
    auto item_token = items_.Acquire();

    auto guard = mutex_.Acquire();

    T value = std::move(buffer_.front());
    buffer_.pop_front();

    mutex_.Release(std::move(guard));

    slots_.Release(std::move(item_token));

    return value;
  }

 private:
  std::deque<T> buffer_;

  struct Tag {};
  TaggedSemaphore<Tag> slots_; 
  TaggedSemaphore<Tag> items_;
  TaggedSemaphore<Tag> mutex_;
};

}  // namespace solutions
