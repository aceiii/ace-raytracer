#pragma once

#include "applog.hpp"

#include <mutex>
#include <spdlog/sinks/base_sink.h>


class AppLogSink : public spdlog::sinks::base_sink<std::mutex> {
public:
  AppLogSink(AppLog& app_log);

protected:
void sink_it_(const spdlog::details::log_msg &msg) override;
void flush_() override;

private:
  AppLog& app_log;
};
