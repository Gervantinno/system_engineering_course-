#pragma once

#include <condition_variable>
#include <exception>
#include <memory>
#include <mutex>
#include <variant>
#include <utility>

namespace stdlike {

namespace detail {

template <typename T>
struct SharedState {
  std::mutex m;
  std::condition_variable cv;
  bool ready{false};
  std::variant<T, std::exception_ptr> result;
};

}  // namespace detail

template <typename T>
class Future {
  template <typename U>
  friend class Promise;

 public:
  // Non-copyable
  Future(const Future&) = delete;
  Future& operator=(const Future&) = delete;

  // Movable
  Future(Future&&) = default;
  Future& operator=(Future&&) = default;

  // One-shot
  // Wait for result (value or exception)
  T Get() {
    if (!state_) {
      return T{};
    }

    std::unique_lock<std::mutex> lk(state_->m);
    state_->cv.wait(lk, [s = state_.get()] { return s->ready; });

    if (std::holds_alternative<std::exception_ptr>(state_->result)) {
      std::rethrow_exception(std::get<std::exception_ptr>(state_->result));
    }

    return std::get<T>(std::move(state_->result));
  }

 private:
  explicit Future(std::shared_ptr<detail::SharedState<T>> s) : state_(std::move(s)) {}

 private:
  std::shared_ptr<detail::SharedState<T>> state_;
};

}  // namespace stdlike
