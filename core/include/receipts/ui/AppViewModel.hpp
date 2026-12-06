#pragma once

// The presentation layer's entry point. A host creates one AppViewModel at
// startup and asks it for each screen's view model. All presentation logic
// lives in these classes, so the Android (Kotlin) and macOS (Swift) apps
// only draw state and forward user input.
//
// Every view model follows one pattern:
//   - state() returns a snapshot to render; it is thread-safe.
//   - setListener() registers the callback that announces a new snapshot.
//   - actions are synchronous. Slow ones (scan, save, download) block and
//     must be called off the UI thread; the core starts no threads itself.
// View models are cheap handles: copies share the same state.

#include "receipts/Config.hpp"
#include "receipts/Ports.hpp"
#include "receipts/ui/ModelsViewModel.hpp"
#include "receipts/ui/ReceiptDetailViewModel.hpp"
#include "receipts/ui/ReceiptListViewModel.hpp"
#include "receipts/ui/ReviewViewModel.hpp"
#include "receipts/ui/SettingsViewModel.hpp"

#include <memory>
#include <optional>
#include <string>

namespace receipts::ui {

// How the user's locale writes amounts. Hosts read it from the platform
// (DecimalFormatSymbols, Locale) once at startup.
struct MoneyStyle {
    std::string decimalSeparator = ".";
    std::string groupingSeparator = ",";
    bool symbolFirst = true; // "€12.34" rather than "12.34 €"
};

struct AppConfig {
    std::string dataDirectory; // writable, owned by the core
    ModelOrigin modelOrigin = ModelOrigin::Publishers;
    std::string apiBaseUrl = "https://accounts.fernfall.cloud"; // only for ModelOrigin::AccountsServer
    std::string ocrLanguages = "eng+deu+rus";
    std::string caCertificatesDirectory; // empty: the platform default
    MoneyStyle moneyStyle;
};

enum class Screen {
    Setup,    // the models still have to be downloaded
    Receipts, // ready to scan
    Failed,   // the core could not start; see AppState::error
};

struct AppState {
    Screen startScreen = Screen::Failed;
    std::optional<std::string> error;
};

class AppViewModel {
public:
    // Uses a system logger and keeps no secrets: enough while the app works
    // offline only.
    explicit AppViewModel(AppConfig config);
    AppViewModel(AppConfig config, std::shared_ptr<SecureStore> secureStore, std::shared_ptr<Logger> logger);

    AppState state() const;

    // Each screen's view model. Only valid unless startScreen is Failed.
    ReceiptListViewModel receiptList() const;
    ReviewViewModel review(std::string photoPath) const;
    ReceiptDetailViewModel receiptDetail(std::string localId) const;
    ModelsViewModel models() const;
    SettingsViewModel settings() const;

private:
    std::shared_ptr<Session> session_;
    AppState state_;
};

} // namespace receipts::ui
