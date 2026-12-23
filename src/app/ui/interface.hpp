#pragma once

#include "app/ui/applog.hpp"

#include <functional>


class Interface {
public:
  std::function<void()> on_quit;

  bool Initialize();
  void Render();
  void Cleanup();

private:
  void Quit();
  void ResetLayout();

private:
  AppLog app_log_ {};

};
