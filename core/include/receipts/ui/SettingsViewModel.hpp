#pragma once

#include "receipts/ui/ChangeListener.hpp"

#include <memory>
#include <string>

namespace receipts::ui {

struct Session;

struct SettingsState {
    std::string defaultCurrency; // as typed; saved once it is three letters
};

class SettingsViewModel {
public:
    explicit SettingsViewModel(std::shared_ptr<Session> session);

    SettingsState state() const;
    void setListener(void *context, ChangeCallback callback);

    // Instant (a small file write); fine on the UI thread.
    void setDefaultCurrency(std::string text);

private:
    struct Impl;
    std::shared_ptr<Impl> impl_;
};

} // namespace receipts::ui
