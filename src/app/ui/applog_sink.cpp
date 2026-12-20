#include "applog_sink.hpp"

#include <regex>


namespace {
  std::regex ansi_regex{R"(\x1B(?:[@-Z\\-_]|\[[0-?]*[ -/]*[@-~]))"};
}

AppLogSink::AppLogSink(AppLog& app_log)
  : app_log{app_log}
{
}

void AppLogSink::sink_it_(const spdlog::details::log_msg &msg) {
  spdlog::memory_buf_t formatted;
  spdlog::sinks::base_sink<std::mutex>::formatter_->format(msg, formatted);
  std::string output = fmt::to_string(formatted);
  std::string cleaned = std::regex_replace(output, ansi_regex, "");
  app_log.AddLog(cleaned);
}

void AppLogSink::flush_() {
}
