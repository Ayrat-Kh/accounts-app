#pragma once

#include "receipts/ui/ChangeListener.hpp"

#include <memory>
#include <optional>
#include <string>

namespace receipts::ui {

struct Session;

struct ReceiptDetails {
    std::string amount;   // "12,34 €"
    std::string merchant; // the shop, or "Unknown shop"
    std::string date;     // "2026-10-13"
    std::optional<std::string> imagePath;
};

struct ReceiptDetailState {
    bool loading = true;
    std::optional<ReceiptDetails> receipt;
    bool deleted = false; // done: the screen can close
    std::optional<std::string> error;
};

class ReceiptDetailViewModel {
public:
    ReceiptDetailViewModel(std::shared_ptr<Session> session, std::string localId);

    ReceiptDetailState state() const;
    void setListener(void *context, ChangeCallback callback);

    // Blocking database calls; call them off the UI thread.
    void load();
    void remove();

private:
    struct Impl;
    std::shared_ptr<Impl> impl_;
};

} // namespace receipts::ui
