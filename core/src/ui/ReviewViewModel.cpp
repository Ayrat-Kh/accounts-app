#include "receipts/ui/ReviewViewModel.hpp"

#include "ui/Formatting.hpp"
#include "ui/Observable.hpp"
#include "ui/ReviewForm.hpp"
#include "ui/Session.hpp"
#include "ui/UserMessage.hpp"
#include "util/Time.hpp"

namespace receipts::ui {

struct ReviewViewModel::Impl {
    std::shared_ptr<Session> session;
    std::string photoPath;
    Observable<ReviewState> state;

    // What the scan found beyond the form's text, guarded by the state's
    // updates: they only change inside them.
    std::optional<double> confidence;
    std::vector<Money> alternatives;

    Impl(std::shared_ptr<Session> shared, std::string photo)
        : session(std::move(shared)), photoPath(std::move(photo)),
          state(ReviewState{.currency = session->preferences.defaultCurrency(), .date = time::localDateToday()}) {}
};

ReviewViewModel::ReviewViewModel(std::shared_ptr<Session> session, std::string photoPath)
    : impl_(std::make_shared<Impl>(std::move(session), std::move(photoPath))) {}

ReviewState ReviewViewModel::state() const {
    return impl_->state.get();
}

void ReviewViewModel::setListener(void *context, ChangeCallback callback) {
    impl_->state.setListener({context, callback});
}

void ReviewViewModel::scan() {
    const auto scan = impl_->session->service->scanReceipt(impl_->photoPath);
    impl_->state.update([&](ReviewState &state) {
        state.scanning = false;
        if (!scan) {
            // Scanning is a convenience: the user can still type everything in.
            state.error = userMessage(scan.error());
            return;
        }
        impl_->confidence = scan->confidence;
        applyScan(*scan, impl_->session->moneyStyle, state, impl_->alternatives);
    });
}

void ReviewViewModel::setAmount(std::string text) {
    impl_->state.update([&](ReviewState &state) { state.amount = std::move(text); });
}

void ReviewViewModel::setCurrency(std::string text) {
    impl_->state.update([&](ReviewState &state) { state.currency = currencyInput(text); });
}

void ReviewViewModel::setDate(std::string text) {
    impl_->state.update([&](ReviewState &state) { state.date = std::move(text); });
}

void ReviewViewModel::setMerchant(std::string text) {
    impl_->state.update([&](ReviewState &state) { state.merchant = std::move(text); });
}

void ReviewViewModel::chooseAlternative(std::size_t index) {
    impl_->state.update([&](ReviewState &state) {
        if (index < impl_->alternatives.size()) {
            state.amount = amountText(impl_->alternatives[index].amountMinor);
        }
    });
}

void ReviewViewModel::save() {
    std::optional<ReceiptDraft> draft;
    impl_->state.update([&](ReviewState &state) {
        draft = draftFrom(state, impl_->confidence, impl_->photoPath);
        state.error = draft ? std::nullopt
                            : std::optional<std::string>("Please enter an amount, a 3-letter currency and a date.");
        state.saving = draft.has_value();
    });
    if (!draft) {
        return;
    }
    const auto saved = impl_->session->service->saveReceipt(*draft);
    impl_->state.update([&](ReviewState &state) {
        state.saving = false;
        if (saved) {
            state.saved = true;
        } else {
            state.error = userMessage(saved.error());
        }
    });
}

} // namespace receipts::ui
