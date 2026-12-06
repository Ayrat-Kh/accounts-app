#include "receipts/ui/ReceiptListViewModel.hpp"

#include "ui/MonthSections.hpp"
#include "ui/Observable.hpp"
#include "ui/Session.hpp"
#include "ui/UserMessage.hpp"

namespace receipts::ui {

struct ReceiptListViewModel::Impl {
    std::shared_ptr<Session> session;
    Observable<ReceiptListState> state;
};

ReceiptListViewModel::ReceiptListViewModel(std::shared_ptr<Session> session)
    : impl_(std::make_shared<Impl>(std::move(session))) {}

ReceiptListState ReceiptListViewModel::state() const {
    return impl_->state.get();
}

void ReceiptListViewModel::setListener(void *context, ChangeCallback callback) {
    impl_->state.setListener({context, callback});
}

void ReceiptListViewModel::load() {
    impl_->state.update([](ReceiptListState &state) { state.loading = true; });
    const auto receipts = impl_->session->service->listReceipts();
    impl_->state.update([&](ReceiptListState &state) {
        state.loading = false;
        if (receipts) {
            state.months = groupByMonth(*receipts, impl_->session->moneyStyle);
            state.error.reset();
        } else {
            state.error = userMessage(receipts.error());
        }
    });
}

} // namespace receipts::ui
