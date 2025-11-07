#pragma once

#include "future.hpp"

#include <memory>

namespace stdlike {

template <typename T>
class Promise {
 public:
  Promise() {
  }

  // Non-copyable
  Promise(const Promise&) = delete;
  Promise& operator=(const Promise&) = delete;

  // Movable
  Promise(Promise&&) = default;
  Promise& operator=(Promise&&) = default;

  // One-shot
  Future<T> MakeFuture() {
    return Future<T>(state_);
  }

  // One-shot
  // Fulfill promise with value
  void SetValue(T value) {
    std::lock_guard<std::mutex> lk(state_->m);
    state_->result = std::move(value);
    state_->ready = true;
    state_->cv.notify_all();
  }

  // One-shot
  // Fulfill promise with exception
  void SetException(std::exception_ptr ex) {
    std::lock_guard<std::mutex> lk(state_->m);
    state_->result = std::move(ex);
    state_->ready = true;
    state_->cv.notify_all();
  }

 private:
  std::shared_ptr<detail::SharedState<T>> state_{std::make_shared<detail::SharedState<T>>()};
};

}  // namespace stdlike
