#include "ui/MonthSections.hpp"

#include "ui/Formatting.hpp"

#include <functional>
#include <map>

namespace receipts::ui {

namespace {

struct MonthTotals {
    std::vector<Money> perCurrency; // in order of first appearance
    std::vector<ReceiptRow> rows;

    void add(const Money &money) {
        for (Money &total : perCurrency) {
            if (total.currency == money.currency) {
                total.amountMinor += money.amountMinor;
                return;
            }
        }
        perCurrency.push_back(money);
    }
};

std::string joinedTotals(const std::vector<Money> &totals, const MoneyStyle &style) {
    std::string text;
    for (const Money &total : totals) {
        text += (text.empty() ? "" : " + ") + formatMoney(total, style);
    }
    return text;
}

} // namespace

std::vector<MonthSection> groupByMonth(const std::vector<Receipt> &receipts, const MoneyStyle &style) {
    // "YYYY-MM" sorts chronologically as text.
    std::map<std::string, MonthTotals, std::greater<>> months;
    for (const Receipt &receipt : receipts) {
        MonthTotals &month = months[monthOf(receipt.purchasedAt)];
        month.add(receipt.money);
        month.rows.push_back({.localId = receipt.localId,
                              .title = receipt.merchant.value_or("Receipt"),
                              .date = dateOf(receipt.purchasedAt),
                              .amount = formatMoney(receipt.money, style)});
    }
    std::vector<MonthSection> sections;
    for (auto &[month, totals] : months) {
        sections.push_back(
            {.month = month, .total = joinedTotals(totals.perCurrency, style), .receipts = std::move(totals.rows)});
    }
    return sections;
}

} // namespace receipts::ui
