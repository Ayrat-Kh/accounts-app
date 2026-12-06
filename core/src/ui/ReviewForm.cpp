#include "ui/ReviewForm.hpp"

#include "ui/Formatting.hpp"
#include "util/Text.hpp"
#include "util/Time.hpp"

#include <algorithm>

namespace receipts::ui {

void applyScan(const ScanResult &scan, const MoneyStyle &style, ReviewState &form, std::vector<Money> &alternatives) {
    if (scan.total) {
        form.amount = amountText(scan.total->amountMinor);
        if (!scan.total->currency.empty()) {
            form.currency = scan.total->currency;
        }
    }
    if (scan.purchasedAt) {
        form.date = dateOf(*scan.purchasedAt);
    }
    form.merchant = scan.merchant.value_or("");
    form.unsure = scan.confidence < unsureBelowConfidence;

    // The same amount often appears twice (subtotal and total); offer it once.
    alternatives.clear();
    for (const AmountCandidate &candidate : scan.candidates) {
        const bool seen = std::ranges::any_of(
            alternatives, [&](const Money &money) { return money.amountMinor == candidate.money.amountMinor; });
        if (!seen && alternatives.size() < maxAlternatives) {
            alternatives.push_back(candidate.money);
        }
    }
    // A single amount is the total itself: nothing to choose from.
    if (alternatives.size() < 2) {
        alternatives.clear();
    }
    form.alternatives.clear();
    for (const Money &money : alternatives) {
        form.alternatives.push_back(formatMoney(money, style));
    }
}

std::optional<ReceiptDraft> draftFrom(const ReviewState &form, std::optional<double> confidence,
                                      const std::string &photoPath) {
    const auto amountMinor = parseAmountMinor(form.amount);
    const auto purchasedAt = time::dateToRfc3339Noon(text::trim(form.date));
    if (!amountMinor || !purchasedAt || !isCurrencyCode(form.currency)) {
        return std::nullopt;
    }
    const std::string merchant = text::trim(form.merchant);
    return ReceiptDraft{.money = {*amountMinor, form.currency},
                        .purchasedAt = *purchasedAt,
                        .merchant = merchant.empty() ? std::nullopt : std::optional(merchant),
                        .ocrConfidence = confidence,
                        .imagePath = photoPath};
}

} // namespace receipts::ui
