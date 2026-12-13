#pragma once

#include <cstddef>
#include <expected>
#include <string>

namespace args {

  struct Config {
    std::size_t num_threads;
    std::string log_level;
  };

  std::expected<Config, std::string> Parse(int argc, char* argv[]);

}
