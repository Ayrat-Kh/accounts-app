#pragma once

// Turning core values into text for the screen, and what the user typed
// back into values.

#include "receipts/Types.hpp"
#include "receipts/ui/AppViewModel.hpp"

#include <cstdint>
#include <optional>
#include <string>
#include <string_view>

namespace receipts::ui {

// {123456, "EUR"} -> "€1,234.56", or "1.234,56 €" with a German style.
// Currencies without a well-known symbol show their code.
std::string formatMoney(const Money &money, const MoneyStyle &style);

// The amount as the user edits it: 1234 -> "12.34" (always a dot).
std::string amountText(std::int64_t amountMinor);

// "12.34", "12,34" and "12" -> minor units; anything else (letters, three
// decimals, a sign) -> nullopt.
std::optional<std::int64_t> parseAmountMinor(std::string_view text);

// As the user types a currency: upper case, at most three letters.
std::string currencyInput(std::string_view text);
bool isCurrencyCode(std::string_view text);

// The core speaks RFC 3339 ("2026-10-13T12:00:00.000Z"); the screens show
// its date ("2026-10-13") or month ("2026-10").
std::string dateOf(std::string_view timestamp);
std::string monthOf(std::string_view timestamp);

} // namespace receipts::ui
