#pragma once

#include "receipts/ReceiptsService.hpp"
#include "receipts/ui/AppViewModel.hpp"
#include "ui/Preferences.hpp"

#include <filesystem>
#include <memory>

namespace receipts::ui {

// What every view model shares: the core service, the user's settings and
// how to write money for them.
struct Session {
    std::unique_ptr<ReceiptsService> service;
    Preferences preferences;
    MoneyStyle moneyStyle;

    Session(std::unique_ptr<ReceiptsService> core, const std::filesystem::path &preferencesFile, MoneyStyle style)
        : service(std::move(core)), preferences(preferencesFile), moneyStyle(std::move(style)) {}
};

} // namespace receipts::ui
