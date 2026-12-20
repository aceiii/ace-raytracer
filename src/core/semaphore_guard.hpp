#pragma once

#include <semaphore>


template <ptrdiff_t LeastValueMax>
class SemaphoreGuard {
public:
  explicit SemaphoreGuard(std::counting_semaphore<LeastValueMax>& semaphore)
    : semaphore_{semaphore}
  {
    semaphore_.acquire();
  }

  ~SemaphoreGuard() {
    semaphore_.release();
  }

  SemaphoreGuard(const SemaphoreGuard&) = delete;
  SemaphoreGuard& operator=(const SemaphoreGuard&) = delete;

private:
  std::counting_semaphore<LeastValueMax>& semaphore_;
};
