#include "args.hpp"

#include <format>
#include <thread>
#include <argparse/argparse.hpp>


std::expected<args::Config, std::string> args::Parse(int argc, char* argv[]) {
  argparse::ArgumentParser program("ace-raytracer", "0.0.1");

  int default_thread_count = std::thread::hardware_concurrency();
  program.add_argument("-t", "--threads")
    .help("display the square of a given number")
    .default_value(default_thread_count)
    .nargs(1)
    .scan<'i', int>();

  program.add_argument("--log-level")
    .help("Set the verbosity for logging")
    .default_value(std::string("info"))
    .choices("trace", "debug", "info", "warn", "err", "critical", "off")
    .nargs(1);

  try {
    program.parse_args(argc, argv);

    const int threads = program.get<int>("--threads");
    if (threads < 1) {
      throw std::runtime_error("Invalid argument for --threads: must be > 0");
    }

    const std::string level = program.get("--log-level");

    return args::Config{
      .num_threads = static_cast<size_t>(threads),
      .log_level = level,
    };
  } catch(const std::exception& err) {
    return std::unexpected{std::format("{}\n{}", err.what(), program.help().str())};
  }
}
