#include "ui/ReviewForm.hpp"

#include <catch2/catch_test_macros.hpp>

using namespace receipts;
using namespace receipts::ui;

namespace {
AmountCandidate candidate(std::int64_t cents) {
    return {.money = {cents, "EUR"}};
}
} // namespace

TEST_CASE("a scan pre-fills the form with what it found") {
    ReviewState form{.currency = "USD", .date = "2026-12-06"};
    std::vector<Money> alternatives;
    const ScanResult scan{
        .total = Money{1234, "EUR"}, .purchasedAt = "2026-10-13T12:00:00.000Z", .merchant = "Rewe", .confidence = 0.9};

    applyScan(scan, MoneyStyle{}, form, alternatives);

    CHECK(form.amount == "12.34");
    CHECK(form.currency == "EUR");
    CHECK(form.date == "2026-10-13");
    CHECK(form.merchant == "Rewe");
    CHECK_FALSE(form.unsure);
}

TEST_CASE("what the scan didn't find keeps the form's defaults") {
    ReviewState form{.currency = "USD", .date = "2026-12-06"};
    std::vector<Money> alternatives;

    applyScan(ScanResult{.total = Money{500, ""}, .confidence = 0.3}, MoneyStyle{}, form, alternatives);

    CHECK(form.amount == "5.00");
    CHECK(form.currency == "USD");
    CHECK(form.date == "2026-12-06");
    CHECK(form.unsure);
}

TEST_CASE("other amounts are offered once each, at most four") {
    ReviewState form;
    std::vector<Money> alternatives;
    const ScanResult scan{.candidates = {candidate(1234), candidate(1234), candidate(100), candidate(200),
                                         candidate(300), candidate(400)}};

    applyScan(scan, MoneyStyle{}, form, alternatives);

    CHECK(form.alternatives == std::vector<std::string>{"€12.34", "€1.00", "€2.00", "€3.00"});
    REQUIRE(alternatives.size() == 4);
    CHECK(alternatives[1].amountMinor == 100);
}

TEST_CASE("a single amount is no alternative") {
    ReviewState form;
    std::vector<Money> alternatives;

    applyScan(ScanResult{.candidates = {candidate(1234), candidate(1234)}}, MoneyStyle{}, form, alternatives);

    CHECK(form.alternatives.empty());
    CHECK(alternatives.empty());
}

TEST_CASE("a complete form becomes a receipt draft") {
    const ReviewState form{.amount = "12,50", .currency = "EUR", .date = "2026-10-13", .merchant = "  Rewe "};

    const auto draft = draftFrom(form, 0.8, "/photos/a.jpg");

    REQUIRE(draft);
    CHECK(draft->money.amountMinor == 1250);
    CHECK(draft->money.currency == "EUR");
    CHECK(draft->purchasedAt == "2026-10-13T12:00:00.000Z");
    CHECK(draft->merchant == "Rewe");
    CHECK(draft->ocrConfidence == 0.8);
    CHECK(draft->imagePath == "/photos/a.jpg");
}

TEST_CASE("an incomplete form is not saved") {
    const ReviewState valid{.amount = "12.50", .currency = "EUR", .date = "2026-10-13"};
    CHECK(draftFrom(valid, std::nullopt, "p")->merchant == std::nullopt);

    auto form = valid;
    form.amount = "";
    CHECK_FALSE(draftFrom(form, std::nullopt, "p"));
    form = valid;
    form.currency = "EU";
    CHECK_FALSE(draftFrom(form, std::nullopt, "p"));
    form = valid;
    form.date = "13.10.2026";
    CHECK_FALSE(draftFrom(form, std::nullopt, "p"));
}
