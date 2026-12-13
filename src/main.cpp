#include "args.hpp"
#include "application.hpp"
#include "scenes.hpp"

#include <iostream>
#include <spdlog/fmt/bundled/core.h>
#include <spdlog/spdlog.h>
#include <taskflow/taskflow.hpp>
#include <thread>
#include <magic_enum/magic_enum.hpp>


static bool SetLoggingLevel(const std::string& level) {
  auto log_level = magic_enum::enum_cast<spdlog::level::level_enum>(level);
  if (!log_level.has_value()) {
    spdlog::warn("Invalid log level: {}", level);
    return false;
  }

  spdlog::set_level(log_level.value());
  return true;
}

int main(int argc, char* argv[]) {
  spdlog::set_level(spdlog::level::trace);

  auto cfg = args::Parse(argc, argv);
  if (!cfg.has_value()) {
    std::cerr << cfg.error();
    return 1;
  }

  spdlog::debug("Args:");
  spdlog::debug("  Num threads: {}", cfg->num_threads);
  spdlog::debug("  Log level: {}", cfg->log_level);

  SetLoggingLevel(cfg->log_level);

  spdlog::info("Starting raytracer!");

  Application app;
  int result = app.Run(cfg.value());

  spdlog::info("Done!");

  return result;
}
