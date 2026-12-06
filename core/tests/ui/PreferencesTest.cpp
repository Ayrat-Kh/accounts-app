#include "ui/Preferences.hpp"
#include "support/TempDirectory.hpp"

#include <catch2/catch_test_macros.hpp>

#include <fstream>

using namespace receipts::ui;
using receipts::testing::TempDirectory;

TEST_CASE("preferences default to euros") {
    TempDirectory dir;
    CHECK(Preferences(dir.file("preferences.json")).defaultCurrency() == "EUR");
}

TEST_CASE("a changed default currency is kept across restarts") {
    TempDirectory dir;
    REQUIRE(Preferences(dir.file("preferences.json")).setDefaultCurrency("USD"));
    CHECK(Preferences(dir.file("preferences.json")).defaultCurrency() == "USD");
}

TEST_CASE("a damaged preferences file falls back to the defaults") {
    TempDirectory dir;
    std::ofstream(dir.file("preferences.json")) << "{not json";
    CHECK(Preferences(dir.file("preferences.json")).defaultCurrency() == "EUR");
}
