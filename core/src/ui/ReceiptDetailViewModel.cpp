#include "receipts/ui/ReceiptDetailViewModel.hpp"

#include "ui/Formatting.hpp"
#include "ui/Observable.hpp"
#include "ui/Session.hpp"
#include "ui/UserMessage.hpp"

#include <algorithm>

namespace receipts::ui {

struct ReceiptDetailViewModel::Impl {
    std::shared_ptr<Session> session;
    std::string localId;
    Observable<ReceiptDetailState> state;

    ReceiptDetails detailsOf(const Receipt &receipt) const {
        return {.amount = formatMoney(receipt.money, session->moneyStyle),
                .merchant = receipt.merchant.value_or("Unknown shop"),
                .date = dateOf(receipt.purchasedAt),
                .imagePath = receipt.imagePath};
    }
};

ReceiptDetailViewModel::ReceiptDetailViewModel(std::shared_ptr<Session> session, std::string localId)
    : impl_(std::make_shared<Impl>(std::move(session), std::move(localId))) {}

ReceiptDetailState ReceiptDetailViewModel::state() const {
    return impl_->state.get();
}

void ReceiptDetailViewModel::setListener(void *context, ChangeCallback callback) {
    impl_->state.setListener({context, callback});
}

void ReceiptDetailViewModel::load() {
    const auto receipts = impl_->session->service->listReceipts();
    impl_->state.update([&](ReceiptDetailState &state) {
        state.loading = false;
        if (!receipts) {
            state.error = userMessage(receipts.error());
            return;
        }
        const auto found = std::ranges::find(*receipts, impl_->localId, &Receipt::localId);
        if (found == receipts->end()) {
            state.error = userMessage({ErrorCode::NotFound, {}});
            return;
        }
        state.receipt = impl_->detailsOf(*found);
    });
}

void ReceiptDetailViewModel::remove() {
    const auto removed = impl_->session->service->deleteReceipt(impl_->localId);
    impl_->state.update([&](ReceiptDetailState &state) {
        if (removed) {
            state.deleted = true;
        } else {
            state.error = userMessage(removed.error());
        }
    });
}

} // namespace receipts::ui
