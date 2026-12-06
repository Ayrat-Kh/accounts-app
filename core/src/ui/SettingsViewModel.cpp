#include "receipts/ui/SettingsViewModel.hpp"

#include "ui/Formatting.hpp"
#include "ui/Observable.hpp"
#include "ui/Session.hpp"

namespace receipts::ui {

struct SettingsViewModel::Impl {
    std::shared_ptr<Session> session;
    Observable<SettingsState> state;

    explicit Impl(std::shared_ptr<Session> shared)
        : session(std::move(shared)), state(SettingsState{session->preferences.defaultCurrency()}) {}
};

SettingsViewModel::SettingsViewModel(std::shared_ptr<Session> session)
    : impl_(std::make_shared<Impl>(std::move(session))) {}

SettingsState SettingsViewModel::state() const {
    return impl_->state.get();
}

void SettingsViewModel::setListener(void *context, ChangeCallback callback) {
    impl_->state.setListener({context, callback});
}

void SettingsViewModel::setDefaultCurrency(std::string text) {
    const std::string currency = currencyInput(text);
    if (isCurrencyCode(currency)) {
        // A failed write only loses the setting; the screen keeps working.
        (void)impl_->session->preferences.setDefaultCurrency(currency);
    }
    impl_->state.update([&](SettingsState &state) { state.defaultCurrency = currency; });
}

} // namespace receipts::ui
