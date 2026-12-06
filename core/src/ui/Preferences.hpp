#pragma once

#include "receipts/Result.hpp"

#include <filesystem>
#include <mutex>
#include <string>

namespace receipts::ui {

// The user's settings, in a small JSON file in the data directory, so that
// both apps keep them the same way.
class Preferences {
public:
    explicit Preferences(std::filesystem::path file);

    // ISO 4217 code for receipts that print no currency.
    std::string defaultCurrency() const;
    Result<void> setDefaultCurrency(const std::string &currency);

private:
    mutable std::mutex mutex_;
    std::filesystem::path file_;
    std::string defaultCurrency_ = "EUR";
};

} // namespace receipts::ui
