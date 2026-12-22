#pragma once


template <typename Func>
class ScopeGuard {
public:
  ScopeGuard(Func&& func) : func_{func} {
  }

  ScopeGuard(const ScopeGuard&) = delete;
  ScopeGuard(ScopeGuard&&) = delete;

  ScopeGuard& operator=(const ScopeGuard&) = delete;

  ~ScopeGuard() {
    func_();
  }

private:
  Func func_;
};
