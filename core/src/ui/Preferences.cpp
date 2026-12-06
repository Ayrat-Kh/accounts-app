#include "ui/Preferences.hpp"

#include "util/Files.hpp"

#include <nlohmann/json.hpp>

namespace receipts::ui {

using nlohmann::json;

Preferences::Preferences(std::filesystem::path file) : file_(std::move(file)) {
    // A missing or damaged file just means the defaults.
    const auto text = files::readAll(file_);
    if (!text) {
        return;
    }
    const json stored = json::parse(*text, nullptr, /*allow_exceptions=*/false);
    if (stored.is_object()) {
        defaultCurrency_ = stored.value("default_currency", defaultCurrency_);
    }
}

std::string Preferences::defaultCurrency() const {
    std::lock_guard lock(mutex_);
    return defaultCurrency_;
}

Result<void> Preferences::setDefaultCurrency(const std::string &currency) {
    std::lock_guard lock(mutex_);
    defaultCurrency_ = currency;
    return files::writeAtomically(file_, json{{"default_currency", defaultCurrency_}}.dump());
}

} // namespace receipts::ui
