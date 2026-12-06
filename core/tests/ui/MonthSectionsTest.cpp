#include "ui/MonthSections.hpp"

#include <catch2/catch_test_macros.hpp>

using namespace receipts;
using namespace receipts::ui;

namespace {
Receipt receipt(std::string id, std::int64_t cents, std::string currency, std::string date,
                std::optional<std::string> merchant = std::nullopt) {
    return {.localId = std::move(id),
            .money = {cents, std::move(currency)},
            .purchasedAt = std::move(date) + "T12:00:00.000Z",
            .merchant = std::move(merchant)};
}
} // namespace

TEST_CASE("receipts are grouped by month, newest month first") {
    const auto sections = groupByMonth({receipt("a", 1000, "EUR", "2026-09-30", "Rewe"),
                                        receipt("b", 250, "EUR", "2026-10-01"), receipt("c", 500, "EUR", "2026-09-02")},
                                       MoneyStyle{});

    REQUIRE(sections.size() == 2);
    CHECK(sections[0].month == "2026-10");
    CHECK(sections[0].total == "€2.50");
    REQUIRE(sections[0].receipts.size() == 1);
    CHECK(sections[0].receipts[0].title == "Receipt");

    CHECK(sections[1].month == "2026-09");
    CHECK(sections[1].total == "€15.00");
    REQUIRE(sections[1].receipts.size() == 2);
    CHECK(sections[1].receipts[0].localId == "a");
    CHECK(sections[1].receipts[0].title == "Rewe");
    CHECK(sections[1].receipts[0].date == "2026-09-30");
    CHECK(sections[1].receipts[0].amount == "€10.00");
}

TEST_CASE("a month's total is summed per currency") {
    const auto sections = groupByMonth({receipt("a", 1000, "EUR", "2026-10-01"), receipt("b", 300, "USD", "2026-10-02"),
                                        receipt("c", 500, "EUR", "2026-10-03")},
                                       MoneyStyle{});

    REQUIRE(sections.size() == 1);
    CHECK(sections[0].total == "€15.00 + $3.00");
}

TEST_CASE("no receipts, no sections") {
    CHECK(groupByMonth({}, MoneyStyle{}).empty());
}
