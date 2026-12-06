#include "platform/SystemLogger.hpp"

#if defined(__APPLE__)
#include <os/log.h>
#elif defined(__ANDROID__)
#include <android/log.h>
#else
#include <cstdio>
#endif

#include <string>

namespace receipts::platform {

#if defined(__APPLE__)

void SystemLogger::log(LogLevel level, std::string_view message) {
    static os_log_t log = os_log_create("cloud.fernfall.receipts", "core");
    const os_log_type_t type = level == LogLevel::Error     ? OS_LOG_TYPE_ERROR
                               : level == LogLevel::Warning ? OS_LOG_TYPE_DEFAULT
                               : level == LogLevel::Info    ? OS_LOG_TYPE_INFO
                                                            : OS_LOG_TYPE_DEBUG;
    os_log_with_type(log, type, "%{public}s", std::string(message).c_str());
}

#elif defined(__ANDROID__)

void SystemLogger::log(LogLevel level, std::string_view message) {
    const int priority = level == LogLevel::Error     ? ANDROID_LOG_ERROR
                         : level == LogLevel::Warning ? ANDROID_LOG_WARN
                         : level == LogLevel::Info    ? ANDROID_LOG_INFO
                                                      : ANDROID_LOG_DEBUG;
    __android_log_write(priority, "ReceiptsCore", std::string(message).c_str());
}

#else

void SystemLogger::log(LogLevel level, std::string_view message) {
    static constexpr const char *names[] = {"debug", "info", "warning", "error"};
    std::fprintf(stderr, "[%s] %.*s\n", names[static_cast<int>(level)], static_cast<int>(message.size()),
                 message.data());
}

#endif

} // namespace receipts::platform
