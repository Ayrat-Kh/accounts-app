#pragma once

#include "receipts/ui/ChangeListener.hpp"

#include <cstddef>
#include <memory>
#include <optional>
#include <string>
#include <vector>

namespace receipts::ui {

struct Session;

// The form the user confirms after taking a photo. Text fields hold exactly
// what the user typed; they are validated only on save.
struct ReviewState {
    bool scanning = true;
    std::string amount;   // "12.34"
    std::string currency; // "EUR"
    std::string date;     // "2026-10-13"
    std::string merchant;
    bool unsure = false;                   // the scanner doubts the total: ask the user to check it
    std::vector<std::string> alternatives; // other amounts on the receipt, formatted; empty if none
    bool saving = false;
    bool saved = false; // done: the screen can close
    std::optional<std::string> error;
};

// Scans the photo, pre-fills the form with what the core found, and saves
// what the user confirms. The user always has the last word.
class ReviewViewModel {
public:
    ReviewViewModel(std::shared_ptr<Session> session, std::string photoPath);

    ReviewState state() const;
    void setListener(void *context, ChangeCallback callback);

    // Runs OCR and the extraction models: seconds. Call it once, off the UI thread.
    void scan();

    // Instant; call them on the UI thread as the user types.
    void setAmount(std::string text);
    void setCurrency(std::string text);
    void setDate(std::string text);
    void setMerchant(std::string text);
    void chooseAlternative(std::size_t index);

    // Validates the form and stores the receipt. Blocking (copies the photo).
    void save();

private:
    struct Impl;
    std::shared_ptr<Impl> impl_;
};

} // namespace receipts::ui
