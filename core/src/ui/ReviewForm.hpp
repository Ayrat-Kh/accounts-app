#pragma once

// The review form's rules, as plain functions of its state.

#include "receipts/Types.hpp"
#include "receipts/ui/AppViewModel.hpp"

#include <optional>
#include <string>
#include <vector>

namespace receipts::ui {

// Below this confidence the screen asks the user to check the total.
inline constexpr double unsureBelowConfidence = 0.6;

// At most this many other amounts are offered as one-tap corrections.
inline constexpr std::size_t maxAlternatives = 4;

// Pre-fills the form with what the scan found and keeps what it didn't.
// `alternatives` receives the amounts behind state.alternatives.
void applyScan(const ScanResult &scan, const MoneyStyle &style, ReviewState &form, std::vector<Money> &alternatives);

// The form as a receipt to save, or nullopt while something is missing or malformed.
std::optional<ReceiptDraft> draftFrom(const ReviewState &form, std::optional<double> confidence,
                                      const std::string &photoPath);

} // namespace receipts::ui
