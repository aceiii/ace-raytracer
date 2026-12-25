#pragma once

#include "app/ui/applog.hpp"
#include "app/raytracing/raytracer.hpp"

#include <functional>


struct InterfaceConfig {
  Raytracer* raytracer;
};

class Interface {
public:
  std::function<void()> on_quit;

  bool Initialize(InterfaceConfig config);
  void Render();
  void Cleanup();

private:
  void Quit();
  void ResetLayout();

private:
  InterfaceConfig config_;
  AppLog app_log_ {};

};
