// The view models over a real core in a temporary directory, as the apps use
// them. No models are downloaded, so scanning fails and the user types the
// receipt in. Models would come from our own server, which needs a sign-in,
// so the tests never download anything.

#include "receipts/ui/AppViewModel.hpp"
#include "support/Fakes.hpp"
#include "support/TempDirectory.hpp"

#include <catch2/catch_test_macros.hpp>

#include <fstream>

using namespace receipts;
using namespace receipts::ui;
using receipts::testing::TempDirectory;

namespace {

AppViewModel startApp(const TempDirectory &dir) {
    return AppViewModel(AppConfig{.dataDirectory = dir.path().string(),
                                  .modelOrigin = ModelOrigin::AccountsServer,
                                  .apiBaseUrl = "http://127.0.0.1:9"},
                        std::make_shared<testing::MemorySecureStore>(), std::make_shared<testing::RecordingLogger>());
}

std::string photo(const TempDirectory &dir) {
    const std::string path = dir.file("photo.jpg");
    std::ofstream(path) << "not really a jpeg";
    return path;
}

int changes = 0;
void countChange(void *) {
    ++changes;
}

// Types a receipt in by hand and saves it, as after a failed scan.
void enterReceipt(const AppViewModel &app, const std::string &photoPath) {
    ReviewViewModel review = app.review(photoPath);
    review.scan();
    review.setAmount("12.50");
    review.setDate("2026-10-13");
    review.setMerchant("Rewe");
    review.save();
    REQUIRE(review.state().saved);
}

} // namespace

TEST_CASE("without models the app starts on the setup screen") {
    TempDirectory dir;
    const auto state = startApp(dir).state();
    CHECK(state.startScreen == Screen::Setup);
    CHECK_FALSE(state.error);
}

TEST_CASE("a failed model download is reported and can be retried") {
    TempDirectory dir;
    ModelsViewModel models = startApp(dir).models();

    models.download();

    const auto state = models.state();
    CHECK_FALSE(state.downloading);
    CHECK_FALSE(state.ready);
    CHECK(state.error.has_value());
}

TEST_CASE("a failed scan leaves the form for the user to fill in") {
    TempDirectory dir;
    ReviewViewModel review = startApp(dir).review(photo(dir));
    CHECK(review.state().scanning);
    CHECK(review.state().currency == "EUR");

    review.scan();

    const auto state = review.state();
    CHECK_FALSE(state.scanning);
    CHECK(state.error == "The scanner models are not downloaded yet.");
    CHECK(state.date.size() == 10); // today
}

TEST_CASE("saving an incomplete form asks for the missing fields") {
    TempDirectory dir;
    ReviewViewModel review = startApp(dir).review(photo(dir));
    review.setAmount("twelve");

    review.save();

    CHECK_FALSE(review.state().saved);
    CHECK(review.state().error == "Please enter an amount, a 3-letter currency and a date.");
}

TEST_CASE("a saved receipt appears in the list, opens, and can be deleted") {
    TempDirectory dir;
    const AppViewModel app = startApp(dir);
    enterReceipt(app, photo(dir));

    ReceiptListViewModel list = app.receiptList();
    list.load();
    REQUIRE(list.state().months.size() == 1);
    const MonthSection month = list.state().months[0];
    CHECK(month.month == "2026-10");
    CHECK(month.total == "€12.50");
    REQUIRE(month.receipts.size() == 1);
    CHECK(month.receipts[0].title == "Rewe");

    ReceiptDetailViewModel detail = app.receiptDetail(month.receipts[0].localId);
    detail.load();
    REQUIRE(detail.state().receipt);
    CHECK(detail.state().receipt->amount == "€12.50");
    CHECK(detail.state().receipt->merchant == "Rewe");
    CHECK(detail.state().receipt->date == "2026-10-13");
    CHECK(detail.state().receipt->imagePath.has_value());

    detail.remove();
    CHECK(detail.state().deleted);
    list.load();
    CHECK(list.state().months.empty());
}

TEST_CASE("a receipt that no longer exists says so") {
    TempDirectory dir;
    ReceiptDetailViewModel detail = startApp(dir).receiptDetail("missing");

    detail.load();

    CHECK_FALSE(detail.state().loading);
    CHECK(detail.state().error == "This receipt no longer exists.");
}

TEST_CASE("a new default currency applies to the next receipt") {
    TempDirectory dir;
    const AppViewModel app = startApp(dir);
    SettingsViewModel settings = app.settings();

    settings.setDefaultCurrency("usd");

    CHECK(settings.state().defaultCurrency == "USD");
    CHECK(app.review(photo(dir)).state().currency == "USD");
    CHECK(startApp(dir).settings().state().defaultCurrency == "USD");
}

TEST_CASE("listeners hear every change, and copies share state") {
    TempDirectory dir;
    ReceiptListViewModel list = startApp(dir).receiptList();
    changes = 0;
    list.setListener(nullptr, countChange);

    ReceiptListViewModel copy = list;
    copy.load();

    CHECK(changes == 2); // loading, then loaded
    CHECK_FALSE(list.state().loading);
}
