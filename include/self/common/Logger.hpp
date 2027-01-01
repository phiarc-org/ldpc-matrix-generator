// =============================================================
// Copyright (c) 2026-2027 PhiARC Inc
// SPDX-License-Identifier: Apache-2.0
// https://gitlab.com/phiarc/ldpc-matrix-generator
// =============================================================
// Path /include/self/common/Logger.hpp
// Header for logger.


#pragma once

#include <format>
#include <spdlog/spdlog.h>
#include <string>
#include <utility>

namespace logger {
inline spdlog::logger* logger = spdlog::default_logger_raw();
inline void InitLogger() {
    spdlog::set_pattern("[%Y-%m-%dT%H:%M:%S.%e] [%l] [%s:%#] [%!] %v");
}
}  // namespace logger

#ifdef NDEBUG
#define LOG_TRACE(logger, ...) ((void)0)
#define LOG_DEBUG(logger, ...) ((void)0)
#else
#define LOG_TRACE(logger, ...)                                       \
    (logger).log(__FILE__, __LINE__, __func__, spdlog::level::trace, \
                 __VA_ARGS__)
#define LOG_DEBUG(logger, ...)                                       \
    (logger).log(__FILE__, __LINE__, __func__, spdlog::level::debug, \
                 __VA_ARGS__)
#endif

#define LOG_INFO(logger, ...) \
    (logger).log(__FILE__, __LINE__, __func__, spdlog::level::info, __VA_ARGS__)
#define LOG_WARN(logger, ...) \
    (logger).log(__FILE__, __LINE__, __func__, spdlog::level::warn, __VA_ARGS__)
#define LOG_ERROR(logger, ...) \
    (logger).log(__FILE__, __LINE__, __func__, spdlog::level::err, __VA_ARGS__)
#define LOG_CRITICAL(logger, ...)                                       \
    (logger).log(__FILE__, __LINE__, __func__, spdlog::level::critical, \
                 __VA_ARGS__)

class ThreadLogger {
   public:
    explicit ThreadLogger(std::string name) : name_(std::move(name)) {}

    template <typename... Args>
    void log(const char* file, const int line, const char* func,
             const spdlog::level::level_enum level,
             std::format_string<Args...> format, Args&&... args) {
        logger::logger->log(spdlog::source_loc{file, line, func}, level,
                            "[Thread {}] {}", name_,
                            std::format(format, std::forward<Args>(args)...));
    }

   private:
    std::string name_;
};
