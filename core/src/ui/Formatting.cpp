#include "ui/Formatting.hpp"

#include <algorithm>
#include <cctype>
#include <regex>

namespace receipts::ui {

namespace {

// The symbols people expect for the currencies this app sees most.
std::optional<std::string_view> currencySymbol(std::string_view code) {
    static constexpr std::pair<std::string_view, std::string_view> symbols[] = {
        {"EUR", "€"}, {"USD", "$"}, {"GBP", "£"}, {"RUB", "₽"}, {"JPY", "¥"},
        {"UAH", "₴"}, {"TRY", "₺"}, {"INR", "₹"}, {"KZT", "₸"}, {"ILS", "₪"},
    };
    const auto *found = std::ranges::find(symbols, code, &std::pair<std::string_view, std::string_view>::first);
    return found == std::end(symbols) ? std::nullopt : std::optional(found->second);
}

// 1234567 -> "1,234,567" with "," as the separator.
std::string groupThousands(std::uint64_t whole, const std::string &separator) {
    std::string digits = std::to_string(whole);
    std::string grouped;
    for (std::size_t i = 0; i < digits.size(); ++i) {
        if (i > 0 && (digits.size() - i) % 3 == 0) {
            grouped += separator;
        }
        grouped += digits[i];
    }
    return grouped;
}

} // namespace

std::string formatMoney(const Money &money, const MoneyStyle &style) {
    const std::uint64_t magnitude =
        money.amountMinor < 0 ? 0 - static_cast<std::uint64_t>(money.amountMinor) : money.amountMinor;
    const std::uint64_t cents = magnitude % 100;
    const std::string number = groupThousands(magnitude / 100, style.groupingSeparator) + style.decimalSeparator +
                               (cents < 10 ? "0" : "") + std::to_string(cents);
    // The sign goes in front of everything: "-$12.34", not "$-12.34".
    const std::string sign = money.amountMinor < 0 ? "-" : "";
    if (money.currency.empty()) {
        return sign + number;
    }
    const auto symbol = currencySymbol(money.currency);
    if (!style.symbolFirst) {
        return sign + number + " " + std::string(symbol.value_or(money.currency));
    }
    // "$12.34", but "CHF 12.34": a code needs a space to stay readable.
    return sign + (symbol ? std::string(*symbol) + number : money.currency + " " + number);
}

std::string amountText(std::int64_t amountMinor) {
    return formatMoney({amountMinor, ""}, MoneyStyle{.decimalSeparator = ".", .groupingSeparator = ""});
}

std::optional<std::int64_t> parseAmountMinor(std::string_view text) {
    static const std::regex amount(R"(\s*(\d{1,10})(?:[.,](\d{1,2}))?\s*)");
    std::match_results<std::string_view::const_iterator> match;
    if (!std::regex_match(text.begin(), text.end(), match, amount)) {
        return std::nullopt;
    }
    std::string cents = match[2].str();
    cents.resize(2, '0'); // "12.5" means 12.50
    return std::stoll(match[1].str()) * 100 + std::stoll(cents);
}

std::string currencyInput(std::string_view text) {
    std::string code;
    for (const char c : text) {
        if (code.size() < 3 && std::isalpha(static_cast<unsigned char>(c))) {
            code += static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
        }
    }
    return code;
}

bool isCurrencyCode(std::string_view text) {
    return text.size() == 3 && std::ranges::all_of(text, [](char c) { return c >= 'A' && c <= 'Z'; });
}

std::string dateOf(std::string_view timestamp) {
    return std::string(timestamp.substr(0, 10));
}

std::string monthOf(std::string_view timestamp) {
    return std::string(timestamp.substr(0, 7));
}

} // namespace receipts::ui
