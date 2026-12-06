#pragma once

#include "receipts/ui/ChangeListener.hpp"

#include <memory>
#include <optional>
#include <string>
#include <vector>

namespace receipts::ui {

struct Session;

struct ReceiptRow {
    std::string localId;
    std::string title;  // the shop, or "Receipt"
    std::string date;   // "2026-10-13"
    std::string amount; // "12,34 €"
};

// Receipts of one month, with the month's total per currency.
struct MonthSection {
    std::string month; // "2026-10"
    std::string total; // "120,00 € + 15,00 $"
    std::vector<ReceiptRow> receipts;
};

struct ReceiptListState {
    std::vector<MonthSection> months; // newest month first
    bool loading = false;
    std::optional<std::string> error;
};

// The home screen: every receipt on the device, grouped by month.
class ReceiptListViewModel {
public:
    explicit ReceiptListViewModel(std::shared_ptr<Session> session);

    ReceiptListState state() const;
    void setListener(void *context, ChangeCallback callback);

    // Reads the local database. Blocking; call it off the UI thread, e.g.
    // whenever the screen appears.
    void load();

private:
    struct Impl;
    std::shared_ptr<Impl> impl_;
};

} // namespace receipts::ui
