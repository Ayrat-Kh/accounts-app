#pragma once

#include "receipts/Ports.hpp"

namespace receipts::platform {

// The platform's own log: os_log on Apple systems (Console.app), standard
// error elsewhere. For hosts that bring no Logger of their own.
class SystemLogger : public Logger {
public:
    void log(LogLevel level, std::string_view message) override;
};

} // namespace receipts::platform
