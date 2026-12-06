#include "ui/Formatting.hpp"

#include <catch2/catch_test_macros.hpp>

using namespace receipts;
using namespace receipts::ui;

namespace {
const MoneyStyle english{};
const MoneyStyle german{.decimalSeparator = ",", .groupingSeparator = ".", .symbolFirst = false};
} // namespace

TEST_CASE("money is written the way the user's locale writes it") {
    CHECK(formatMoney({123456, "EUR"}, english) == "€1,234.56");
    CHECK(formatMoney({123456, "EUR"}, german) == "1.234,56 €");
    CHECK(formatMoney({5, "USD"}, english) == "$0.05");
    CHECK(formatMoney({-1250, "GBP"}, english) == "-£12.50");
}

TEST_CASE("currencies without a known symbol show their code") {
    CHECK(formatMoney({1234, "CHF"}, english) == "CHF 12.34");
    CHECK(formatMoney({1234, "CHF"}, german) == "12,34 CHF");
    CHECK(formatMoney({1234, ""}, english) == "12.34");
}

TEST_CASE("the editable amount always uses a dot and no grouping") {
    CHECK(amountText(123456) == "1234.56");
    CHECK(amountText(700) == "7.00");
}

TEST_CASE("typed amounts accept a dot or a comma and up to two decimals") {
    CHECK(parseAmountMinor("12.34") == 1234);
    CHECK(parseAmountMinor("12,34") == 1234);
    CHECK(parseAmountMinor(" 12.5 ") == 1250);
    CHECK(parseAmountMinor("12") == 1200);
    CHECK_FALSE(parseAmountMinor(""));
    CHECK_FALSE(parseAmountMinor("12.345"));
    CHECK_FALSE(parseAmountMinor("-3"));
    CHECK_FALSE(parseAmountMinor("12 EUR"));
}

TEST_CASE("currency input keeps three upper-case letters") {
    CHECK(currencyInput("eur") == "EUR");
    CHECK(currencyInput("u$sdx") == "USD");
    CHECK(isCurrencyCode("EUR"));
    CHECK_FALSE(isCurrencyCode("EU"));
    CHECK_FALSE(isCurrencyCode("eur"));
}

TEST_CASE("timestamps are shown as their date or month") {
    CHECK(dateOf("2026-10-13T09:30:00.000Z") == "2026-10-13");
    CHECK(monthOf("2026-10-13T09:30:00.000Z") == "2026-10");
}
